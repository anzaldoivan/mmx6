"""gate.py -- the wave gate: score every pack directory, bank per binary in isolated snapshots (container, stdlib only).

  gate.py --wave W<n> [--root waves] [--journal campaign/journal.jsonl] [-j 1..3] [--no-propagate]
      -> every pack dir <root>/W<n>/<prog>_<func>/ is scored (its draft.c; verdict.json's status is never read).
         Inputs (ignored/generated; a missing one is `GATE <pv> MISSING <input>`, never a verdict): pack.json, draft.c,
         the build/us/corpus row, build/us/census/classes.jsonl, the retail binary (config/us/<prog>.yaml target), the asm .s
         holding the glabel. Drafts are grouped by program; <= j programs at once (default 3), each in its own snapshot
         waves/.iso/gate-<prog>.<pid>/ (cards.snapshot + all of build/us/, .clang-format, docs/codegen-map; src/ copied,
         never hardlinked) holding the per-program lock .run/gate/locks/<prog>.lock (busy: `GATE LOCKED <prog>`, rc 1);
         drafts of one program serially. Per draft, cwd = the snapshot: the draft is clang-formatted (repo
         .clang-format, C0063) as layout.new_body (src/shared/<prog>/<func>.c); the standalone masked probe
         (cards.score) compiles it as drafts/<prog>/<func>.c (TU flags; `#define <draft name> <func>` first when the draft defines another name);
         verbatim.check; bank.bank on the body copy; on a bank stop R1-R4 the recovery ladder (`define`, `declsync`, `cast`,
         `tudecl`; R2 `tusync` when a first-stop/attempt log names the body's own func (`conflicting types for|
         redefinition of|previous declaration of 'func'`, `'func' redeclared as different kind of symbol`): every other
         file of the TU (unit .c + its #include closure) declaring func gets the definition's spelling (declsync force;
         when a header reached from the unit declares func: compatible -> the .c prototypes of func removed, conflicting
         -> `TUSYNC HEADER <hdr>:<line> <func>`, nothing edited),
         tried with tudecl's start text then its variants A, B; a failed attempt restores those files byte-exact +
         rebuild; R4 `rodata needs placement (+N bytes)` -> `rodata`: `carve.py rodata <prog> <vram> --bytes N`, re-split
         (the snapshot's asm/us/<prog> hardlinks broken first) + rebuild, bank; a carve refusal is no bank attempt; a bank
         stop restores the carve-touched files byte-exact, re-split, rebuild; unrecovered, the STOPPED cause adds
         `; rodata CARVE REFUSE <code>|bank stop R<k>`);
         on a probe fail the plateau label (plateau.classify). Lines per draft:
         `GATE <pv> match <m>/<n>|fail <m>/<n>|nocompile|verbatim|MISSING <input>`, then `BANKED <pv> <words>` |
         `RECOVERED <pv> R<k> via <step>` (+ BANKED) | `STOPPED <pv> R<k>: <cause>; error <key>` |
         `REFUSED <pv> <cause>`; each ladder attempt prints `LADDER <pv> <step>` before its bank's RECONCILE line.
         After each program worker: apply-back to the tree under .run/gate/locks/apply.lock (changed src/ files and
         carve-touched config files; new registry rows appended); a tree file changed since the snapshot -> `GATE APPLY CONFLICT <path>`, nothing of that
         program applied, rc 1; the program is re-split and rebuilt in the tree. Then: each banked exemplar's dup class propagated
         (propagate.propagate; `PROPAGATE <key> gated <m> of <M> members`) when it has open members, else
         `PROPAGATE <key> skipped: no open members`; one
         `sig.py --rescan`; one journal record per draft (journal.append; lever = <pack>/<f> when verdict.json's
         `lever` names a file in the pack, else `-`). Last two lines
         `GATE W<n> drafts <d> = banked <a> + failed <b> + no-verdict <c>` (asserted; rc 1 if it breaks) and
         `WAVE W<n> banked <k> (<i> instructions) of <d> drafts; recovered <r>`. Every snapshot is removed (finally;
         stale gate-* of a dead pid at start). rc 0 = the gate completed, 1 = assertion/apply conflict/lock, 2 usage.
  Its self-test is a separate script (moved out of gate.py, 3.4 T21).
Firewall G12: names, addresses, counts, labels and our own C only.
"""
import argparse
import contextlib
import fcntl
import glob
import hashlib
import io
import json
import multiprocessing
import os
import re
import shutil
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
import bank  # noqa: E402
import cards  # noqa: E402
import carve  # noqa: E402
import declsync  # noqa: E402
import journal  # noqa: E402
import layout  # noqa: E402
import plateau  # noqa: E402
import probe  # noqa: E402
import propagate  # noqa: E402
import verbatim  # noqa: E402
from paths import BUILD, CONFIG_V, ASM  # noqa: E402  (the version axis, 3.3 T37)

