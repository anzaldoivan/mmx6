#!/usr/bin/env python3
"""propsince.py -- incremental propagate keys: the registry keys whose inputs changed since the last green full run.

  propsince.py record        (container) after a green `th-propagate-full`: build/us/propagate/green.json = per registry
                             key (PROPAGATE_KEYS_CMD's set: family rows excluded) its inputs, each file with its sha1:
                             the shared paths of its registry rows; the units (build/us/corpus/functions.jsonl `tu`) of its
                             members (class members of build/us/census/classes.jsonl + registry member pvs) and each unit's
                             include closure (layout.includers, plus the headers each closure file includes: quoted
                             from its own dir then include/, <...> from include/); the shared bodies' closure; the sha1
                             of its registry rows; the sha1 of its units' lines in config/us/carve.<prog>.txt. Also every
                             ALL-trigger file with its sha1.
  propsince.py record --shard k --of n   (container, tools-health-shard k>=1 on green; stdin: the shard's keys)
                             build/us/propagate/shards/<k>.json = {n, fingerprint (sha1 of record()), keys}; when markers
                             1..n share n and fingerprint and their keys cover the current keys -> green.json. Last
                             `PROPSINCE SHARD k of n keys K fingerprint F; markers m of n cover c of C keys [-> green]`.
  propsince.py record --assemble --except KEY [--except KEY ...]   (container, 3.4 T6) green.json = record() + {excluded:
                             the KEYs} when the markers with record()'s fingerprint share n and number n, and cover every
                             current key but the KEYs; rc 1 when a KEY is no current key or a marker covers it, or another
                             key is uncovered. Last `PROPSINCE ASSEMBLE markers m of n cover c of C keys; excluded e ->
                             <path>` or `PROPSINCE assemble refused: <why>`.
  propsince.py record --keys-from FILE --since-log LOG   (container, after `th-propagate-since KEYS=...`, 3.3b T32)
                             build/us/propagate/green.keys.json = record()'s per-key records of exactly FILE's keys
                             (whitespace-separated), their files' and every ALL-trigger file's sha1s, the triggers. rc 1
                             unless LOG's last `PROPAGATE DRY-RUN GROUPED <k> of <K> keys; drift 0` has k = K = the key
                             count and the per-key `PROPAGATE DRY-RUN <key> gated` lines above it name exactly the keys.
                             Last `PROPSINCE RECORD KEYS <k> files <f> -> <path>` or `PROPSINCE record refused: <why>`.
  propsince.py stamp --merge-keys [--stamp PATH]   (host, 3.3b T32) merges green.keys.json (read as stamp reads
                             green) into the stamp (default since.stamp): its key records and files' sha1s, the
                             unsynced files to dropped, {commit HEAD, keys} appended to `merged`. rc 1 (stamp unchanged)
                             when the stamp's commit is not an ancestor of HEAD, the trigger set or a trigger sha1
                             differs from the stamp's, a merged file's sha1 differs from its HEAD blob, or a file whose
                             stamp sha1 the merge changes is an input of a key outside the set. Last `PROPSINCE MERGE
                             <commit12> keys <k> files <f> merges <m> -> <path>` or `PROPSINCE merge refused: <why>`.
  propsince.py stamp         (host) binds green.json (read from /work: `mx.sh run cat`, MX6_VOLUME) to HEAD: rc 1
                             unless every recorded tracked file's sha1 equals its HEAD blob content (`git cat-file
                             --batch`); recorded files git does not sync (ignored: generated in the container) are
                             listed as dropped and never compared. Writes build/us/propagate/since.stamp = {commit,
                             dropped, green, excluded}. Last `PROPSINCE STAMP <commit12> files <f> keys <k> dropped <d>`.
  propsince.py stamp --except KEY [--except KEY ...]   (host, 3.4 T6) as stamp, for a green.json assembled with exactly
                             these KEYs excluded (stamp, either form, refuses when green.json's excluded set differs);
                             the stamp's `excluded` = the KEYs: select lists them until a merge-keys covers them.
  propsince.py select        (host) stdout: the changed keys, one per line, or `ALL`. ALL when there is no stamp, an
                             ALL-trigger file changed, was added or removed (derive_triggers: Makefile, mk/*, the
                             Dockerfile, propagate.py's import + tools/mmx6 script-literal closure, config/ files named
                             in it or Makefile/mk/sdk.mk; never the registry, carve.<prog>.txt, TRIGGER_NOT; 3.1 T23),
                             or the keys would pass 100 KB (one
                             argv element is capped at 128 KB, MAX_ARG_STRLEN). Else the keys with any input changed
                             (file content, row or carve sha1) plus the current keys absent from the stamp or in its
                             `excluded` (3.4 T6). stderr
                             `PROPSINCE <k> of <K> keys since <commit12>; <n> inputs changed` (ALL: `PROPSINCE ALL of
                             <K> keys since <commit12>; <reason>`; a changed-trigger reason names every changed
                             trigger, each marked: `trigger changed tool:<path> config:config/<file> ...`, T31).
  propsince.py select --ast-triggers   as select, but a changed .py trigger is cleared when the ast.dump of its text
                             equals that of its blob at the stamp's commit, that blob's sha1 is the stamp's, and the
                             stamp's commit is an ancestor of HEAD (comment/blank-line edits; 3.3b T32). The trigger
                             set is still derived from raw text: a path added in a comment is still ALL.
  propsince.py triggers    (read-only, 3.4 T21) stdout: derive_triggers() of the tree at the cwd, one path per line,
                             sorted.
  propsince.py --self-test  fixture tree + stamp under .run/<phase>/propsince-selftest/ (deleted at end, pass or fail; <phase> as layout.RUN): no stamp ->
                             ALL; a changed member unit -> its key only; Makefile -> ALL; an imported module or a
                             named config file -> ALL; an unreferenced tools/mmx6/new.py, methods-arm.tsv or
                             debt-baseline.txt, public-paths.txt alone -> no keys; a stamp recording public-paths.txt -> no
                             keys; the real tree's triggers hold propagate.py, bank.py, carve.py, Makefile, lack
                             TRIGGER_NOT; docs only -> no keys; a
                             header in one unit's closure -> that key; registry row / carve line -> that key; a key
                             absent from the stamp -> selected; with git: stamp refused on a HEAD mismatch (read-only);
                             the fixture as a git repo: --ast-triggers clears a comment edit only, record --keys-from
                             and merge-keys accept one case and refuse each reason (T32); --assemble/stamp --except
                             accept one case and refuse each reason, select lists an excluded key until merged (3.4 T6).
                             Ends `PROPSINCE CONTROL OK` (rc 0).
Firewall G12: paths and sha1s of our own files only.
"""
import ast
import hashlib
import json
import os
import re
import shutil
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import layout  # noqa: E402
import propagate  # noqa: E402
from paths import BUILD, CONFIG_V  # noqa: E402  (the version axis, 3.3 T37)

