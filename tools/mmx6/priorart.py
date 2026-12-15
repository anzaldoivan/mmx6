"""priorart.py -- prior art per residue function: X5 twin, mmx4 partner, prototype, PC port (stdlib; 3.0 T11).

    priorart.py --build   -> campaign/priorart.tsv (private; names, addresses, hashes, paths only, G12)
    priorart.py --check   rc 0 iff a rebuild equals the tracked campaign/priorart.tsv
    priorart.py --count   markdown table: per blocker class, rows with each source and with any source
    priorart.py --self-test  throwaway git repos (under .run/<phase>/priorart-selftest, removed at the end) for the
                          X5 C rules below; rc 0 iff every planted case passes

Rows: every campaign/ledger.tsv game row (col7 != `vendor`), sorted (prog, vram). Columns
`prog vram func blocker x5 x4 proto pc`, `-` when none; `#` header lines name each input and its commit.
- x5: `<c|asm>:<X5 unit>:<vram>:<name>`, `;`-joined, c first then (unit, vram). Sources: the X6 row's body-hash group
  in mmx5-dev docs/oracle/x6-twins.tsv at HEAD, campaign/x4/x5-leads.tsv (sig leads), docs/leads/x5.tsv code rows.
  C at mmx5-dev HEAD (READ ONLY, `git show`/`ls-tree`/`git grep HEAD`; working tree ignored; the twins state column is
  stale): config/layout.tsv names each function's file (col0 name, col1 binary main|rockx5|shared, col2 overlay,
  col4 path). A function is C unless that file, or a quoted body it includes transitively, has an INCLUDE_ASM naming
  it: its layout name, its config/names.tsv old name (image `slus` before 57e38ac8, `main` after), an `_ovlNN`-stripped
  OVL(name) base, or a `#define` alias of one of these (the merged units' `#define <body> <func>` blocks). The main
  executable prints as unit `slus` whichever way mmx5-dev spells it (`slus` or `main`, src/slus -> src/main at
  57e38ac8). A name resolving to two files or two vrams is reported as `PRIORART: ambiguous:` on stderr and none of
  its candidates counts C. The stem fallback (for a name layout.tsv lacks) reads src/main|src/slus/<stem>.c and
  src/rockx5/ovlNN/<stem>.c. Name: names.tsv rename.
- x4: `<c|asm>:<mmx4 path>:<function>` from campaign/x4/partners.tsv; c iff at the config/refs.toml mmx4 pin the file
  defines the function as C (a top-level definition line, no INCLUDE_ASM of it). Clone: .run/mmx4 (`mx.sh pull`);
  refused when it lacks the pin. No fetch.
- proto: `<build>:<state>` `,`-joined sorted unique, docs/leads/proto.tsv rows whose retail = `<prog>:0x<vram>`.
- pc: `0x<x86>` `,`-joined, docs/leads/pc-port.md `## Function pairing` bullets (`` `name` = x86 0xA ``) and its
  "Callee twins found on the way" lists (`name 0xA`), all main; name -> vram by the ledger func column,
  `func_XXXXXXXX` or a bare 0x8... address.
"""
import argparse
import os
import re
import subprocess
import sys
import tomllib
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MMX5 = ROOT.parent / "mmx5-dev"
MMX4 = ROOT / ".run" / "mmx4"
OUT = ROOT / "campaign" / "priorart.tsv"
LEDGER = "campaign/ledger.tsv"
X5_LEADS = "campaign/x4/x5-leads.tsv"
PARTNERS = "campaign/x4/partners.tsv"
X5_TSV = "docs/leads/x5.tsv"
PROTO = "docs/leads/proto.tsv"
PCPORT = "docs/leads/pc-port.md"
TWINS = "docs/oracle/x6-twins.tsv"  # in mmx5-dev
sys.path.insert(0, str(Path(__file__).resolve().parent))
from paths import MAIN as EXE, prog_key  # noqa: E402  (3.3 T38: mmx5's x6-twins, x5-leads keep the old key)
from ledger import stage  # noqa: E402  (col 7 `<stage>[~<cause>]`, T20)