LOCKS = ".run/gate/locks"
EXTRA = (".clang-format", "docs/codegen-map")  # copied into the snapshot after cards.snapshot (plus all of build/us/)
STOP_RE = re.compile(r" stopped R(\d): (.*)$")
RODATA_RE = re.compile(r"^rodata needs placement \(\+(\d+) bytes\)")
QUOTED_RE = re.compile(r"[`'‘]([A-Za-z_]\w*)['’]")
CONFLICT_RE = re.compile(r"(too (?:few|many) arguments to function|conflicting types for) [`'‘]([A-Za-z_]\w*)['’]")
TUDECL_RE = re.compile(r"^(\S+?):(\d+):.*?(conflicting types for|redefinition of|previous declaration of) "
                       r"[`'‘]([A-Za-z_]\w*)['’]")
DIAG_RE = re.compile(r"^\S+?:\d+:\s*(.*)$")


def sha1b(b):
    return hashlib.sha1(b).hexdigest()


def file_sha(p):
    return bank.sha1(p) if os.path.isfile(p) else None


def lock(prog):
    """An open fd holding the non-blocking per-program flock, or None when another holder has it."""
    os.makedirs(os.path.join(ROOT, LOCKS), exist_ok=True)
    fd = os.open(os.path.join(ROOT, LOCKS, prog + ".lock"), os.O_RDWR | os.O_CREAT, 0o644)
    try:
        fcntl.flock(fd, fcntl.LOCK_EX | fcntl.LOCK_NB)
    except OSError:
        os.close(fd)
        return None
    return fd


def reap():
    """Remove waves/.iso/gate-* snapshots whose pid is dead."""
    for d in glob.glob(os.path.join(ROOT, cards.ISO, "gate-*")):
        try:
            pid = int(d.rsplit(".", 1)[1])
            os.kill(pid, 0)
            continue
        except (ValueError, IndexError, ProcessLookupError):
            pass
        except PermissionError:
            continue
        shutil.rmtree(d, ignore_errors=True)


def snapshot(prog):
    dst = cards.snapshot(f"gate-{prog}.{os.getpid()}")
    for p in EXTRA + tuple(os.path.join(BUILD, e) for e in sorted(os.listdir(BUILD))):
        if os.path.exists(p) and not os.path.exists(os.path.join(dst, p)):
            os.makedirs(os.path.dirname(os.path.join(dst, p)), exist_ok=True)
            subprocess.run(["cp", "-a", p, os.path.join(dst, p)], check=True)
    return dst


# ---- inputs (in the tree) ------------------------------------------------------------------------------------------

def inputs(pack, rows):
    """(draft dict, None) or (pv or dir name, missing input)."""
    pj = os.path.join(pack, "pack.json")
    if not os.path.isfile(pj):
        return os.path.basename(pack), "pack.json"
    with open(pj) as f:
        meta = json.load(f)
    pv, prog, func = meta["pv"], meta["prog"], meta["func"]
    if not os.path.isfile(os.path.join(pack, "draft.c")):
        return pv, "draft.c"
    row = rows.get((prog, int(pv.rpartition(":")[2], 16)))
    if row is None:
        return pv, f"{BUILD}/corpus row"
    if not os.path.isfile(cards.CLASSES):
        return pv, cards.CLASSES
    target = probe.yaml_layout(prog)[0] if os.path.isfile(f"{CONFIG_V}/{prog}.yaml") else f"{CONFIG_V}/{prog}.yaml"
    if not target or not os.path.isfile(target):
        return pv, target or f"{CONFIG_V}/{prog}.yaml target"
    if row["state"] in ("asm", "include_asm") and cards.target_asm(prog, row) is None:
        return pv, (f"{ASM}/{prog}/nonmatchings/{row['tu']}/{func}.s" if row["state"] == "include_asm"
                    else f"{ASM}/{prog}/{row['tu']}.s")
    with open(os.path.join(pack, "draft.c"), errors="replace") as f:
        text = f.read()
    return dict(pv=pv, prog=prog, func=func, row=row, text=text, pack=pack), None


# ---- one program in its snapshot -----------------------------------------------------------------------------------

def fmt(text, body):
    r = subprocess.run(["clang-format", "--style=file", f"--assume-filename={body}"], input=text,
                       capture_output=True, text=True)
    if r.returncode:
        raise RuntimeError(f"clang-format rc {r.returncode}")
    return r.stdout


def write(path, text):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w") as f:
        f.write(text)


def decls(text):
    """{name: (match span, normalised text)} of top-level prototypes and externs."""
    out = {}
    for rx in (cards.PROTO_RE, cards.EXTERN_RE):
        for m in rx.finditer(text):
            out.setdefault(m.group(2), (m.span(), " ".join(m.group(0).split())))
    return out