GREEN = f"{BUILD}/propagate/green.json"
STAMP = f"{BUILD}/propagate/since.stamp"
GREEN_KEYS = f"{BUILD}/propagate/green.keys.json"  # record --keys-from (3.3b T32)
SINCE_RE = re.compile(r"^PROPAGATE DRY-RUN GROUPED (\d+) of (\d+) keys; drift (\d+)$", re.M)  # propagate.grouped_summary
KEYLINE_RE = re.compile(r"^PROPAGATE DRY-RUN (\S+) gated \d+ of \d+ members$", re.M)  # propagate.key_verdict
SELFTEST = os.path.join(layout._phase_run(), "propsince-selftest")  # .run/<phase>/, else .run/
SHARDS = f"{BUILD}/propagate/shards"
# ALL-trigger set, derived (3.1 T23; was TRIGGER_DIRS mk/ tools/mmx6/ tools/docker/ config/): Makefile, mk/*, the
# Dockerfile, propagate.py's local import + tools/mmx6/<x>.(py|sh) literal closure, the config/ files named in it or in
# Makefile/mk/sdk.mk (literal; %s * {..} $(..) parts glob). Registry and carve.<prog>.txt are keyed inputs.
TRIGGER_FIXED = ("Makefile", "tools/docker/Dockerfile")
TRIGGER_ROOT = "tools/mmx6/propagate.py"
TRIGGER_TEXTS = ("Makefile", "mk/sdk.mk")  # scanned for tools/mmx6 and config/ literals too
TRIGGER_EXTRA = ()  # files a propagate run opens that the derivation misses (audit-hook check, 3.1 T23.c1)
# Named by a closure module's other CLI only, never opened by a propagate run (audit hook, 3.1 T23.c1; R159):
# cards.py --arm (imported by gate.py), psxd_floor.py debt (propagate uses its marker counts), psxd_floor.py's public
# projection (PUBLIC_PATHS, 3.3 T40), tools/mmx6/badges.py (only the Makefile `badges:` target names it; no
# propagate run opens it or its pyc, only the worker-tree copy: audit hook, 3.5b T12.c1),
# tools/mmx6/ghidra/roundtrip.sh (only the Makefile `ghidra-roundtrip` target names it; no propagate run opens or
# runs it, only the worker-tree copy: audit hook, 3.6 T3.c2). Dropped on both sides: derived now and a stamp's
# recorded triggers/files.
TRIGGER_NOT = ("config/methods-arm.tsv", "config/debt-baseline.txt", "config/public-paths.txt",
               "tools/mmx6/badges.py", "tools/mmx6/ghidra/roundtrip.sh")
IMPORT_RE = re.compile(r"^\s*(?:from\s+([\w.]+)\s+import\b|import\s+([\w., ]+?)\s*(?:#|$))", re.M)
SCRIPT_RE = re.compile(r"tools/mmx6/[\w/]+\.(?:py|sh)\b")
CONFIG_RE = re.compile(r"config/(?:[\w.\-%*/]|\$\([^)\s]*\)|\{[^}\s]*\}|\$[*@<])+")
CARVE_RE = re.compile(r"^config/(?:[^/]+/)?carve\.[^/]+\.txt$")
# A CONFIG_V spelling (config/<VERSION>/, 3.3 T37.c3) read as the literal it stands for: $(CONFIG_V), {CONFIG_V},
# CONFIG_V + "/x", CONFIG_V / "x", CONFIG_V, "x".
CONFIG_V_RE = re.compile(r"\$\(CONFIG_V\)|\{CONFIG_V\}|\bCONFIG_V\s*(?:\+\s*[\"']|(/|,)\s*[\"'])")
HDR_RE = re.compile(r'^\s*#\s*include\s*([<"])([^">]+)[">]')
MAX_KEY_BYTES = 100000  # selected keys' bytes above which select prints ALL (argv element cap 128 KB)


def sha1_file(path):
    try:
        with open(path, "rb") as f:
            return hashlib.sha1(f.read()).hexdigest()
    except OSError:
        return None


def sha1_text(s):
    return hashlib.sha1(s.encode()).hexdigest()


def read_text(root, rel):
    try:
        with open(os.path.join(root, rel), errors="replace") as f:
            return f.read()
    except OSError:
        return ""


def walk_files(root, d):
    out = []
    for dp, dns, fns in os.walk(os.path.join(root, d)):
        dns[:] = sorted(x for x in dns if x != "__pycache__")
        out += [os.path.relpath(os.path.join(dp, fn), root).replace(os.sep, "/")
                for fn in fns if not fn.endswith(".pyc")]
    return sorted(out)


def config_pattern(lit):
    """regex of one config/ literal: %s, %d, *, {..}, $(..), $* parts match [^/]*; a trailing `/` is the whole dir."""
    lit = lit.rstrip(".-")
    if lit in ("config/", CONFIG_V + "/") or not lit.startswith("config/"):
        return None
    parts = re.split(r"(\$\([^)]*\)|\{[^}]*\}|\$[*@<]|%[sd]?|\*)", lit)
    rx = "".join("[^/]*" if i % 2 else re.escape(p) for i, p in enumerate(parts))
    return re.compile(rx + (".*" if lit.endswith("/") else "") + "$")


def module_file(root, name):
    """tools/mmx6/<name>.py, else tools/<name>.py (propagate adds tools/ for psxd_floor), else None."""
    for d in ("tools/mmx6/", "tools/"):
        rel = d + name.replace(".", "/") + ".py"
        if os.path.isfile(os.path.join(root, rel)):
            return rel
    return None