def git(repo, *args):
    r = subprocess.run(["git", "-C", str(repo), *args], capture_output=True, text=True)
    if r.returncode == 1 and args[0] == "grep" and not r.stderr.strip():
        return ""  # git grep exits 1 on no match (mmx5-dev had no INCLUDE_ASM left by be188980)
    if r.returncode:
        sys.exit(f"PRIORART: git -C {repo} {' '.join(args)} failed: {r.stderr.strip()}")
    return r.stdout


def rows_tsv(path):
    return [ln.split("\t") for ln in (ROOT / path).read_text().splitlines() if ln and not ln.startswith("#")]


def key(prog, vram):
    return prog_key(prog), int(vram, 16)


def ledger_rows():
    out = []
    for c in rows_tsv(LEDGER):
        if stage(c[6]) != "vendor":
            out.append((c[0], int(c[1], 16), c[2], stage(c[6])))
    out.sort(key=lambda r: (r[0], r[1]))
    return out


# ---- X5 (mmx5-dev HEAD) ----
def x5_state(head):
    files = git(MMX5, "ls-tree", "-r", "--name-only", head, "src").split()
    tracked = set(files)
    names, renamed = {}, {}  # old -> new; new -> {old} (image `slus` before 57e38ac8, `main` after)
    for ln in git(MMX5, "show", f"{head}:config/names.tsv").splitlines()[1:]:
        c = ln.split("\t")
        if len(c) >= 5 and c[0] == "function":
            names[c[3]] = c[4]
            renamed.setdefault(c[4], set()).add(c[3])
    text = {}

    def body(p):
        if p not in text:
            text[p] = git(MMX5, "show", f"{head}:{p}")
        return text[p]

    incs = {}  # file -> quoted includes, one git grep pass over the tree
    for ln in git(MMX5, "grep", "-n", "-E", r'^[[:space:]]*#[[:space:]]*include[[:space:]]*"', head, "--", "src").splitlines():
        c = ln.split(":", 3)
        m = re.match(r'\s*#\s*include\s*"([^"]+)"', c[3]) if len(c) == 4 else None
        if m:
            incs.setdefault(c[1], []).append(m.group(1))
    asm = {}
    for f in git(MMX5, "grep", "-l", "INCLUDE_ASM", head, "--", "src").splitlines():
        p = f.split(":", 1)[1]
        asm[p] = body(p)

    def resolve(p, inc):
        for q in (os.path.normpath(os.path.join(os.path.dirname(p), inc)),
                  os.path.normpath(os.path.join("src", inc)), os.path.normpath(inc)):
            if q in tracked:
                return q
        return None

    macro = re.compile(r"^\s*#\s*define\s+(\w+)\s+(\w+)\s*$")

    def asm_spellings(path, spells):
        """(INCLUDE_ASM text, names in scope) for path and the bodies it includes transitively."""
        out, seen = [], set()

        def walk(p, sp):
            if p in seen:
                return
            seen.add(p)
            txt = body(p)
            sp = sp | {m.group(1) for ln in txt.splitlines() if (m := macro.match(ln)) and m.group(2) in sp}
            if p in asm:
                out.append((asm[p], sp))
            for inc in incs.get(p, ()):
                q = resolve(p, inc)
                if q:
                    walk(q, sp)

        walk(path, set(spells))
        return out

    state = {}  # (unit, vram) -> C?: config/layout.tsv names each function's file; INCLUDE_ASM naming it = asm
    files_of = {}  # name -> {(unit, vram, path)}: a second entry is reported, never picked
    amb = []
    for ln in git(MMX5, "show", f"{head}:config/layout.tsv").splitlines():
        c = ln.split("\t")
        if ln.startswith("#") or len(c) < 5:
            continue
        name, binary, overlay, path = c[0], c[1], c[2], c[4]
        if overlay != "-":
            unit = overlay
        elif binary in ("main", "slus"):
            unit = "slus"
        else:
            continue  # src/shared rows are body templates, reached through the unit that includes them
        olds = sorted(renamed.get(name, {name}))
        if len(olds) > 1:
            amb.append(f"name {name} -> {len(olds)} vrams ({', '.join(olds)})")
            continue
        old = olds[0]
        m = re.fullmatch(r"(?:func|D)_([0-9A-F]{8})(?:_(ovl\d+))?", old)
        if not m:
            continue
        if m.group(2) and m.group(2) != unit:
            amb.append(f"name {name} -> {old} in {m.group(2)}, layout says {unit}")
            continue
        k = (unit, int(m.group(1), 16))
        files_of.setdefault(name, set()).add((k[0], k[1], path))
        spells = {name, old}
        for n in (name, old):  # the OVL(name) twin: a shared body may spell it without the _ovlNN suffix
            spells.add(re.sub(r"_ovl\d+$", "", n))
        is_c = not asm or not any(re.search(rf"INCLUDE_ASM\s*\([^)]*\b{re.escape(s)}\b", t)
                                  for t, sp in asm_spellings(path, spells) for s in sp)
        state[k] = state.get(k, True) and is_c
    for name, seen in files_of.items():
        if len(seen) > 1:
            amb.append(f"name {name} -> {len(seen)} files/units "
                       f"({', '.join(f'{u}:0x{v:08X}:{p}' for u, v, p in sorted(seen))})")
    for a in amb:
        print(f"PRIORART: ambiguous: {a}", file=sys.stderr)
    cset = {k for k, v in state.items() if v}
    asm_files = set(asm)
    for f in files:  # fallback: the old stem rule, for a name config/layout.tsv lacks
        if not f.endswith(".c") or f in asm_files:
            continue
        stem = renamed.get(Path(f).stem, {Path(f).stem})
        if len(stem) > 1:
            continue  # ambiguous, already reported by the layout row that names it
        m = re.fullmatch(r"(?:func|D)_([0-9A-F]{8})(?:_(ovl\d+))?", next(iter(stem)))
        if not m:
            continue
        if f.startswith(("src/slus/", "src/main/")) and not m.group(2):
            k = ("slus", int(m.group(1), 16))
        elif f.startswith("src/rockx5/"):
            d = re.search(r"/ovl\d+/", f)
            unit = d.group(0)[1:-1] if d else m.group(2)
            if not unit:
                continue
            k = (unit, int(m.group(1), 16))
        else:
            continue
        spells = {Path(f).stem} | stem
        if k not in state and not any(re.search(rf"INCLUDE_ASM\s*\([^)]*\b{re.escape(s)}\b", t)
                                      for t, sp in asm_spellings(f, spells) for s in sp):
            cset.add(k)
    return cset, names