def declsync_fix(prog, body, cause, func):
    """New body text with declsync's own edit of the body and the named declarations at the program's prevailing
    spelling, or None when nothing changes."""
    with open(body) as f:
        text = f.read()
    new = text
    try:
        edits, _, _, _ = declsync.sync(prog, body, files=[body])
        new = edits.get(body, new)
    except SystemExit:
        pass
    names = set(re.findall(r"\b([A-Za-z_]\w*)\b", cause))
    log = os.path.join(bank.LOGDIR, f"{prog}.{func}.log")
    if os.path.isfile(log):
        with open(log, errors="replace") as f:
            names |= set(QUOTED_RE.findall(f.read()))
    spell = {}
    for p in declsync.unit_files(prog):
        if os.path.abspath(p) == os.path.abspath(body):
            continue
        with open(p, errors="replace") as f:
            for n, (_, s) in decls(f.read()).items():
                spell.setdefault(n, {}).setdefault(s, 0)
                spell[n][s] += 1
    for n, (span, s) in sorted(decls(new).items(), key=lambda x: -x[1][0][0]):  # bottom-up: spans stay valid
        if n in names and n in spell:
            best = sorted(spell[n].items(), key=lambda x: (-x[1], x[0]))[0][0]
            if best != s:
                new = new[:span[0]] + best + new[span[1]:]
    if re.search(r"\bM2C_UNK\b", new) and not re.search(r"^#define M2C_UNK\b", new, re.M):  # the scaffold prelude's
        new = re.sub(r'^(#include "common.h"\n)', r"\1#define M2C_UNK s32\n", new, count=1, flags=re.M)  # spelling
    return new if new != text else None


def cast_fix(prog, body, cause, func):
    """New body text for a call/declaration conflict named in cause (the stop cause + the first-stop bank log's conflict
    lines), or None. `too few|many arguments to function 'X'` / `conflicting types for 'X'` on this body's lines (or in
    the stop cause): every call of X after the draft's own prototype of X made through an unprototyped cast
    `((<draft's return type> (*)())X)(`; the prototype dropped for `conflicting types` only (an arity conflict keeps it,
    the bank's standalone probe needs X declared). `too few|many arguments` on another body's lines: the draft's own
    prototype of X loses its parameter list (`<ret> X();`), its calls unchanged."""
    with open(body) as f:
        text = f.read()
    own, other = set(), set()
    for ln in cause.splitlines():
        for h in CONFLICT_RE.findall(ln):
            (other if ".c:" in ln and f"/{func}.c:" not in ln else own).add(h)
    new = text
    for kind, n in sorted(own):
        mo = next((m for m in cards.PROTO_RE.finditer(new) if m.group(2) == n), None)
        if n == func or mo is None:
            continue
        ret = " ".join(mo.group(1).split())
        head, end = new[:mo.end()], mo.end()
        if kind == "conflicting types for":
            tail = re.match(r"[ \t]*(?:/\*[^\n]*?\*/)?[ \t]*\n", new[end:])  # the prototype's line with its `/* extern */`
            head, end = new[:mo.start()], end + (tail.end() if tail else 0)
        new = head + re.sub(rf"(?<![\w.>]){re.escape(n)}(?=\s*\()", f"(({ret} (*)()){n})", new[end:])
    for kind, n in sorted(other):
        mo = next((m for m in cards.PROTO_RE.finditer(new) if m.group(2) == n), None)
        if kind != "conflicting types for" and n not in {func} | {x for _, x in own} and mo and mo.group(3).strip():
            new = new[:mo.start(3)] + new[mo.end(3):]
    return new if new != text else None


def view(m, n):
    """The view macro body of the body's own declaration match m (cards.PROTO_RE or EXTERN_RE) of n, or None."""
    if m.re is cards.PROTO_RE:
        return f"(({' '.join(m.group(1).split())} (*)({' '.join(m.group(3).split())})){n})"
    d = re.sub(r"^\s*extern\s+", "", m.group(1))
    at = re.search(rf"\b{re.escape(n)}\b", d)
    typ = " ".join(d[:at.start()].split())
    dims = "".join(d[at.end():].split())
    # an array views as an lvalue of the body's array type: `&X`, `X[i]` and decay all work whatever the TU's type (T3.c3)
    return f"(*({typ} (*){dims})&{n})" if "[" in dims else f"(*({typ} *)&{n})"