def derive_triggers(root="."):
    """The ALL-trigger paths of the tree at root (see TRIGGER_FIXED above), sorted."""
    closure, todo, texts = set(), [TRIGGER_ROOT], {r: read_text(root, r) for r in TRIGGER_TEXTS}
    for t in texts.values():
        todo += SCRIPT_RE.findall(t)
    while todo:
        r = todo.pop()
        if r in closure or not os.path.isfile(os.path.join(root, r)):
            continue
        closure.add(r)
        t = texts[r] = read_text(root, r)
        todo += SCRIPT_RE.findall(t)
        if r.endswith(".py"):
            for frm, imp in IMPORT_RE.findall(t):
                for name in ([frm] if frm else [x.split()[0] for x in imp.split(",") if x.strip()]):
                    m = module_file(root, name)
                    if m:
                        todo.append(m)
    texts = {r: CONFIG_V_RE.sub(lambda m: CONFIG_V + ("/" if m.group(1) else ""), t) for r, t in texts.items()}
    pats = {p for t in texts.values() for p in map(config_pattern, CONFIG_RE.findall(t)) if p}
    conf = [p for p in walk_files(root, "config") if any(x.match(p) for x in pats)]
    out = set(closure) | set(conf) | set(walk_files(root, "mk")) | set(TRIGGER_EXTRA)
    out |= {p for p in TRIGGER_FIXED if os.path.isfile(os.path.join(root, p))}
    return sorted(p for p in out if p != propagate.bank.REGISTRY and not CARVE_RE.match(p) and p not in TRIGGER_NOT
                  and os.path.isfile(os.path.join(root, p)))


def git_lines(*args, cwd=None):
    """git output split on NUL, or None without git / outside a work tree."""
    if not shutil.which("git"):
        return None
    r = subprocess.run(["git", *args], capture_output=True, cwd=cwd)
    if r.returncode:
        return None
    return [x for x in r.stdout.decode().split("\0") if x]


def keys_now(reg):
    """PROPAGATE_KEYS_CMD's set: registry keys of rows whose reason's first word is not `family`."""
    return sorted({t[0] for _, t in reg if (t[5].split() or [""])[0] != "family"})


def rows_sha(reg, key):
    return sha1_text("\n".join(" ".join(t) for _, t in reg if t[0] == key))


def carve_lines(prog, root="."):
    p = os.path.join(root, CONFIG_V, f"carve.{prog}.txt")
    if not os.path.isfile(p):
        return []
    with open(p) as f:
        return [l.rstrip("\n") for l in f if l.strip() and not l.startswith("#")]


def carve_sha(units, root=".", cache=None):
    """sha1 of the carve lines naming one of units (jtbl: col 3; rodata/data: col 4; opt: col 2 or 4)."""
    cache = {} if cache is None else cache
    out = []
    for prog, tu in sorted(units):
        if prog not in cache:
            cache[prog] = carve_lines(prog, root)
        for l in cache[prog]:
            w = l.split()
            tus = {"jtbl": w[2:3], "rodata": w[3:4], "data": w[3:4], "opt": w[1:2] + w[3:4]}.get(w[0], [])
            if tu in tus:
                out.append(f"{prog} {l}")
    return sha1_text("\n".join(out))


class Deps:
    """Per-file direct includes (the .c includes as layout.includers resolves them, plus headers)."""

    def __init__(self, root="."):
        self.root, self.memo = root, {}

    def exists(self, rel):
        return os.path.isfile(os.path.join(self.root, rel))

    def direct(self, rel):
        if rel not in self.memo:
            out = []
            try:
                with open(os.path.join(self.root, rel), errors="replace") as f:
                    lines = f.read().split("\n")
            except OSError:
                lines = []
            for l in lines:
                m = HDR_RE.match(l)
                if not m:
                    continue
                q, t = m.groups()
                if t.endswith(".c"):
                    cands = [t if t.startswith("src/") else layout.norm(rel, t)]
                elif q == '"':
                    cands = [layout.norm(rel, t), "include/" + t]
                else:
                    cands = ["include/" + t]
                for c in cands:
                    if self.exists(c):
                        out.append(c)
                        break
            self.memo[rel] = out
        return self.memo[rel]

    def closure(self, starts):
        seen, todo = set(), list(starts)
        while todo:
            r = todo.pop()
            if r in seen or not self.exists(r):
                continue
            seen.add(r)
            todo.extend(self.direct(r))
        return seen


def record(root="."):
    """green.json's content for the tree at root (cwd-relative build/us/ inputs)."""
    reg = propagate.registry_rows(os.path.join(root, propagate.bank.REGISTRY))
    classes = propagate.load_classes(os.path.join(root, propagate.CLASSES))
    with open(os.path.join(root, propagate.FUNCS)) as f:
        rows = {(r["prog"], int(r["vram"], 16)): r for r in map(json.loads, f)}
    unit_files = {}
    for path, us in layout.includers(root).items():
        for u in us:
            unit_files.setdefault(tuple(u), set()).add(path)
    deps, files, keys, carves = Deps(root), {}, {}, {}
    unit_clos = {}
    for key in keys_now(reg):
        krows = [t for _, t in reg if t[0] == key]
        members = set(classes.get(key, [])) | {propagate.parse_pv(t[3]) for t in krows}
        units = sorted({(m[0], rows[m]["tu"]) for m in members if m in rows})
        kf = deps.closure({t[2] for t in krows})
        for u in units:
            if u not in unit_clos:
                unit_clos[u] = deps.closure(unit_files.get(u, ()))
            kf |= unit_clos[u]
        keys[key] = {"files": sorted(kf), "rows": rows_sha(reg, key), "carve": carve_sha(units, root, carves),
                     "units": [list(u) for u in units]}
        for p in kf:
            files.setdefault(p, None)
    triggers = derive_triggers(root)
    for p in list(files) + triggers:
        files[p] = sha1_file(os.path.join(root, p))
    return {"version": 1, "files": dict(sorted(files.items())), "triggers": triggers, "keys": keys}


def head_mismatch(files, tracked, cwd=None):
    """[path] of recorded tracked files whose sha1 differs from the HEAD blob (one `git cat-file --batch`)."""
    paths = sorted(p for p in files if p in tracked)
    if not paths:
        return []
    r = subprocess.run(["git", "cat-file", "--batch"], input="".join(f"HEAD:{p}\n" for p in paths).encode(),
                       capture_output=True, check=True, cwd=cwd)
    out, buf, i = [], r.stdout, 0
    for p in paths:
        j = buf.index(b"\n", i)
        hdr = buf[i:j].split()
        if hdr[-1] == b"missing":
            out.append(p)
            i = j + 1
            continue
        n = int(hdr[2])
        if hashlib.sha1(buf[j + 1:j + 1 + n]).hexdigest() != files[p]:
            out.append(p)
        i = j + 1 + n + 1
    return out