def unit_norm(unit):
    """The main executable prints as `slus` (mmx5-dev: src/slus before 57e38ac8, src/main and unit `main` after)."""
    return "slus" if unit in ("slus", "main") else unit


def x5_name(unit, vram, name, names):
    unit = unit_norm(unit)
    if name in ("", "-"):
        name = f"func_{vram:08X}" if unit == "slus" else f"func_{vram:08X}_{unit}"
    return names.get(name, name)


def x5_map(head, cset, names):
    """(prog, vram) -> {(unit, vram): name}; twins: (prog, vram) -> same."""
    twins = {}
    groups = {}
    for ln in git(MMX5, "show", f"{head}:{TWINS}").splitlines():
        c = ln.split("\t")
        if len(c) < 7:
            continue
        groups.setdefault(c[0], []).append(c)
    for rows in groups.values():
        x5 = [(r[3], int(r[4], 16), r[5]) for r in rows if r[2] == "X5"]
        for r in rows:
            if r[2] == "X6":
                d = twins.setdefault(key(r[3], r[4]), {})
                for u, v, n in x5:
                    d[(unit_norm(u), v)] = x5_name(u, v, n, names)
    allm = {k: dict(v) for k, v in twins.items()}
    for c in rows_tsv(X5_LEADS):
        u, v = unit_norm(c[4]), int(c[5], 16)
        allm.setdefault(key(c[0], c[1]), {})[(u, v)] = x5_name(u, v, c[6], names)
    for c in rows_tsv(X5_TSV)[1:]:
        if len(c) < 4 or not c[3].startswith("code"):
            continue
        a = re.fullmatch(r"(?:(\S+) )?0x([0-9A-F]{8})", c[1])
        b = re.match(r"X5 (?:(slus|ovl\d+) )?(?:0x([0-9A-F]{8})|func_([0-9A-F]{8})(?:_(ovl\d+))?)", c[2])
        if not a or not b:
            continue
        u = unit_norm(b.group(1) or b.group(4) or "slus")
        v = int(b.group(2) or b.group(3), 16)
        allm.setdefault(key(a.group(1) or EXE, a.group(2)), {})[(u, v)] = x5_name(u, v, "", names)
    return allm, twins