def tudecl_fix(body, text, log, func, orig=None):
    """[variant A, variant B] body texts (each differing from text) reconciling the body's top-level declarations of
    the symbols named by `conflicting types for|redefinition of|previous declaration of 'X'` in log with the TU's
    prevailing spelling (the diagnostic location not in the body; a prototype, extern or definition header there): A =
    each body declaration -> the TU's spelling,
    `redefinition` -> the body's own definition dropped; B = A plus `#define X <view of the body type>` after the
    declaration and `#undef X` at the body's end, per symbol whose body type differs from the TU's. Both: a symbol
    declared in orig (the body before cast) but not in text (cast dropped its prototype) gets the TU's spelling before
    the body's first definition (the standalone probe needs it declared); a variant using M2C_UNK without defining it
    gets the scaffold prelude's `#define M2C_UNK s32` before its first use (T3.c3)."""
    tu, redef = {}, set()
    me = os.path.abspath(body)
    for ln in log.splitlines():
        mo = TUDECL_RE.match(ln)
        if not mo or mo.group(4) == func:
            continue
        path, line, kind, n = os.path.normpath(mo.group(1)), int(mo.group(2)), mo.group(3), mo.group(4)
        if kind == "redefinition of":
            redef.add(n)
        if os.path.abspath(path) == me or n in tu or not os.path.isfile(path):
            continue
        src = open(path, errors="replace").read()
        off = sum(len(x) + 1 for x in src.split("\n")[:line - 1])
        cand = [(span, s) for rx in (cards.PROTO_RE, cards.EXTERN_RE) for mm in rx.finditer(src) if mm.group(2) == n
                for span, s in [(mm.span(), " ".join(mm.group(0).split()))]]
        cand += [(mm.span(), " ".join(mm.group(0)[:-1].split()) + ";") for mm in declsync.DEF_RE.finditer(src)
                 if mm.group(2) == n]  # a definition's header is the TU's spelling too (T3.c3)
        here = [c for c in cand if c[0][0] <= off + len(src[off:].split("\n", 1)[0]) and c[0][1] >= off]
        if here or cand:
            tu[n] = (here or cand)[0][1]
    own = sorted(((mm.start(), mm.end(), mm) for rx in (cards.PROTO_RE, cards.EXTERN_RE) for mm in rx.finditer(text)
                  if mm.group(2) in tu), key=lambda x: -x[0])
    a, b, seen = text, text, set()
    undef = []
    for s, e, mm in own:  # bottom-up: spans stay valid
        n = mm.group(2)
        if n in seen:
            continue
        seen.add(n)
        mine = " ".join(mm.group(0).split())
        a = a[:s] + tu[n] + a[e:]
        nl = b.find("\n", e)
        nl = len(b) if nl < 0 else nl
        differs = re.sub(r"\b(extern|static)\s+", "", mine) != re.sub(r"\b(extern|static)\s+", "", tu[n])
        macro = f"\n#define {n} {view(mm, n)}" if differs and view(mm, n) else ""
        b = b[:s] + tu[n] + b[e:nl] + macro + b[nl:]
        if macro:
            undef.append(n)
    for n in sorted(redef - {func}):
        for x in ("a", "b"):
            t_ = a if x == "a" else b
            dm = next((m for m in declsync.DEF_RE.finditer(t_) if m.group(2) == n), None)
            if dm:  # a function definition: through its matching brace
                i, depth = dm.end() - 1, 0
                while i < len(t_):
                    depth += {"{": 1, "}": -1}.get(t_[i], 0)
                    i += 1
                    if depth == 0:
                        break
                span = (dm.start(), i)
            else:
                vm = re.search(rf"^(?!extern\b)(?:static\s+)?[A-Za-z_][\w \t\*]*?\b{re.escape(n)}\s*(?:\[[^\]]*\]\s*)*"
                               r"(?:=[^;]*)?;[ \t]*\n?", t_, re.M)
                span = vm.span() if vm else None
            if span:
                t_ = t_[:span[0]] + t_[span[1]:]
            a, b = (t_, b) if x == "a" else (a, t_)
    if undef:
        b = b.rstrip("\n") + "\n" + "".join(f"#undef {n}\n" for n in sorted(undef))
    gone = sorted(n for n in tu if n not in decls(text) and orig is not None and n in decls(orig))
    vs = []
    for v in (a, b):
        dm = declsync.DEF_RE.search(v)
        if gone and dm:
            v = v[:dm.start()] + "".join(tu[n] + "\n" for n in gone) + v[dm.start():]
        um = re.search(r"^.*\bM2C_UNK\b", v, re.M)
        if um and not re.search(r"^#define M2C_UNK\b", v, re.M):
            v = v[:um.start()] + "#define M2C_UNK s32\n" + v[um.start():]
        vs.append(v)
    out = []
    for v in vs:
        if v != text and v not in out:
            out.append(v)
    return out


def tusync_step(pv, prog, func, dname, tu, body, texts, defs, say):
    """(rc, out) of the `tusync` step: per body text (first that banks wins) the other files of the TU declaring func
    (prototype, extern object, call-site cast) get the text's definition spelling (declsync.sync_text force), bank;
    a stop restores those files byte-exact and rebuilds prog. When a header reached from the unit (declsync.header_decls)
    declares func: compatible with the text's definition (same signature, or `()` with the same return) -> the TU's
    column-0 .c prototypes/extern objects of func are removed, never synced; else `TUSYNC HEADER <hdr>:<line> <func>`,
    rc 1, nothing edited (a header is never edited)."""
    files = [p for p in declsync.unit_files(prog, [f"src/{prog}/{tu}.c"])
             if os.path.abspath(p) != os.path.abspath(body)]
    hd = declsync.header_decls(files + [body], func)
    cdecl = re.compile(rf"^(?:extern\s+)?{declsync.TYPE}\s*\b{re.escape(func)}\s*(?:\([^;{{}}()]*\))?\s*;[ \t]*\n?",
                       re.M)
    saved = {p: open(p, "rb").read() for p in files}
    orig = open(body).read()
    rc, out, tried = 1, "", []
    for t in texts:
        t = fmt(t, body)
        sd = [(func, r, ps) for n, r, ps in declsync.definitions(t) if n in (func, dname)][:1]
        if t in tried or not sd:
            continue
        tried.append(t)
        want = declsync.sig(sd[0][1], sd[0][2])
        for h, ln, r, ps in hd:
            if declsync.sig(r, ps) != want and (ps or declsync.norm(r) != want[0]):
                out = f"TUSYNC HEADER {h}:{ln} {func}"
                say(out)
                return 1, out
        edits = {}
        for p in files:
            src = open(p, errors="replace").read()
            new, _, _ = declsync.sync_text(p, cdecl.sub("", src) if hd else src, sd, force=True)
            if new != src:
                edits[p] = new
        if not edits:
            continue
        for p, x in edits.items():
            write(p, x)
        write(body, t)
        say(f"LADDER {pv} tusync")
        rc, out = bank.bank(pv, body, defines=defs)
        if rc == 0:
            return rc, out
        bank.restore(saved)
        write(body, orig)
        bank.rebuild(prog, f"gate-tusync.{prog}")
    return rc, out