def make_stamp(green, excluded=(), root="."):
    """(stamp dict | None, why): green bound to HEAD at root; None when green's `excluded` set differs from excluded
    (stamp --except, 3.4 T6) or a recorded tracked file differs from its HEAD blob (the first 10 printed)."""
    excl, gex = sorted(set(excluded)), sorted(set(green.get("excluded", [])))
    if excl != gex:
        return None, f"green.json excludes [{' '.join(gex)}], --except names [{' '.join(excl)}]"
    synced = git_lines("ls-files", "-co", "--exclude-standard", "-z", cwd=root)
    tracked = git_lines("ls-files", "-z", cwd=root)
    head = git_lines("rev-parse", "HEAD", cwd=root)
    if synced is None or tracked is None or not head:
        return None, "needs git (host)"
    synced, tracked, commit = set(synced), set(tracked), head[0].strip()
    dropped = sorted(p for p in green["files"] if p not in synced)
    bad = head_mismatch(green["files"], tracked, cwd=root)
    for p in bad[:10]:
        print(f"PROPSINCE stamp refused {p}: recorded sha1 != HEAD")
    if bad:
        return None, f"{len(bad)} recorded files differ from HEAD {commit[:12]}"
    return {"commit": commit, "dropped": dropped, "green": green, "excluded": excl}, ""


def stamp(excluded=()):
    r = subprocess.run(["bash", "tools/docker/mx.sh", "run", "cat", GREEN], capture_output=True)
    if r.returncode != 0:
        print(f"PROPSINCE stamp refused: no {GREEN} in /work (mx.sh run cat rc {r.returncode})")
        return 1
    green = json.loads(r.stdout)
    st, why = make_stamp(green, excluded)
    if st is None:
        print(f"PROPSINCE stamp refused: {why}")
        return 1
    os.makedirs(os.path.dirname(STAMP), exist_ok=True)
    with open(STAMP, "w") as f:
        json.dump(st, f)
    commit, dropped = st["commit"], st["dropped"]
    print(f"PROPSINCE STAMP {commit[:12]} files {len(green['files'])} keys {len(green['keys'])} dropped {len(dropped)}"
          + (f" excluded {len(st['excluded'])}" if st["excluded"] else ""))
    return 0


def record_keys(keys, log, root="."):
    """(green.keys.json dict | None, why): record()'s per-key records of exactly keys, the sha1s of their files and of
    every ALL-trigger file, the triggers; None unless log's last GROUPED line is `<n> of <n> keys; drift 0` (n = the key
    count) and the per-key lines between it and the GROUPED line before it name exactly keys (3.3b T32)."""
    keys = sorted(set(keys))
    ms = list(SINCE_RE.finditer(log))
    if not keys:
        return None, "no keys in the keys file"
    if not ms:
        return None, "no `PROPAGATE DRY-RUN GROUPED` line in the since log"
    m = ms[-1]
    if tuple(map(int, m.groups())) != (len(keys), len(keys), 0):
        return None, f"since step `{m.group(0)}`, want {len(keys)} of {len(keys)} keys; drift 0"
    named = set(KEYLINE_RE.findall(log, ms[-2].end() if len(ms) > 1 else 0, m.start()))
    if named != set(keys):
        return None, (f"the since step's per-key lines name {len(named)} keys, the keys file {len(keys)}; "
                      f"{len(set(keys) - named)} not re-gated, {len(named - set(keys))} not listed")
    green = record(root)
    miss = [k for k in keys if k not in green["keys"]]
    if miss:
        return None, f"{len(miss)} keys are no current registry key (first {miss[0]})"
    kr = {k: green["keys"][k] for k in keys}
    fs = sorted({p for v in kr.values() for p in v["files"]} | set(green["triggers"]))
    return {"version": 1, "files": {p: green["files"][p] for p in fs}, "triggers": green["triggers"], "keys": kr}, ""


def is_ancestor(commit, root="."):
    """commit is an ancestor of (or is) HEAD in the repository at root; False for an unknown commit (T27 F10c)."""
    r = subprocess.run(["git", "merge-base", "--is-ancestor", commit, "HEAD"], cwd=root, capture_output=True)
    return r.returncode == 0


def merge_keys(st, kg, root="."):
    """(new stamp | None, why): kg's key records and files' sha1s merged into stamp st, {commit HEAD, keys} appended
    to st['merged']; None on the first refusal (see the module doc, stamp --merge-keys; 3.3b T32)."""
    tracked = git_lines("ls-files", "-z", cwd=root)
    synced = git_lines("ls-files", "-co", "--exclude-standard", "-z", cwd=root)
    head = git_lines("rev-parse", "HEAD", cwd=root)
    if tracked is None or synced is None or not head:
        return None, "needs git (host)"
    head, green, dropped = head[0].strip(), st["green"], set(st["dropped"])
    if not is_ancestor(st["commit"], root):
        return None, f"stamp commit {st['commit'][:12]} is not an ancestor of HEAD {head[:12]}"
    skip = dropped | set(TRIGGER_NOT)
    t_st = {p for p in green["triggers"] if p not in skip}
    t_kg = {p for p in kg["triggers"] if p not in skip}
    if t_st != t_kg:
        d = sorted(t_st ^ t_kg)
        return None, f"trigger set differs from the stamp's: {'added' if d[0] in t_kg else 'removed'} {d[0]} ({len(d)} paths)"
    moved = [p for p in sorted(t_st) if kg["files"].get(p) != green["files"].get(p)]
    if moved:
        return None, f"trigger sha1 differs from the stamp's: {' '.join(moved[:5])} ({len(moved)} triggers)"
    bad = head_mismatch(kg["files"], set(tracked), cwd=root)
    if bad:
        return None, f"{len(bad)} merged files differ from HEAD {head[:12]}: {' '.join(bad[:5])}"
    keys = set(kg["keys"])
    changed = {p for p, s in kg["files"].items() if green["files"].get(p) != s}
    out = sorted((p, k) for k, v in green["keys"].items() if k not in keys for p in v["files"] if p in changed)
    if out:
        return None, (f"{out[0][0]} (sha1 changed by the merge) is an input of key {out[0][1][:12]} outside the set "
                      f"({len(out)} file-key pairs)")
    new = dict(st, dropped=sorted(dropped | {p for p in kg["files"] if p not in set(synced)}),
               green=dict(green, files=dict(sorted({**green["files"], **kg["files"]}.items())),
                          keys={**green["keys"], **kg["keys"]}),
               merged=st.get("merged", []) + [{"commit": head, "keys": sorted(keys)}],
               excluded=sorted(set(st.get("excluded", [])) - keys))  # a merged key is covered again (3.4 T6)
    return new, ""