def x5_value(d, cset):
    if not d:
        return "-"
    items = sorted(d.items(), key=lambda kv: (kv[0] not in cset, kv[0]))
    return ";".join(f"{'c' if k in cset else 'asm'}:{k[0]}:0x{k[1]:08X}:{n}" for k, n in items)


# ---- X4 (mmx4 pin) ----
def x4_pin():
    refs = tomllib.loads((ROOT / "config/refs.toml").read_text())
    pin = next(r["ref"] for r in refs["ref"] if r["name"] == "mmx4")
    r = subprocess.run(["git", "-C", str(MMX4), "cat-file", "-e", f"{pin}^{{commit}}"], capture_output=True)
    if r.returncode:
        sys.exit(f"PRIORART: {MMX4} lacks the mmx4 pin {pin} (rebuild: bash tools/docker/mx.sh run python3 "
                 f"tools/mmx6/x4share.py --triple gcc2.95.2-psx-aspsx2.86 && bash tools/docker/mx.sh pull .run/mmx4); "
                 f"refused")
    return pin


def x4_map(pin):
    src = {}
    out = {}
    for c in rows_tsv(PARTNERS):
        path, fn = c[5], c[6]
        if path not in src:
            src[path] = git(MMX4, "show", f"{pin}:{path}")
        text = src[path]
        f = re.escape(fn)
        is_asm = re.search(rf"^\s*INCLUDE_ASM\([^)]*\b{f}\s*\)", text, re.M)
        is_def = re.search(rf"^[A-Za-z_][^;=\n]*\b{f}\s*\([^;]*$", text, re.M)
        out[key(c[0], c[1])] = f"{'c' if is_def and not is_asm else 'asm'}:{path}:{fn}"
    return out


# ---- proto, pc ----
def proto_map():
    out = {}
    for c in rows_tsv(PROTO):
        if c[3] != "-":
            p, v = c[3].split(":")
            out.setdefault(key(p, v), set()).add(f"{c[0]}:{c[4]}")
    return {k: ",".join(sorted(v)) for k, v in out.items()}