def err_key(log):
    """The first non-warning compiler diagnostic of log, its `file:line:` and quoted names stripped; `-` when none."""
    for ln in log.splitlines():
        mo = DIAG_RE.match(ln)
        if mo and not mo.group(1).startswith("warning:"):
            return " ".join(re.sub(r"[`'‘][^`'’\n]*['’]", "", mo.group(1)).split()).rstrip(":") or "-"
    return "-"


def carve_files(prog):
    """The files `carve.py rodata <prog>` may write (record, .mk, yaml, symbols, the overlay unit's D_ line)."""
    return [f"{CONFIG_V}/carve.{prog}.txt", f"{CONFIG_V}/carve.{prog}.mk", f"{CONFIG_V}/{prog}.yaml",
            f"{CONFIG_V}/symbols.{prog}.txt"] + sorted(glob.glob(f"src/{prog}/**/*.c", recursive=True))  # units, role files


def resplit(prog, log):
    """Re-split and rebuild prog in the snapshot; rc. Its asm/ is hardlinked to the tree (cards.LINK) and splat rewrites
    files in place: the links are broken first (a copy)."""
    a = f"{ASM}/{prog}"
    if os.path.isdir(a) and not os.path.exists(a + ".copied"):
        os.rename(a, a + ".lnk")
        subprocess.run(["cp", "-a", a + ".lnk", a], check=True)
        shutil.rmtree(a + ".lnk")
        open(a + ".copied", "w").close()
    return bank.sh(["make", "-s", f"{BUILD}/split/{prog}.stamp"], log) or bank.rebuild(prog, log)


def rodata_step(pv, prog, vram, body, defs, n, say):
    """(rc, out, note) of the `rodata` step: carve.py rodata, re-split + rebuild, bank.bank; on a refusal no bank
    attempt; on a red rebuild or a bank stop every carve-touched file is restored byte-exact, re-split and rebuilt.
    note = `CARVE REFUSE <code>` | `rebuild red` | `bank stop R<k>` | `bank refused` (+ `, restore red`)."""
    log = f"gate-rodata.{prog}"
    saved = {p: (open(p, "rb").read() if os.path.isfile(p) else None) for p in carve_files(prog)}
    r = subprocess.run([sys.executable, "tools/mmx6/carve.py", "rodata", prog, f"0x{vram:08X}", "--bytes", str(n)],
                       capture_output=True, text=True)
    for x in (r.stdout + r.stderr).split("\n"):
        if x.startswith("CARVE "):
            say(x)
    saved.update({p: None for p in carve_files(prog) if p not in saved})
    changed = any((open(p, "rb").read() if os.path.isfile(p) else None) != b for p, b in saved.items())
    if r.returncode:
        mo = re.search(r"CARVE REFUSE (\S+)", r.stdout + r.stderr)
        note = f"CARVE REFUSE {mo.group(1)}" if mo else f"carve rc {r.returncode}"
        if changed:
            bank.restore(saved)
            note += ", restore red" if resplit(prog, log) else ""
        return 1, "", note
    if resplit(prog, log):
        rc, out, note = 1, "", "rebuild red"
    else:
        say(f"LADDER {pv} rodata")
        rc, out = bank.bank(pv, body, defines=defs)
        if rc == 0:
            return 0, out, ""
        mo = STOP_RE.search(out)
        note = f"bank stop R{mo.group(1)}" if mo else "bank refused"
    bank.restore(saved)
    if resplit(prog, log):
        note += ", restore red"
    return rc, out, note