def stamp_merge(path=STAMP):
    """stamp --merge-keys: merge_keys of green.keys.json (from /work, as stamp reads green) into the stamp at path."""
    r = subprocess.run(["bash", "tools/docker/mx.sh", "run", "cat", GREEN_KEYS], capture_output=True)
    if r.returncode != 0:
        print(f"PROPSINCE merge refused: no {GREEN_KEYS} in /work (mx.sh run cat rc {r.returncode})")
        return 1
    if not os.path.isfile(path):
        print(f"PROPSINCE merge refused: no stamp {path}")
        return 1
    with open(path) as f:
        st = json.load(f)
    new, why = merge_keys(st, json.loads(r.stdout), ".")
    if new is None:
        print(f"PROPSINCE merge refused: {why}")
        return 1
    with open(path, "w") as f:
        json.dump(new, f)
    print(f"PROPSINCE MERGE {new['merged'][-1]['commit'][:12]} keys {len(new['merged'][-1]['keys'])} files "
          f"{len(new['green']['files'])} merges {len(new['merged'])} -> {path}")
    return 0


def ast_same(root, p, commit, sha):
    """a .py file at root whose text parses to the ast.dump of its blob at commit, that blob's sha1 being sha."""
    r = subprocess.run(["git", "cat-file", "blob", f"{commit}:{p}"], cwd=root, capture_output=True)
    if r.returncode or hashlib.sha1(r.stdout).hexdigest() != sha:
        return False
    try:
        with open(os.path.join(root, p), "rb") as f:
            cur = f.read()
        # a shebang is a comment to ast but picks the interpreter when the file runs: it must be byte-equal
        if (cur.startswith(b"#!") or r.stdout.startswith(b"#!")) and \
                cur.split(b"\n", 1)[0] != r.stdout.split(b"\n", 1)[0]:
            return False
        return ast.dump(ast.parse(cur)) == ast.dump(ast.parse(r.stdout))
    except (OSError, SyntaxError, ValueError):
        return False


def select(st, root=".", triggers_now=None, ast_triggers=False):
    """(['ALL'] | [keys], stderr line). st: the stamp dict or None; triggers_now: the current ALL-trigger paths;
    ast_triggers: clear a changed .py trigger that ast_same holds at the stamp's commit, an ancestor of HEAD (T32)."""
    reg = propagate.registry_rows(os.path.join(root, propagate.bank.REGISTRY))
    now = keys_now(reg)
    if st is None:
        return ["ALL"], f"PROPSINCE ALL of {len(now)} keys since no stamp; no stamp"
    green, dropped, since = st["green"], set(st["dropped"]), st["commit"][:12]
    files = {p: s for p, s in green["files"].items() if p not in dropped and p not in TRIGGER_NOT}
    trig_then = {p for p in green["triggers"] if p not in dropped and p not in TRIGGER_NOT}  # older stamps (T40)
    trig_now = set(derive_triggers(root) if triggers_now is None else triggers_now)
    excl = set(st.get("excluded", []))  # stamp --except: listed until a later green stamp covers them (3.4 T6)

    def all_(why):
        return ["ALL"], f"PROPSINCE ALL of {len(now)} keys since {since}; {why}"

    if trig_then != trig_now:
        d = sorted(trig_then ^ trig_now)
        return all_(f"trigger {'added' if d[0] in trig_now else 'removed'} {d[0]}")
    moved = [p for p in sorted(trig_then) if sha1_file(os.path.join(root, p)) != files[p]]
    if ast_triggers and moved and is_ancestor(st["commit"], root):
        moved = [p for p in moved if not (p.endswith(".py") and ast_same(root, p, st["commit"], files[p]))]
    if moved:  # every changed trigger, marked config: (config/) or tool: (the rest) (T31)
        return all_("trigger changed " + " ".join(f"{'config' if p.startswith('config/') else 'tool'}:{p}"
                                                  for p in moved))
    changed = {p for p, s in files.items() if p not in trig_then and sha1_file(os.path.join(root, p)) != s}
    sel, carves, nrow = [], {}, 0
    for key in now:
        k = green["keys"].get(key)
        if k is None or key in excl:
            sel.append(key)
            continue
        hit = any(p in changed for p in k["files"])
        if rows_sha(reg, key) != k["rows"] or carve_sha([tuple(u) for u in k["units"]], root, carves) != k["carve"]:
            hit, nrow = True, nrow + 1
        if hit:
            sel.append(key)
    if sum(len(k) + 1 for k in sel) > MAX_KEY_BYTES:
        return all_(f"{len(sel)} keys pass {MAX_KEY_BYTES} bytes")
    return sel, f"PROPSINCE {len(sel)} of {len(now)} keys since {since}; {len(changed) + nrow} inputs changed"


def cmd_select(ast_triggers=False):
    st = None
    if os.path.isfile(STAMP):
        with open(STAMP) as f:
            st = json.load(f)
    synced = git_lines("ls-files", "-co", "--exclude-standard", "-z")
    trig = [p for p in derive_triggers(".") if p in set(synced)] if synced is not None else None
    out, line = select(st, ".", trig, ast_triggers)
    print("\n".join(out))
    print(line, file=sys.stderr)
    return 0


# ---- self-test ------------------------------------------------------------------------------------------------------

FIX = {
    "Makefile": "all:\n",
    "mk/a.mk": "# a\n",
    "tools/mmx6/t.py": "# t\n",
    "tools/mmx6/propagate.py": ("import os\nimport t  # noqa\nUNITS = 'config/c_units.txt'\n"
                                "ARM = 'config/methods-arm.tsv'\nPUB = 'config/public-paths.txt'\n"),
    "config/c_units.txt": "# units\nP A\nP B\nP C\n",
    "config/methods-arm.tsv": "# arm\n",
    "config/debt-baseline.txt": "# debt\n",
    "config/public-paths.txt": "README.md\n",
    CONFIG_V + "/carve.P.txt": "# carves\nrodata 0x80001000 0x80001010 A\nrodata 0x80002000 0x80002010 B\n",
    CONFIG_V + "/dedup_registry.txt": ("# registry\n"
                                  "ka P:0x80000100 src/shared/s.c P:0x80000100 gated exemplar\n"
                                  "ka P:0x80000100 src/shared/s.c P:0x80000200 gated define\n"
                                  "kb P:0x80000300 src/shared/t.c P:0x80000300 gated exemplar\n"
                                  "kf P:0x80000100 src/shared/s.c P:0x80000400 gated family remap\n"),
    "src/P/A.c": '#include "common.h"\n#include "../shared/s.c"\nvoid a(void) {}\n',
    "src/P/B.c": '#include "common.h"\n#include "h.h"\n#include "../shared/t.c"\n',
    "src/P/C.c": '#include "common.h"\nvoid c(void) {}\n',
    "src/shared/s.c": "void s(void) {}\n",
    "src/shared/t.c": "void t(void) {}\n",
    "include/common.h": "/* common */\n",
    "src/P/h.h": "/* h */\n",
    "docs/d.md": "doc\n",
}
FIX_FUNCS = [("0x80000100", "A"), ("0x80000200", "A"), ("0x80000300", "B"), ("0x80000400", "C"), ("0x80000500", "C")]