def pc_map(ledger):
    text = (ROOT / PCPORT).read_text()
    sec = text.split("\n## Function pairing", 1)[1].split("\n## ", 1)[0]
    byname = {f: v for p, v, f, _ in ledger if p == EXE}
    pairs = re.findall(r"`(\w+)` = x86 (0x[0-9A-F]+)", sec)
    for m in re.finditer(r"Callee twins found on the way:(.*?)(?=\n\s*- |\Z)", sec, re.S):
        body = m.group(1).split(". Log:")[0]
        pairs += re.findall(r"(\w+)\s+(0x[0-9A-F]+)", body)
    out = {}
    for name, x86 in pairs:
        if name in byname:
            v = byname[name]
        elif re.fullmatch(r"func_[0-9A-F]{8}", name):
            v = int(name[5:], 16)
        elif re.fullmatch(r"0x8[0-9A-F]{7}", name):
            v = int(name, 16)
        else:
            continue
        out.setdefault((EXE, v), set()).add(x86)
    return {k: ",".join(sorted(s, key=lambda a: int(a, 16))) for k, s in out.items()}


def blob(path):
    return git(ROOT, "hash-object", path).strip()[:7]


def build():
    ledger = ledger_rows()
    head = git(MMX5, "rev-parse", "HEAD").strip()
    pin = x4_pin()
    cset, names = x5_state(head)
    x5m, twins = x5_map(head, cset, names)
    x4m, pm, pcm = x4_map(pin), proto_map(), pc_map(ledger)
    lines = [
        "# campaign/priorart.tsv -- generated by tools/mmx6/priorart.py --build; do not edit (names, addresses, paths only)",
        f"# x5: mmx5-dev {TWINS} + C state at mmx5-dev HEAD {head}",
        f"# x4: mmx4 pin {pin} via {PARTNERS} blob {blob(PARTNERS)}",
        "# inputs (blob ids): " + " ".join(f"{p}@{blob(p)}" for p in (LEDGER, X5_LEADS, X5_TSV, PROTO, PCPORT)),
        "# prog\tvram\tfunc\tblocker\tx5\tx4\tproto\tpc",
    ]
    rows = []
    for p, v, f, b in ledger:
        k = (p, v)
        r = [p, f"0x{v:08X}", f, b, x5_value(x5m.get(k, {}), cset), x4m.get(k, "-"), pm.get(k, "-"), pcm.get(k, "-")]
        rows.append(r)
        lines.append("\t".join(r))
    return "\n".join(lines) + "\n", rows, head, twins, cset


def bclass(b):
    return "member-of" if b.startswith("member-of:") else b


def count(rows):
    cols = ["n", "x5 twin", "x5 C", "x4 partner", "x4 C", "proto", "pc", "any"]
    tab = {}
    for r in rows:
        x5, x4, pr, pc = r[4], r[5], r[6], r[7]
        x5c = any(e.startswith("c:") for e in x5.split(";"))
        x4c = x4.startswith("c:")
        v = [1, x5 != "-", x5c, x4 != "-", x4c, pr != "-", pc != "-", x5c or x4c or pr != "-" or pc != "-"]
        for cl in (bclass(r[3]), "total"):
            t = tab.setdefault(cl, [0] * len(cols))
            for i, x in enumerate(v):
                t[i] += int(x)
    out = ["| blocker | " + " | ".join(cols) + " |", "|---" * (len(cols) + 1) + "|"]
    for cl in sorted(k for k in tab if k != "total") + ["total"]:
        out.append(f"| {cl} | " + " | ".join(str(x) for x in tab[cl]) + " |")
    return "\n".join(out)