def gate_draft(d, t, say):
    """Result dict of one draft (cwd = the snapshot)."""
    pv, prog, func, row = d["pv"], d["prog"], d["func"], d["row"]
    res = dict(pv=pv, verdict=None, score="-", label="-", note="", draft=os.path.join(d["pack"], "draft.c"),
               banked=False, recovered=None)
    body = layout.new_body(prog, func)
    try:
        text = fmt(d["text"], body)
        names = [x[0] for x in declsync.definitions(text)]
        dname = func if func in names or not names else names[-1]
        psrc = f"drafts/{prog}/{func}.c"
        write(psrc, (f"#define {dname} {func}\n" if dname != func else "") + text)
        state, m, n = cards.score(func, prog, psrc, t)
    except (Exception, SystemExit) as e:
        say(f"GATE {pv} nocompile")
        return dict(res, verdict="nocompile", note=f"gate probe error {type(e).__name__}")
    ok, why, _ = verbatim.check(text)
    if not ok:
        say(f"GATE {pv} verbatim")
        return dict(res, verdict="verbatim", note=f"verbatim refused {why}")
    if state == "nocompile":
        say(f"GATE {pv} nocompile")
        return dict(res, verdict="nocompile")
    res["score"] = f"{m}/{n}"
    if state == "fail":
        say(f"GATE {pv} fail {m}/{n}")
        try:
            target = probe.retail_words(prog, func)
            w, diffs, internal, mm = plateau.residual_retail(plateau.compile_o(psrc), func, target, int(row["vram"], 16))
            label = plateau.classify(w, target, diffs, internal, mm)
            plateau.line(func, label, mm, len(target), "draft")  # printed into the worker's lines
        except (Exception, SystemExit):
            label = "-"
        return dict(res, verdict="fail", label=label)
    say(f"GATE {pv} match {m}/{n}")
    if os.path.exists(body):
        with open(body) as f:
            if f.read() != text:
                say(f"REFUSED {pv} a different body exists at {body}")
                return dict(res, verdict="plumbing", label="refused", note="a different body exists at the shared path")
        created = False
    else:
        write(body, text)
        created = True
    rc, out = bank.bank(pv, body)
    first, steps, log0, cast_text, cast_log = None, [], "", None, ""
    log = os.path.join(bank.LOGDIR, f"{prog}.{func}.log")
    if rc == 1:
        mo = STOP_RE.search(out)
        first = (int(mo.group(1)), mo.group(2)) if mo else (0, out)
        k, cause = first
        # the first stop's log of this body: a later step's bank run rewrites the log
        log0 = open(log, errors="replace").read() if os.path.isfile(log) else ""
        defs = [(dname, func)] if dname != func else []
        if k <= 3 and defs:
            steps.append(("define", None, defs))
        if k in (2, 3) and (cause.startswith("declaration ") or "declsync would edit the body" in cause
                            or "does not compile" in cause):
            steps.append(("declsync", cause, defs))
        if k in (2, 3):
            lines = log0.splitlines()
            steps.append(("cast", "\n".join([cause] + [ln for ln in lines if CONFLICT_RE.search(ln)]), defs))
        if k == 2:
            steps.append(("tudecl", None, defs))
            steps.append(("tusync", None, defs))
        if k == 4 and RODATA_RE.match(cause):
            steps.append(("rodata", cause, defs))
    ro_note, alog, tud = "", log0, []  # alog: the first stop's + every attempt's log (tusync's trigger)
    own = re.compile(rf"(?:conflicting types for|redefinition of|previous declaration of) [`'‘]{re.escape(func)}['’]"
                     rf"|[`'‘]{re.escape(func)}['’] redeclared as different kind of symbol")
    for step, cause, defs in steps:
        orig = open(body).read()
        if step == "rodata":  # a carve, not a body edit: its own attempt and restore (rodata_step)
            rc, out, ro_note = rodata_step(pv, prog, int(row["vram"], 16), body, defs,
                                           int(RODATA_RE.match(cause).group(1)), say)
            if rc == 0:
                res["recovered"] = (first[0], step)
                break
            continue
        if step == "tusync":  # a TU edit, not a body edit: tudecl's start text, then its variants A, B
            if not own.search(alog):
                continue
            rc, out = tusync_step(pv, prog, func, dname, row["tu"], body, tud or [cast_text or orig], defs, say)
            if rc == 0:
                res["recovered"] = (first[0], step)
                break
            continue
        if step in ("declsync", "cast"):
            new = (declsync_fix if step == "declsync" else cast_fix)(prog, body, cause, func)
            if new is None:
                continue
            cands = [new]
        elif step == "tudecl":  # from cast's edited body when cast changed it; its attempt log joins the first stop's
            start = cast_text or orig
            cands = [v for v in tudecl_fix(body, start, log0 + "\n" + cast_log, func, orig) if fmt(v, body) != start]
            tud = [start] + cands
        else:
            cands = [None]
        for new in cands:  # tudecl: variant A, then B; the first that banks wins
            if new is not None:
                write(body, fmt(new, body))  # declsync's spelling is whitespace-normalised: re-format (format-check)
            say(f"LADDER {pv} {step}")  # diagnostics: the step of the bank attempt whose RECONCILE line follows
            rc, out = bank.bank(pv, body, defines=defs)
            alog += "\n" + (open(log, errors="replace").read() if os.path.isfile(log) else "")
            if step == "cast":
                cast_text = open(body).read()
                cast_log = open(log, errors="replace").read() if os.path.isfile(log) else ""
            if rc == 0:
                break
            write(body, orig)
        if rc == 0:
            res["recovered"] = (first[0], step)
            break
    if rc == 0:
        if res["recovered"]:
            say(f"RECOVERED {pv} R{res['recovered'][0]} via {res['recovered'][1]}")
        say(f"BANKED {pv} {row['words']}")
        return dict(res, verdict="banked", banked=True, draft=body)
    if created and os.path.exists(body):
        os.remove(body)
    if first is None:
        cause = out.split(" refused: ", 1)[-1]
        say(f"REFUSED {pv} {cause}")
        return dict(res, verdict="plumbing", label="refused", note=f"bank refused {cause}")
    k, cause = first
    if ro_note:
        cause += f"; rodata {ro_note}"
    key = err_key(log0)
    say(f"STOPPED {pv} R{k}: {cause}; error {key}")
    if k == 5:
        return dict(res, verdict="fail", label="hash", note=f"bank stopped R5 {cause}; error {key}")
    return dict(res, verdict="plumbing", label=f"R{k}", note=f"bank stopped R{k} {cause}; error {key}")