def self_test():
    base = os.path.abspath(SELFTEST)
    shutil.rmtree(base, ignore_errors=True)
    fails = []

    def put(rel, text):
        p = os.path.join(base, rel)
        os.makedirs(os.path.dirname(p), exist_ok=True)
        with open(p, "w") as f:
            f.write(text)

    now = dict(FIX)  # what check restores an edited file to (the T32 git section commits other texts)

    def check(name, st, want, edits=(), line_has=None, ast_triggers=False):
        for rel, text in edits:
            put(rel, text)
        got, line = select(st, base, None, ast_triggers)
        if line_has is not None and line_has not in line:  # the stderr line's wording (T31)
            got = got + [f"line `{line}`"]
        for rel, _ in edits:
            if rel in now:
                put(rel, now[rel])
            else:
                os.remove(os.path.join(base, rel))
        ok = got == want
        print(f"PROPSINCE control {name}: {' '.join(got) or '(none)'} {'ok' if ok else 'FAIL want ' + ' '.join(want)}")
        if not ok:
            fails.append(name)

    try:
        for rel, text in FIX.items():
            put(rel, text)
        put(propagate.FUNCS, "".join(json.dumps({"prog": "P", "vram": v, "name": "f" + v, "tu": tu}) + "\n"
                                     for v, tu in FIX_FUNCS))
        put(propagate.CLASSES, json.dumps({"kind": "dup", "key": "ka", "members": [["P", "0x80000100"],
                                                                                 ["P", "0x80000200"]]}) + "\n")
        green = record(base)
        st = {"commit": "f" * 40, "dropped": [], "green": green}
        check("no stamp", None, ["ALL"])
        check("unchanged", st, [])
        check("member unit A", st, ["ka"], [("src/P/A.c", FIX["src/P/A.c"] + "/* c */\n")])
        check("Makefile", st, ["ALL"], [("Makefile", "all:\n\t@true\n")])
        check("unreferenced tools/mmx6/new.py", st, [], [("tools/mmx6/new.py", "# n\n")])
        check("imported module t", st, ["ALL"], [("tools/mmx6/t.py", "# t2\n")])
        check("named config c_units", st, ["ALL"], [("config/c_units.txt", FIX["config/c_units.txt"] + "# x\n")])
        check("tool + config marked", st, ["ALL"], [("tools/mmx6/t.py", "# t2\n"),
                                                    ("config/c_units.txt", FIX["config/c_units.txt"] + "# x\n")],
              "trigger changed config:config/c_units.txt tool:tools/mmx6/t.py")
        check("methods-arm only", st, [], [("config/methods-arm.tsv", "# arm 2\n")])
        check("debt-baseline only", st, [], [("config/debt-baseline.txt", "# debt 2\n")])
        check("public-paths only", st, [], [("config/public-paths.txt", "README.md\ncookbook/\n")])
        old = dict(green, triggers=sorted(green["triggers"] + ["config/public-paths.txt"]),
                   files=dict(green["files"], **{"config/public-paths.txt": "0" * 40}))
        check("stamp recording public-paths", {**st, "green": old}, [])
        check("docs only", st, [], [("docs/d.md", "doc 2\n")])
        check("header in B closure", st, ["kb"], [("src/P/h.h", "/* h2 */\n")])
        check("shared body s", st, ["ka"], [("src/shared/s.c", "void s(void) { }\n")])
        check("carve line of A", st, ["ka"], [(CONFIG_V + "/carve.P.txt", FIX[CONFIG_V + "/carve.P.txt"].replace("1010", "1014"))])
        check("registry row kb", st, ["kb"], [(CONFIG_V + "/dedup_registry.txt",
                                                 FIX[CONFIG_V + "/dedup_registry.txt"].replace("exemplar\nkf", "x\nkf"))])
        check("key absent from stamp", st, ["kc"], [(CONFIG_V + "/dedup_registry.txt", FIX[CONFIG_V + "/dedup_registry.txt"]
                                                     + "kc P:0x80000500 src/shared/s.c P:0x80000500 gated exemplar\n")])
        if "kf" in green["keys"]:
            fails.append("family key recorded")
        real = set(derive_triggers(os.path.dirname(os.path.dirname(HERE))))
        need = {"tools/mmx6/propagate.py", "tools/mmx6/bank.py", "tools/mmx6/carve.py", "Makefile"}
        ok = need <= real and not real & set(TRIGGER_NOT)
        print(f"PROPSINCE control real-tree triggers {len(real)}: {'ok' if ok else 'FAIL'}")
        if not ok:
            fails.append("real-tree triggers")
        tracked = git_lines("ls-files", "-z")
        if tracked is not None and "Makefile" in tracked:
            bad = head_mismatch({"Makefile": "0" * 40}, set(tracked))
            r = subprocess.run(["git", "cat-file", "blob", "HEAD:Makefile"], capture_output=True, check=True)
            good = head_mismatch({"Makefile": hashlib.sha1(r.stdout).hexdigest()}, set(tracked))
            ok = bad == ["Makefile"] and good == []
            print(f"PROPSINCE control stamp HEAD mismatch: refused {bad} / clean {good} {'ok' if ok else 'FAIL'}")
            if not ok:
                fails.append("stamp")
        else:
            print("PROPSINCE control stamp HEAD mismatch: skipped (no git)")
        if shutil.which("git"):
            fails += self_test_git(base, put, now, check)
        else:
            print("PROPSINCE control T32 git fixture: skipped (no git)")
    finally:
        shutil.rmtree(base, ignore_errors=True)
    if fails:
        print(f"PROPSINCE CONTROL FAILED {', '.join(fails)}")
        return 1
    print("PROPSINCE CONTROL OK")
    return 0