def self_test():
    """Planted repos: main/ovl/merged units, names.tsv rename, shared chain, OVL(name)/alias, ambiguity."""
    import contextlib
    import io
    import shutil
    from renamecov import phase_scratch

    tmp = phase_scratch(ROOT) / "priorart-selftest"
    shutil.rmtree(tmp, ignore_errors=True)
    tmp.mkdir(parents=True)
    hdr = "kind\timage\tscope\told_name\tnew_name\tdecision\tevidence\treason\n"
    layhdr = "# unit\tbinary\toverlay\tsystem\tpath\tcu\tcu_system\n"
    fails = []

    def state(case, files):
        d = tmp / case
        for p, txt in files.items():
            q = d / p
            q.parent.mkdir(parents=True, exist_ok=True)
            q.write_text(txt)
        for cmd in (["init", "-q"], ["add", "-A"],
                    ["-c", "user.email=selftest@example.invalid", "-c", "user.name=selftest",
                     "commit", "-qm", case]):
            subprocess.run(["git", "-C", str(d), *cmd], check=True, capture_output=True)
        global MMX5
        old, MMX5 = MMX5, d
        err = io.StringIO()
        try:
            with contextlib.redirect_stderr(err):
                return x5_state("HEAD")[0], err.getvalue()
        finally:
            MMX5 = old

    def check(case, cond, what):
        if not cond:
            fails.append(f"{case}: {what}")

    try:
        # src/main unit file, no INCLUDE_ASM anywhere (git grep rc 1, empty stderr)
        c, e = state("main-c", {
            "config/names.tsv": hdr,
            "config/layout.tsv": layhdr + "func_00001000\tmain\t-\t-\tsrc/main/1000.c\t00001000\t-\n",
            "src/main/1000.c": '#include "types.h"\n',
        })
        check("main-c", ("slus", 0x1000) in c and "ambiguous" not in e, "src/main unit row not c")

        # ovl unit file
        c, e = state("ovl-c", {
            "config/names.tsv": hdr,
            "config/layout.tsv": layhdr
            + "func_00002000_ovl01\trockx5\tovl01\t-\tsrc/rockx5/ovl01/2000.c\t00002000_ovl01\t-\n",
            "src/rockx5/ovl01/2000.c": '#include "types.h"\n',
        })
        check("ovl-c", ("ovl01", 0x2000) in c, "ovl unit row not c")

        # merged unit file: one path holds several functions through #define + shared body
        c, e = state("merged-c", {
            "config/names.tsv": hdr,
            "config/layout.tsv": layhdr
            + "func_00003000\tmain\t-\t-\tsrc/main/3000.c\t00003000\t-\n"
            + "func_00003004\tmain\t-\t-\tsrc/main/3000.c\t00003004\t-\n",
            "src/main/3000.c": '#define body_a func_00003000\n#include "shared/body_a.c"\n#undef body_a\n'
                               '#define body_b func_00003004\n#include "shared/body_b.c"\n#undef body_b\n',
            "src/shared/body_a.c": "void body_a(void) {}\n",
            "src/shared/body_b.c": "void body_b(void) {}\n",
        })
        check("merged-c", {("slus", 0x3000), ("slus", 0x3004)} <= c and "ambiguous" not in e,
              "merged unit rows not c")

        # names.tsv rename under the new image `main`
        c, e = state("rename-c", {
            "config/names.tsv": hdr + "function\tmain\t\tfunc_0000B000\tstage_fn\taccepted\t-\t-\n",
            "config/layout.tsv": layhdr + "stage_fn\tmain\t-\t-\tsrc/main/B000.c\t0000B000\t-\n",
            "src/main/B000.c": "void stage_fn(void) {}\n",
        })
        check("rename-c", ("slus", 0xB000) in c, "names.tsv main rename not resolved")

        # a.c includes shared/b.c includes shared/c.c: the INCLUDE_ASM two levels down counts
        c, e = state("chain-asm", {
            "config/names.tsv": hdr,
            "config/layout.tsv": layhdr + "func_00005000\tmain\t-\t-\tsrc/main/5000.c\t00005000\t-\n",
            "src/main/5000.c": '#include "shared/5000_b.c"\n',
            "src/shared/5000_b.c": '#include "shared/5000_c.c"\n',
            "src/shared/5000_c.c": 'INCLUDE_ASM("asm/us/main/nonmatchings/5000", func_00005000);\n',
        })
        check("chain-asm", ("slus", 0x5000) not in c, "shared include chain INCLUDE_ASM not seen")

        # OVL(name): the body spells the twin without the _ovlNN suffix
        c, e = state("ovl-name-asm", {
            "config/names.tsv": hdr,
            "config/layout.tsv": layhdr
            + "func_00004000_ovl02\trockx5\tovl02\t-\tsrc/rockx5/ovl02/4000.c\t00004000_ovl02\t-\n",
            "src/rockx5/ovl02/4000.c": '#define body_4000 func_00004000_ovl02\n'
                                       '#include "shared/4000.c"\n#undef body_4000\n',
            "src/shared/4000.c": 'INCLUDE_ASM("asm/us/rockx5/ovl02/nonmatchings/4000", OVL(func_00004000));\n',
        })
        check("ovl-name-asm", ("ovl02", 0x4000) not in c, "OVL(name) INCLUDE_ASM not seen")

        # INCLUDE_ASM naming the #define alias instead of the function
        c, e = state("alias-asm", {
            "config/names.tsv": hdr,
            "config/layout.tsv": layhdr + "func_00006000\tmain\t-\t-\tsrc/main/6000.c\t00006000\t-\n",
            "src/main/6000.c": '#define body_6000 func_00006000\n#include "shared/6000.c"\n#undef body_6000\n',
            "src/shared/6000.c": 'INCLUDE_ASM("asm/us/main/nonmatchings/6000", body_6000);\n',
        })
        check("alias-asm", ("slus", 0x6000) not in c, "#define alias INCLUDE_ASM not seen")

        # one name in two files: reported, and C only if every file is C
        c, e = state("ambiguous-files", {
            "config/names.tsv": hdr,
            "config/layout.tsv": layhdr
            + "func_00007000\tmain\t-\t-\tsrc/main/7000a.c\t00007000\t-\n"
            + "func_00007000\tmain\t-\t-\tsrc/main/7000b.c\t00007000\t-\n",
            "src/main/7000a.c": "void a(void) {}\n",
            "src/main/7000b.c": 'INCLUDE_ASM("asm/us/main/nonmatchings/7000", func_00007000);\n',
        })
        check("ambiguous-files", ("slus", 0x7000) not in c and "ambiguous" in e,
              "two files not reported/made asm")

        # one name in two names.tsv vrams: reported, neither picked
        c, e = state("ambiguous-vrams", {
            "config/names.tsv": hdr
            + "function\tmain\t\tfunc_00009000\tshared_fn\taccepted\t-\t-\n"
            + "function\tmain\t\tfunc_00009004\tshared_fn\taccepted\t-\t-\n",
            "config/layout.tsv": layhdr + "shared_fn\tmain\t-\t-\tsrc/main/9000.c\t00009000\t-\n",
            "src/main/9000.c": "void shared_fn(void) {}\n",
        })
        check("ambiguous-vrams", ("slus", 0x9000) not in c and ("slus", 0x9004) not in c
              and "ambiguous" in e, "two vrams not reported/picked")
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
    for f in fails:
        print(f"PRIORART SELFTEST FAIL {f}")
    if fails:
        return 1
    print("PRIORART SELFTEST OK 9 cases (git grep rc 1 on no INCLUDE_ASM: main-c, ovl-c, merged-c, rename-c)")
    return 0


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    g = ap.add_mutually_exclusive_group(required=True)
    g.add_argument("--build", action="store_true")
    g.add_argument("--check", action="store_true")
    g.add_argument("--count", action="store_true")
    g.add_argument("--self-test", action="store_true")
    a = ap.parse_args()
    if a.self_test:
        return self_test()
    if a.count:
        rows = [ln.split("\t") for ln in OUT.read_text().splitlines() if ln and not ln.startswith("#")]
        print(count(rows))
        return 0
    text, rows, *_ = build()
    if a.build:
        OUT.write_text(text)
        print(f"PRIORART: {len(rows)} rows -> {OUT.relative_to(ROOT)}")
        return 0
    ok = OUT.exists() and OUT.read_text() == text
    print(f"PRIORART CHECK {'OK' if ok else 'STALE'} {len(rows)} rows")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