def src_sums():
    return {p: bank.sha1(p) for p in sorted(glob.glob("src/**/*", recursive=True)) if os.path.isfile(p)}


def cfg_sums(prog):
    """The carve-touched config files of prog (carve_files), applied back under src/'s conflict rule."""
    return {p: bank.sha1(p) for p in carve_files(prog) if p.startswith("config/") and os.path.isfile(p)}


def worker(prog, drafts, t):
    """One program: lock, snapshot, drafts serially; returns lines, results and the changes to apply."""
    out = dict(prog=prog, lines=[], results=[], changes={}, start={}, reg_rows=[], t0=time.time(), t1=0.0,
               locked=False, error="")
    fd = lock(prog)
    if fd is None:
        out.update(locked=True, t1=time.time())
        return out
    here, snap = os.getcwd(), None
    buf = io.StringIO()
    try:
        snap = snapshot(prog)
        os.chdir(snap)
        start = dict(src_sums(), **cfg_sums(prog))
        reg0 = open(bank.REGISTRY).read().split("\n") if os.path.isfile(bank.REGISTRY) else []
        with contextlib.redirect_stdout(buf):
            for d in drafts:
                out["results"].append(gate_draft(d, t, lambda s: print(s, flush=True)))
        end = dict(src_sums(), **cfg_sums(prog))
        for p in sorted(set(start) | set(end)):
            if start.get(p) != end.get(p):
                out["start"][p] = start.get(p)
                out["changes"][p] = open(p, "rb").read() if p in end else None
        reg1 = open(bank.REGISTRY).read().split("\n") if os.path.isfile(bank.REGISTRY) else []
        out["reg_rows"] = [x for x in reg1 if x and x not in set(reg0)]
    except (Exception, SystemExit) as e:
        out["error"] = f"{type(e).__name__}: {e}"
    finally:
        os.chdir(here)
        if snap:
            shutil.rmtree(snap, ignore_errors=True)
        os.close(fd)
        out["lines"] = [x for x in buf.getvalue().split("\n") if x]
        out["t1"] = time.time()
    return out


def _worker(args):
    return worker(*args)


# ---- the tree side -------------------------------------------------------------------------------------------------

def apply_back(w, say):
    """True when every change of worker w was applied (none when any tree file changed since its snapshot)."""
    os.makedirs(LOCKS, exist_ok=True)
    with open(os.path.join(LOCKS, "apply.lock"), "w") as lf:
        fcntl.flock(lf, fcntl.LOCK_EX)
        bad = [p for p in w["changes"] if file_sha(p) != w["start"][p]]
        for p in bad:
            say(f"GATE APPLY CONFLICT {p}")
        if bad:
            return False
        for p, b in sorted(w["changes"].items()):
            if b is None:
                os.remove(p)
            else:
                os.makedirs(os.path.dirname(p), exist_ok=True)
                with open(p, "wb") as f:
                    f.write(b)
        if w["reg_rows"]:
            text = open(bank.REGISTRY).read() if os.path.isfile(bank.REGISTRY) else bank.REGISTRY_HEAD
            have = set(text.split("\n"))
            add = [x for x in w["reg_rows"] if x not in have]
            if add:
                with open(bank.REGISTRY, "w") as f:
                    f.write(text + ("" if text.endswith("\n") else "\n") + "\n".join(add) + "\n")
    return True


def open_members(key, rows):
    cls = propagate.load_classes().get(key) or []
    gated = {t[3] for _, t in propagate.registry_rows() if t[0] == key and t[4] == "gated"}
    return [m for m in cls if rows.get(m, {}).get("state") in ("asm", "include_asm") and propagate.pv(m) not in gated]


def note_ok(s):
    s = s[:400]
    return s if not (journal.REG_RE.search(s) or journal.ASM_RE.search(s)) else ""


def lever_of(pack):
    """The journal `lever`: <pack>/<f> when verdict.json's `lever` names an existing file in the pack, else `-` (its
    status is never read, G50)."""
    try:
        with open(os.path.join(pack, "verdict.json")) as f:
            f_ = json.load(f).get("lever")
    except (OSError, ValueError, AttributeError):
        return "-"
    if not isinstance(f_, str) or not f_ or os.path.isabs(f_) or ".." in f_.split("/") or any(c.isspace() for c in f_):
        return "-"
    return os.path.join(pack, f_) if os.path.isfile(os.path.join(pack, f_)) else "-"