def self_test_git(base, put, now, check):
    """T32: the fixture committed as its own git repo (cwd base): --ast-triggers, record --keys-from, merge-keys. Each
    accepted case would fail with its flag ignored; each refusal reason planted alone. [failed names]"""
    fails = []

    def ok_(name, ok, detail):
        print(f"PROPSINCE control {name}: {detail} {'ok' if ok else 'FAIL'}")
        if not ok:
            fails.append(name)

    def g(*a):
        return subprocess.run(["git", "-c", "user.name=propsince", "-c", "user.email=propsince@selftest", "-c",
                               "commit.gpgsign=false", "-c", "core.hooksPath=/dev/null", *a], cwd=base,
                              capture_output=True, check=True).stdout.decode().strip()

    t, a_c, h = "tools/mmx6/t.py", "src/P/A.c", "include/common.h"
    now[t], now["config/z.txt"] = '"""t: doc."""\nT = "a"\n', "# z\n"
    for rel in (t, "config/z.txt"):
        put(rel, now[rel])
    g("init", "-q")
    g("add", "-A")
    g("commit", "-q", "-m", "propsince self-test fixture")
    head = g("rev-parse", "HEAD")
    st = {"commit": head, "dropped": [], "green": record(base)}
    cmt = (t, now[t] + "\n# comment only\n")
    check("ast: comment edit without the flag", st, ["ALL"], [cmt], "tool:" + t)
    check("ast: comment edit cleared", st, [], [cmt], None, True)
    check("ast: code edit kept", st, ["ALL"], [(t, now[t] + "U = 1\n")], "tool:" + t, True)
    check("ast: string-literal edit kept", st, ["ALL"], [(t, now[t].replace('"a"', '"b"'))], "tool:" + t, True)
    check("ast: docstring edit kept", st, ["ALL"], [(t, now[t].replace("doc.", "doc 2."))], "tool:" + t, True)
    check("ast: path in a comment (set change)", st, ["ALL"], [(t, now[t] + "# config/z.txt\n")],
          "trigger added config/z.txt", True)
    check("ast: non-.py trigger comment kept", st, ["ALL"], [("Makefile", now["Makefile"] + "# c\n")],
          "tool:Makefile", True)
    check("ast: shebang edit kept", st, ["ALL"], [(t, "#!/usr/bin/env python2\n" + now[t])], "tool:" + t, True)
    check("ast: foreign stamp commit", {**st, "commit": "e" * 40}, ["ALL"], [cmt], "tool:" + t, True)
    wrong = dict(st, green=dict(st["green"], files=dict(st["green"]["files"], **{t: sha1_text(now[t] + "# x\n")})))
    check("ast: wrong-sha blob", wrong, ["ALL"], [cmt], "tool:" + t, True)

    def log(ks, k, n, d):
        return "".join(f"PROPAGATE DRY-RUN {x} gated 1 of 1 members\n" for x in ks) + \
            f"PROPAGATE DRY-RUN GROUPED {k} of {n} keys; drift {d}\n"

    kg, why = record_keys(["ka"], "noise\n" + log(["kb"], 1, 1, 0) + log(["ka"], 1, 1, 0), base)
    ok_("record --keys-from: exactly the listed key", kg is not None and sorted(kg["keys"]) == ["ka"]
        and kg["keys"]["ka"] == st["green"]["keys"]["ka"] and kg["triggers"] == st["green"]["triggers"],
        why or f"keys {sorted(kg['keys'])}")
    for name, ks, text in (("count", ["ka"], log(["ka", "kb"], 2, 2, 0)), ("drift", ["ka"], log(["ka"], 1, 1, 1)),
                           ("a key failed", ["ka", "kb"], log(["ka", "kb"], 1, 2, 0)),
                           ("no since line", ["ka"], "PROPAGATE DRY-RUN ka gated 1 of 1 members\n"),
                           ("other keys", ["ka"], log(["kb"], 1, 1, 0)),
                           ("no registry key", ["kz"], log(["kz"], 1, 1, 0))):
        kg2, why = record_keys(ks, text, base)
        ok_(f"record --keys-from refused ({name})", kg2 is None, why or "accepted")
    put(a_c, now[a_c] + "/* dirty */\n")
    dirty, _ = record_keys(["ka"], log(["ka"], 1, 1, 0), base)
    put(a_c, now[a_c])

    def aged(p):
        return dict(st, green=dict(st["green"], files=dict(st["green"]["files"], **{p: "0" * 40})))

    m, why = merge_keys(aged(a_c), kg, base)
    ok_("merge-keys accepted", m is not None and m["merged"] == [{"commit": head, "keys": ["ka"]}]
        and select(aged(a_c), base)[0] == ["ka"] and select(m, base)[0] == [],
        why or f"select before {select(aged(a_c), base)[0]} after {select(m, base)[0]}")
    for name, s, k in (("foreign stamp commit", {**st, "commit": "e" * 40}, kg),
                       ("trigger set", dict(st, green=dict(st["green"], triggers=[
                           p for p in st["green"]["triggers"] if p != "Makefile"])), kg),
                       ("trigger sha1", aged("Makefile"), kg), ("HEAD blob", st, dirty),
                       ("input of a key outside the set", aged(h), kg)):
        m, why = merge_keys(s, k, base)
        ok_(f"merge-keys refused ({name})", m is None, why or "accepted")
    self_test_except(base, st, record_keys(["kb"], log(["kb"], 1, 1, 0), base)[0], ok_)
    return fails


def self_test_except(base, st, kgb, ok_):
    """3.4 T6: record --assemble --except / stamp --except, one plant per guard (each red on the pre-T6 code):
    the excluded key in the stamp (1), select lists it until a merge covers it (2), assemble refuses a covered or
    unknown --except key and an uncovered key not named, stamp refuses an excluded set unlike green's (3). ok_
    records each result (self_test_git's)."""
    green = st["green"]
    fp = sha1_text(json.dumps(green, sort_keys=True))

    def mk(*cover):  # markers 1..len(cover) of one run on this tree
        return [{"n": len(cover), "fingerprint": fp, "keys": list(c)} for c in cover]

    out, why = assemble(green, mk(["ka"], []), ["kb"])
    ok_("except: assemble accepted", out is not None and out.get("excluded") == ["kb"]
        and {k: v for k, v in out.items() if k != "excluded"} == green, why or f"excluded {out.get('excluded')}")
    for name, ms, ex, want in (("covered key", mk(["ka"], ["kb"]), ["kb"], "is covered green"),
                               ("unknown key", mk(["ka"], ["kb"]), ["kz"], "is no current key"),
                               ("other key uncovered", mk([], []), ["kb"], "uncovered and not excluded (first ka)"),
                               ("foreign fingerprint", [dict(m, fingerprint="0" * 40) for m in mk(["ka"], [])],
                                ["kb"], "0 markers carry"),
                               ("no --except", mk(["ka"], []), [], "no --except key")):
        out, why = assemble(green, ms, ex)
        ok_(f"except: assemble refused ({name})", out is None and want in why, why or "accepted")
    gx = dict(green, excluded=["kb"])
    s1, why = make_stamp(gx, ["kb"], base)
    ok_("except: stamp writes excluded", s1 is not None and s1.get("excluded") == ["kb"],
        why or f"excluded {s1.get('excluded')}")
    for name, g_, ex in (("plain stamp of an excluded green", gx, []), ("--except unlike green's", gx, ["ka"]),
                         ("--except on a full green", green, ["kb"])):
        s2, why = make_stamp(g_, ex, base)
        ok_(f"except: stamp refused ({name})", s2 is None and "--except names" in why, why or "accepted")
    if s1 is not None:
        got = select(s1, base)[0]
        ok_("except: select lists the excluded key", got == ["kb"], " ".join(got) or "(none)")
        m, why = merge_keys(s1, kgb, base)
        got = select(m, base)[0] if m is not None else [why]
        ok_("except: merged key covered again", got == [] and m.get("excluded") == [], " ".join(got) or "(none)")


def record_shard(k, n, keys):
    """Marker SHARDS/<k>.json {n, fingerprint (sha1 of record()), keys: the shard's keys, stdin}; when markers 1..n
    share n and fingerprint and their keys cover keys_now, green.json = that record."""
    green = record(".")
    fp = sha1_text(json.dumps(green, sort_keys=True))
    os.makedirs(SHARDS, exist_ok=True)
    with open(os.path.join(SHARDS, f"{k}.json"), "w") as f:
        json.dump({"n": n, "fingerprint": fp, "keys": keys}, f)
    have, cover = 0, set()
    for i in range(1, n + 1):
        try:
            with open(os.path.join(SHARDS, f"{i}.json")) as f:
                m = json.load(f)
        except (OSError, ValueError):
            continue
        if m.get("n") == n and m.get("fingerprint") == fp:
            have, cover = have + 1, cover | set(m.get("keys", []))
    now = set(green["keys"])
    done = have == n and now <= cover
    if done:
        with open(GREEN, "w") as f:
            json.dump(green, f)
    print(f"PROPSINCE SHARD {k} of {n} keys {len(keys)} fingerprint {fp[:12]}; markers {have} of {n} cover "
          f"{len(now & cover)} of {len(now)} keys" + (f" -> {GREEN}" if done else ""))
    return 0


def assemble(green, markers, excluded):
    """(green.json dict | None, why): record --assemble --except (3.4 T6). markers: the shard marker dicts on disk;
    those with green's fingerprint must share n and number n; their keys must cover every current key but excluded;
    an excluded key must be current and covered by no such marker. green + {excluded} on success."""
    fp = sha1_text(json.dumps(green, sort_keys=True))
    ms = [m for m in markers if m.get("fingerprint") == fp]
    ns = sorted({m.get("n") for m in ms}, key=str)
    if len(ns) != 1 or len(ms) != ns[0]:
        return None, f"{len(ms)} markers carry fingerprint {fp[:12]}, n {' '.join(map(str, ns)) or '-'}"
    now, excl = set(green["keys"]), set(excluded)
    cover = set().union(*(m.get("keys", []) for m in ms))
    if not excl:
        return None, "no --except key"
    if excl - now:
        return None, f"--except {sorted(excl - now)[0]} is no current key ({len(excl - now)})"
    if excl & cover:
        return None, f"--except {sorted(excl & cover)[0]} is covered green by a marker ({len(excl & cover)})"
    miss = sorted(now - cover - excl)
    if miss:
        return None, f"{len(miss)} keys uncovered and not excluded (first {miss[0]})"
    return dict(green, excluded=sorted(excl)), f"markers {len(ms)} of {ns[0]} cover {len(now & cover)} of {len(now)} keys"


def excepts(a):
    """the KEYs of `--except KEY [--except KEY ...]`, or [] when a is not exactly that."""
    if not a or len(a) % 2 or any(a[i] != "--except" or not a[i + 1] or a[i + 1].startswith("-")
                                  for i in range(0, len(a), 2)):
        return []
    return a[1::2]


def main():
    a = sys.argv[1:]
    if a == ["--self-test"]:
        return self_test()
    if a == ["record"]:
        green = record(".")
        os.makedirs(os.path.dirname(GREEN), exist_ok=True)
        with open(GREEN, "w") as f:
            json.dump(green, f)
        print(f"PROPSINCE RECORD keys {len(green['keys'])} files {len(green['files'])} -> {GREEN}")
        return 0
    if len(a) == 5 and a[:2] == ["record", "--shard"] and a[3] == "--of" and a[2].isdigit() and a[4].isdigit():
        return record_shard(int(a[2]), int(a[4]), sorted({l.strip() for l in sys.stdin if l.strip()}))
    if len(a) == 5 and a[0] == "record" and a[1] == "--keys-from" and a[3] == "--since-log":
        with open(a[2]) as f:
            keys = f.read().split()
        with open(a[4], errors="replace") as f:
            kg, why = record_keys(keys, f.read())
        if kg is None:
            print(f"PROPSINCE record refused: {why}")
            return 1
        os.makedirs(os.path.dirname(GREEN_KEYS), exist_ok=True)
        with open(GREEN_KEYS, "w") as f:
            json.dump(kg, f)
        print(f"PROPSINCE RECORD KEYS {len(kg['keys'])} files {len(kg['files'])} -> {GREEN_KEYS}")
        return 0
    if a == ["stamp"]:
        return stamp()
    ex = excepts(a[2:] if a[:2] == ["record", "--assemble"] else a[1:] if a[:1] == ["stamp"] else [])
    if a[:2] == ["record", "--assemble"] and ex:
        green, ms = record("."), []
        for name in sorted(os.listdir(SHARDS)) if os.path.isdir(SHARDS) else []:
            if re.fullmatch(r"\d+\.json", name):
                try:
                    with open(os.path.join(SHARDS, name)) as f:
                        ms.append(json.load(f))
                except (OSError, ValueError):
                    continue
        out, why = assemble(green, ms, ex)
        if out is None:
            print(f"PROPSINCE assemble refused: {why}")
            return 1
        with open(GREEN, "w") as f:
            json.dump(out, f)
        print(f"PROPSINCE ASSEMBLE {why}; excluded {len(out['excluded'])} -> {GREEN}")
        return 0
    if a[:1] == ["stamp"] and ex:
        return stamp(ex)
    if a[:2] == ["stamp", "--merge-keys"] and (len(a) == 2 or (len(a) == 4 and a[2] == "--stamp")):
        return stamp_merge(a[3] if len(a) == 4 else STAMP)
    if a == ["triggers"]:
        print("\n".join(derive_triggers(".")))
        return 0
    if a == ["select"]:
        return cmd_select()
    if a == ["select", "--ast-triggers"]:
        return cmd_select(True)
    print("usage: propsince.py record [--shard k --of n | --assemble --except KEY...] | stamp [--except KEY...] | "
          "select | triggers | --self-test", file=sys.stderr)  # new flags: doc
    return 2


if __name__ == "__main__":
    sys.exit(main())