def run(wave, root, jpath, j, prop, say=print):
    """(rc, info) of one gate run (cwd = the repo root)."""
    reap()
    rows = {(r["prog"], int(r["vram"], 16)): r for r in map(json.loads, open(cards.FUNCS))} \
        if os.path.isfile(cards.FUNCS) else {}
    packs = sorted(p for p in glob.glob(os.path.join(root, wave, "*")) if os.path.isdir(p))
    rc, results, metas, by_prog = 0, {}, {}, {}
    for pack in packs:
        d, miss = inputs(pack, rows)
        if miss:
            say(f"GATE {d} MISSING {miss}")
            results[pack] = dict(pv=d, verdict="missing", score="-", label="-", note=f"missing {miss}",
                                 draft=os.path.join(pack, "draft.c"), banked=False, recovered=None)
            pj = os.path.join(pack, "pack.json")
            metas[pack] = json.load(open(pj)) if os.path.isfile(pj) else None
            continue
        metas[pack] = dict(pv=d["pv"], func=d["func"], words=d["row"]["words"])
        by_prog.setdefault(d["prog"], []).append(d)
    info = dict(intervals={}, results=results)
    t = cards.triple()
    applied, banked_pvs = set(), []
    order = sorted(by_prog, key=lambda p: (-len(by_prog[p]), p))
    if order:
        with multiprocessing.get_context("fork").Pool(min(j, len(order))) as pool:
            for w in pool.imap_unordered(_worker, [(p, by_prog[p], t) for p in order]):
                prog = w["prog"]
                info["intervals"][prog] = (w["t0"], w["t1"])
                for x in w["lines"]:
                    say(x)
                packs_of = [d["pack"] for d in by_prog[prog]]
                if w["locked"] or w["error"]:
                    say(f"GATE LOCKED {prog}" if w["locked"] else f"GATE WORKER {prog} error {w['error']}")
                    rc = 1
                    continue  # its drafts stay no-verdict
                ok = apply_back(w, say)
                for pack, r in zip(packs_of, w["results"]):
                    if r["banked"] and not ok:
                        r = dict(r, verdict="plumbing", banked=False, label="conflict", note="apply-back conflict")
                    results[pack] = r
                if not ok:
                    rc = 1
                    continue
                if w["changes"]:
                    applied.add(prog)
                banked_pvs += [r["pv"] for r in w["results"] if r["banked"]]
    for prog in sorted(applied):  # re-split first: a rodata carve changed the yaml/symbols (a no-op otherwise)
        if bank.sh(["make", "-s", f"{BUILD}/split/{prog}.stamp"], "gate-apply") or bank.rebuild(prog, "gate-apply"):
            say(f"GATE REBUILD {prog} red (log {bank.LOGDIR}/gate-apply.log)")
            rc = 1
    if banked_pvs and prop:
        rows = {(r["prog"], int(r["vram"], 16)): r for r in map(json.loads, open(cards.FUNCS))}
        keys = sorted({t[0] for _, t in propagate.registry_rows() if t[1] == t[3] and t[1] in banked_pvs})
        for key in keys:
            if not open_members(key, rows):
                say(f"PROPAGATE {key} skipped: no open members")
                continue
            try:
                g, n, _ = propagate.propagate(key, False)
                say(f"PROPAGATE {key} gated {g} of {n} members")
            except SystemExit as e:
                say(f"PROPAGATE {key} refused: {e}")
    if banked_pvs:
        r = subprocess.run([sys.executable, "tools/mmx6/sig.py", "--rescan"], capture_output=True, text=True)
        say((r.stdout.strip().split("\n") or [""])[-1] if r.returncode == 0 else f"GATE RESCAN rc {r.returncode}")
    a = b = c = words = rec = 0
    for pack in packs:
        r, meta = results.get(pack), metas.get(pack)
        if r is None or r["verdict"] == "missing":
            c += 1
        elif r["banked"]:
            a += 1
            words += meta["words"]
            rec += bool(r["recovered"])
        else:
            b += 1
        if r is None or not meta or not meta.get("pv") or not meta.get("words"):
            continue
        record = dict(wave=wave, pv=meta["pv"], func=meta["func"], words=meta["words"], band=journal.band(meta["words"]),
                      runs=1, verdict=r["verdict"], score=r["score"], label=r["label"], draft=r["draft"],
                      lever=lever_of(pack),
                      notes=note_ok(r["note"] or f"gate {r['verdict']}") or f"gate {r['verdict']}")
        if journal.append(jpath, json.dumps(record), say):
            rc = 1
    say(f"GATE {wave} drafts {len(packs)} = banked {a} + failed {b} + no-verdict {c}")
    if a + b + c != len(packs):
        rc = 1
    say(f"WAVE {wave} banked {a} ({words} instructions) of {len(packs)} drafts; recovered {rec}")
    return rc, info


def main():
    os.chdir(ROOT)
    ap = argparse.ArgumentParser(description=__doc__.split("\n", 1)[0])
    ap.add_argument("--wave")
    ap.add_argument("--root", default="waves")
    ap.add_argument("--journal", default="campaign/journal.jsonl")
    ap.add_argument("-j", type=int, default=3, choices=(1, 2, 3))
    ap.add_argument("--no-propagate", action="store_true")
    a = ap.parse_args()
    if not (a.wave and re.fullmatch(r"W\d+|W-[a-z0-9]+", a.wave)):
        ap.error("need --wave W<n>")
    return run(a.wave, a.root, a.journal, a.j, not a.no_propagate)[0]


if __name__ == "__main__":
    sys.exit(main())
