#!/usr/bin/env python3
"""carve_selftest.py -- carve.py's self-test (moved out of carve.py, 3.4 T21; stdlib only).

    carve_selftest.py     planted refusals on a scratch copy under .run/carve-selftest/, last `CARVE CONTROL OK` (rc 0),
                          else `CARVE CONTROL FAILED` (rc 1)

Frozen inputs (tracked, our own config rows only, G12): tools/mmx6/fixtures/carve/boundaries.plants.txt (the planted
boundaries jtbl rows) and fixtures/carve/carve.rock_04.txt (rock_04's record before W322, pinned in the scratch, with
a scratch corpus whose rock_04 TUs cut by a live `opt` row the fixture lacks fold back to their parent). The
rest of the scratch is a copy of the live config/src carve inputs; the corpus and retail words are the live build's.
carve.py's module state (CORPUS, gate_build, gate_split) is patched through the module and restored.
"""
import json
import os
import re
import shutil
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import carve  # noqa: E402
import layout  # noqa: E402  (ASM_RE, asm_line: the INCLUDE_ASM regex and literal)
import probe  # noqa: E402  (sym_name, plant_lookup: the self-test's names looked up by vram)
import segment  # noqa: E402
from carve import (ASM, INC_RE, ROOT, Refuse, anchors, bridge, carve_data, carve_jtbl, carve_opt,  # noqa: E402
                   carve_opt_gated, carve_rodata, cfg, check, corpus, d_line, jtbl_carved, jtbl_rows, opt_paths,
                   placement_refusals, read_record, refuse, regenerate, retail_words, rodata_block, split_c,
                   table_owner, text_tus, uncarve_rodata, unit_align, use_root, write_record)
from paths import BUILD, ASM as ASM_REL  # noqa: E402

SCRATCH = os.path.join(ROOT, ".run", "carve-selftest")
FIXTURES = os.path.join(os.path.dirname(os.path.abspath(__file__)), "fixtures", "carve")
EXE = segment.EXE["name"]
OVL = ["rock_04", "rock_01"]  # rock_04: D_800E9860 rodata block [0x800E9860, 0x800E9B30); rock_01: c unit, scratch
# copy loses its D_801EA000 line, no block (was: first TU asm; a c unit since T40.13.1)


def fixture_rows(name):
    """[[kind, ...fields]] rows of fixtures/carve/<name>, `#` comments dropped (as carve.read_record)."""
    with open(os.path.join(FIXTURES, name)) as f:
        return [w for w in (l.split("#", 1)[0].split() for l in f) if w]


def fold_corpus(src, dst, prog, parent):
    """Copy corpus src to dst with prog's rows in a TU of parent (child TU -> parent TU, chained) moved to the parent;
    returns dst."""
    with open(src) as f, open(dst, "w") as g:
        for ln in f:
            r = json.loads(ln)
            if r["prog"] == prog and r["tu"] in parent:
                while r["tu"] in parent:
                    r["tu"] = parent[r["tu"]]
                ln = json.dumps(r) + "\n"
            g.write(ln)
    return dst


def plants():
    """[(prog, [boundaries row])] of fixtures/carve/boundaries.plants.txt, in file order."""
    out = []
    with open(os.path.join(FIXTURES, "boundaries.plants.txt")) as f:
        for l in f:
            l = l.rstrip("\n")
            if l.startswith("program "):
                out.append((l.split()[1], []))
            elif l and not l.startswith("#"):
                out[-1][1].append(l)
    return out


def scratch():
    """Fresh copy of the exe's carve inputs under .run/carve-selftest/ (never the real config/src)."""
    shutil.rmtree(SCRATCH, ignore_errors=True)
    os.makedirs(cfg(SCRATCH))
    for p in ["boundaries.txt", "c_units.txt"] + [x % q for q in [EXE] + OVL for x in ("%s.yaml", "carve.%s.txt", "carve.%s.mk",
                                                                                  "symbols.%s.txt")]:
        if os.path.exists(cfg(ROOT, p)):
            shutil.copy(cfg(ROOT, p), cfg(SCRATCH, p))
    for q in [EXE] + OVL:
        if os.path.isdir(os.path.join(ROOT, "src", q)):
            shutil.copytree(os.path.join(ROOT, "src", q), os.path.join(SCRATCH, "src", q))
    shutil.copytree(os.path.join(ROOT, "src", "shared"), os.path.join(SCRATCH, "src", "shared"))
    use_root(SCRATCH)


def expect(code, fn, *a):
    try:
        fn(*a)
    except Refuse as e:
        ok = (" %s " % code) in str(e) + " "
        print("control %-15s %s" % (code, "tripped" if ok else "WRONG: " + str(e)))
        return ok
    print("control %-15s NOT refused" % code)
    return False


def noncontig_target(root, prog):
    """First uncarved jtbl row lo of prog (address order) that carve_jtbl would refuse non-contiguous on the live carve
    record, probed without placing (T15.c3: a fixed address goes stale once a wave carves it); None when there is none."""
    rows = jtbl_rows(prog)
    blo, bhi, _ = rodata_block(root, prog, read_record(root, prog))
    _, jt, ro, _ = segment.read_carves(prog)
    carved = segment.carved_rodata(prog, jt, ro)
    fns = corpus(prog)
    for lo in sorted(rows):
        hi, func, _, note = rows[lo]
        fn = fns.get(func)
        if func is None or "label-inside-scan-table" in note or fn is None or jtbl_carved(prog, lo):
            continue
        try:
            tables = bridge(prog, lo, hi, fn[1], carved, rows, fns) or [(lo, hi, hi)]
            placement_refusals(prog, [(a, p) for a, _, p in tables], fn[1], carved, blo, bhi)
        except Refuse as e:
            if " non-contiguous " in str(e) + " ":
                return lo
    return None


def plant_target(fns):
    """(vram, tu, role path | None) of the self-test's opt carve: in the exe's units on the current tree (c_units order),
    the first chunk after a unit's first that is a C definition or a role file's first function (L-B, layout.py) and a
    corpus start of that unit; a mid-role function would refuse `role-split` by design."""
    byname = dict((n, (v, t)) for v, (n, t, _) in fns.items())
    src = os.path.join(SCRATCH, "src", EXE)
    for _, tu in layout.Tree(SCRATCH).units(EXE):
        with open(os.path.join(src, tu + ".c")) as f:
            lines = f.read().rstrip("\n").split("\n")
        for a in anchors(lines, src)[1:]:
            names = a[3][1] if a[3] else a[2] if not INC_RE.match(lines[a[0]]) and len(a[2]) == 1 else set()
            for n in sorted(names):
                if byname.get(n, (0, None))[1] == tu:
                    return byname[n][0], tu, a[3][0] if a[3] else None
    refuse("no-plant", "no unit of %s has a C definition or role file past its first chunk" % EXE)


def follow_target():
    """(prog, tu, vram) of the self-test's rodata-follow split, through the current layout (T16.c4): the first unit of
    [EXE] + OVL (c_units order) with a chunk as plant_target's whose start lies in (min, max] of the unit's carved
    `rodata` table owners, so tables stay and move; a split mid role file would refuse `role-split` by design."""
    tree = layout.Tree(SCRATCH)
    for prog in [EXE] + OVL:
        fns = corpus(prog)
        byname = dict((n, v) for v, (n, t, _) in fns.items())
        owners = {}
        for r in read_record(SCRATCH, prog):
            f = table_owner(fns, prog, int(r[1], 16), int(r[2], 16)) if r[0] == "rodata" else None
            if f is not None:
                owners.setdefault(r[3], []).append(f)
        src = os.path.join(SCRATCH, "src", prog)
        for _, tu in tree.units(prog):
            if not owners.get(tu):
                continue
            with open(os.path.join(src, tu + ".c")) as f:
                lines = f.read().rstrip("\n").split("\n")
            for a in anchors(lines, src)[1:]:
                names = a[3][1] if a[3] else a[2] if not INC_RE.match(lines[a[0]]) and len(a[2]) == 1 else set()
                for n in sorted(names):
                    v = byname.get(n)
                    if v is not None and fns[v][1] == tu and min(owners[tu]) < v <= max(owners[tu]):
                        return prog, tu, v
    refuse("no-plant", "no unit of %s has carved tables on both sides of a splittable chunk" % ", ".join([EXE] + OVL))


def self_test():
    ok = probe.plant_lookup("carve", EXE, 0x800429C4)
    scratch()
    ok &= check(SCRATCH, quiet=True) == 0
    print("control check-baseline %s" % ("passed" if ok else "FAILED"))
    y = cfg(SCRATCH, EXE + ".yaml")
    with open(y) as f:
        orig = f.read()
    with open(y, "w") as f:
        f.write(orig.replace(", rodata, 10000]", ", rodata, 10004]", 1))
    t = check(SCRATCH, quiet=True) != 0
    print("control check-yaml-edit %s" % ("tripped" if t else "NOT refused"))
    ok &= t
    with open(y, "w") as f:
        f.write(orig)
    bp = segment.BOUNDARIES
    for prog, rows in plants():  # the frozen plants (fixture), each after its program's header in the scratch copy
        with open(bp) as f:
            b = f.read()
        eol = b.index("\n", b.index("# program %s " % prog)) + 1
        with open(bp, "w") as f:
            f.write(b[:eol] + "\n".join(rows) + "\n" + b[eol:])
    if not jtbl_carved(EXE, 0x80011378):
        carve_jtbl(SCRATCH, EXE, 0x80011378)  # the positive control (when the real record lacks it)
    ok &= expect("not-a-row", carve_jtbl, SCRATCH, EXE, 0x80011379)
    ok &= expect("not-a-row", carve_jtbl, SCRATCH, "rock_04", 0x800E9B04)  # hi `unknown`: a label, not a table
    t = check(SCRATCH, quiet=True) == 0  # reaches segment.carved_rodata(EXE) past the exe's `unknown`-hi plant
    print("control check-unknown-hi %s" % ("passed" if t else "FAILED"))
    ok &= t
    ok &= expect("not-a-row", carve_jtbl, SCRATCH, EXE, 0x80011E80)  # hi `unknown`: a label, not a table
    ok &= expect("no-dispatcher", carve_jtbl, SCRATCH, EXE, 0x80011E00)
    ok &= expect("no-dispatcher", carve_jtbl, SCRATCH, EXE, 0x80011E40)
    ok &= expect("straddles", carve_jtbl, SCRATCH, EXE, 0x80012090)
    ok &= expect("overlaps-carve", carve_jtbl, SCRATCH, EXE, 0x80011380)
    # was TU 32208's gap at 0x80011398 / 0x800113B0 (T35.c53), carved by W301; now probed from the live record (T15.c3)
    # W306 (3.2 T5.c1) carved the exe's last non-contiguous gap: fall back to the overlays' live records, in name order
    # fixture (3.4 T9.c2): W322 carved rock_04's last tables (0x800E99EC, 0x800E9AD0, 0x800E9B00, 0x800E9B18) and padded
    # 0x800E98F4's row to 0x800E99EC; this probe and the rock_04 controls below mean the pre-W322 record: pin it in the
    # scratch. Plant: a 0x800E99EC jtbl row when the live record lacks it; the pinned record must drop it.
    if ["jtbl", "0x800E99EC", "E9860"] not in read_record(SCRATCH, "rock_04"):
        write_record(SCRATCH, "rock_04", read_record(SCRATCH, "rock_04") + [["jtbl", "0x800E99EC", "E9860"]])
    # the pinned record means the fixture's TUs (3.4 T14.c4): a live `opt` cut it lacks (W324 E9860 -> ED3A4, EBAA0)
    # moves its tables' owners out of E9860 in the live corpus; read a corpus with those TUs folded back to their parent
    live4, fix4 = read_record(SCRATCH, "rock_04"), fixture_rows("carve.rock_04.txt")
    cut4 = dict((r[3], r[1]) for r in live4 if r[0] == "opt" and len(r) >= 4
                and r[3] not in [x[3] for x in fix4 if x[0] == "opt" and len(x) >= 4])
    live_corpus = carve.CORPUS
    carve.CORPUS = fold_corpus(live_corpus, os.path.join(SCRATCH, "functions.pinned.jsonl"), "rock_04", cut4)
    regenerate(SCRATCH, "rock_04", fix4)
    t = not jtbl_carved("rock_04", 0x800E99EC)
    print("control fixture-rock_04 %s" % ("pinned" if t else "WRONG"))
    ok &= t
    cfgdir = cfg(SCRATCH)
    for ncp in [EXE] + sorted(n[len("carve."):-len(".txt")] for n in os.listdir(cfgdir)
                              if n.startswith("carve.") and n.endswith(".txt") and n != "carve.%s.txt" % EXE):
        nc = noncontig_target(SCRATCH, ncp)
        if nc is not None:
            break
    t = nc is not None
    print("control non-contiguous target %s" % ("%s 0x%08X" % (ncp, nc) if t else "NONE"))
    ok &= t and expect("non-contiguous", carve_jtbl, SCRATCH, ncp, nc)
    ok &= bridge_controls()
    hit01 = layout.find_asm("rock_01", d_line("rock_01", 0x801EA000), SCRATCH)  # unit or L-B role file (T16.c4)
    c01 = os.path.join(SCRATCH, hit01[0]) if hit01 else os.path.join(SCRATCH, "src", "rock_01", "1EA000.c")
    # plant: a first c unit without its D_<base> line
    with open(c01) as f:
        keep = [ln for ln in f if (INC_RE.match(ln) or [None, None])[1] != d_line("rock_01", 0x801EA000)]
    with open(c01, "w") as f:
        f.writelines(keep)
    ok &= expect("no-rodata-block", carve_rodata, SCRATCH, "rock_01", 0x801EA004, None)
    if any(r[0] == "rodata" and r[1] == "0x800E9894" for r in read_record(SCRATCH, "rock_04")):
        uncarve_rodata(SCRATCH, "rock_04", 0x800EA2A8)  # the real record has it (T4.c2 gate): block row and D_ drop stay
    rec4 = read_record(SCRATCH, "rock_04")  # a merged E9860 record (T44.c1) keeps other tables' rows: drop them too
    # fixture (3.4 T5.c14): the rock_04 rodata controls below mean one unit E9860 over [0x800E9B30, end); a live `opt`
    # cut (W321 EE334) moves their tables' owners to another TU. Pin that state in the scratch: drop rock_04's `opt`
    # rows and, until rodata-merge, read a corpus whose opt-child TUs fold back to their parent.
    real0, parent = carve.CORPUS, dict((r[3], r[1]) for r in rec4 if r[0] == "opt" and len(r) >= 4)
    if any(r[0] in ("rodata", "opt") for r in rec4):
        regenerate(SCRATCH, "rock_04", [r for r in rec4 if r[0] not in ("rodata", "opt")])
    carve.CORPUS = fold_corpus(real0, os.path.join(SCRATCH, "functions.rock_04.jsonl"), "rock_04", parent)
    ok &= expect("no-function", carve_rodata, SCRATCH, "rock_04", 0x800EA2AC, None)
    ok &= expect("no-table", carve_rodata, SCRATCH, "rock_04", 0x800E9C84, None)
    ok &= expect("size-mismatch", carve_rodata, SCRATCH, "rock_04", 0x800EA2A8, 16)  # 24: a legal pad < 8 (T44.c1)
    carve_rodata(SCRATCH, "rock_04", 0x800EA2A8, 20)  # positive control: overlay block + D_ line drop
    if any(r[0] == "rodata" and r[1] == "0x8001004C" for r in read_record(SCRATCH, EXE)):
        uncarve_rodata(SCRATCH, EXE, 0x8001574C)  # the real record has it (T13 W13 gate)
    carve_rodata(SCRATCH, EXE, 0x8001574C, 28)  # positive control: exe
    c4 = os.path.join(SCRATCH, "src", "rock_04", "E9860.c")
    with open(c4) as f:
        c4s = f.read()
    y4 = open(cfg(SCRATCH, "rock_04.yaml")).read()
    _, jt0, ro0, _ = segment.read_carves(EXE)  # the 120A0 piece holding 0x8001004C (its jtbl/data rows widen it, T28.c1)
    p120 = [a for a, b, t in segment.carved_rodata(EXE, jt0, ro0) if t == "120A0" and a <= 0x8001004C < b]
    off120 = p120[0] - segment.EXE["rodata_lo"] + segment.EXE["header"] if p120 else -1
    d4 = d_line("rock_04", 0x800E9860)  # the overlay's data-chunk name, as carve itself spells it
    t = (d4 not in c4s and ["block", "0x800E9B30"] in read_record(SCRATCH, "rock_04")
         and "\n%s = 0x800E9860;\n" % d4 in open(cfg(SCRATCH, "symbols.rock_04.txt")).read()
         and "- [0x34, .rodata, E9860]\n" in y4 and "- [0x2D0, c, E9860]\n" in y4
         and "- [0x%X, .rodata, 120A0]\n" % off120 in open(cfg(SCRATCH, EXE + ".yaml")).read()
         and check(SCRATCH, quiet=True) == 0)
    print("control rodata-carve  %s" % ("placed" if t else "WRONG"))
    ok &= t
    t = jtbl_carved(EXE, 0x8001004C)  # planted (T35.c53): boundaries jtbl row inside the exe `rodata` row just placed
    print("control jtbl-in-rodata %s" % ("carved" if t else "WRONG"))
    ok &= t and expect("overlaps-carve", carve_jtbl, SCRATCH, EXE, 0x8001004C)
    ok &= expect("overlaps-carve", carve_rodata, SCRATCH, "rock_04", 0x800EA2A8, None)
    ok &= expect("overlaps-carve", carve_rodata, SCRATCH, EXE, 0x8001574C, None)
    # planted: 0x800EBAA0 (its table lies between EA2A8's and EF738's) in another TU
    real, carve.CORPUS = carve.CORPUS, os.path.join(SCRATCH, "functions.jsonl")
    with open(real) as f, open(carve.CORPUS, "w") as g:
        g.writelines(l.replace('"tu": "E9860"', '"tu": "EBAA0"') if '"prog": "rock_04"' in l and '"vram": "0x800EBAA0"' in l
                     else l for l in f)
    ok &= expect("foreign-rodata", carve_rodata, SCRATCH, "rock_04", 0x800EF738, None)  # was non-contiguous before T44.c1
    carve.CORPUS = real
    with open(c4, "w") as f:
        f.write(c4s.replace("\n\n", "\n\n%s\n\n" % layout.asm_line("rock_04", "E9860", d4), 1))
    t = check(SCRATCH, quiet=True) != 0
    print("control check-d-line  %s" % ("tripped" if t else "NOT refused"))
    ok &= t
    with open(c4, "w") as f:
        f.write(c4s)
    r4 = cfg(SCRATCH, "carve.rock_04.txt")
    with open(r4) as f:
        r4s = f.read()
    with open(r4, "w") as f:
        f.write(r4s.replace("rodata 0x800E9894 0x800E98A8", "rodata 0x800E9890 0x800E98A8"))
    t = check(SCRATCH, quiet=True) != 0
    print("control check-rodata  %s" % ("tripped" if t else "NOT refused"))
    ok &= t
    with open(r4, "w") as f:
        f.write(r4s)
    # second table in one unit (T44.c1): ED3A4's 244 B table merges with EA2A8's into one `.rodata E9860` range
    ok &= expect("size-mismatch", carve_rodata, SCRATCH, "rock_04", 0x800ED3A4, 252)  # pad 8 >= alignment 8
    carve_rodata(SCRATCH, "rock_04", 0x800ED3A4, 248)  # pad 4 < alignment 8: accepted
    y4 = open(cfg(SCRATCH, "rock_04.yaml")).read()
    t = ([r for r in read_record(SCRATCH, "rock_04") if r[0] == "rodata"] == [
        ["rodata", a, b, "E9860"] for a, b in (("0x800E9894", "0x800E98AC"), ("0x800E98AC", "0x800E98C0"),
                                               ("0x800E98C0", "0x800E98F4"), ("0x800E98F4", "0x800E99E8"))]
         and y4.count(", .rodata, E9860]") == 1 and "- [0x34, .rodata, E9860]\n" in y4 and "- [0x188, rodata, E99E8]\n" in y4
         and check(SCRATCH, quiet=True) == 0)
    print("control rodata-merge  %s" % ("placed" if t else "WRONG"))
    ok &= t
    carve.CORPUS = real0  # end of the pinned rock_04 fixture
    ok &= data_controls()
    fns = corpus(EXE)
    tgt, tu, role = plant_target(fns)  # through the current layout (T15.c2): never a fixed address
    nt = segment.hexname(tgt)
    print("control plant target %s 0x%08X %s%s" % (tu, tgt, fns[tgt][0], " (role file %s)" % role if role else ""))
    ok &= expect("not-a-start", carve_opt, SCRATCH, EXE, tu, tgt + 4, "")
    start = dict((n, v) for v, n in text_tus(EXE))[tu]
    ok &= expect("tu-start", carve_opt, SCRATCH, EXE, tu, start, "")
    # gate (T23): an injected red hash restores every written file, refuses carve-red
    real_gate = (carve.gate_build, carve.gate_split)
    carve.gate_build, carve.gate_split = (lambda root, prog: "sha"), (lambda root, prog: 0)
    paths = opt_paths(SCRATCH, EXE, tu, nt)
    before = [open(p, "rb").read() if os.path.exists(p) else None for p in paths]
    t = expect("carve-red", carve_opt_gated, SCRATCH, EXE, tu, tgt, "-O0 -G0")
    carve.gate_build, carve.gate_split = real_gate
    t = t and before == [open(p, "rb").read() if os.path.exists(p) else None for p in paths]
    print("control opt-gate-restore %s" % ("restored" if t else "WRONG"))
    ok &= t
    os.makedirs(os.path.join(SCRATCH, ASM_REL, EXE), exist_ok=True)  # stale split output a carve must drop (C0289)
    os.makedirs(os.path.join(SCRATCH, BUILD, "split"), exist_ok=True)
    open(os.path.join(SCRATCH, ASM_REL, EXE, "stale.s"), "w").close()
    open(os.path.join(SCRATCH, BUILD, "split", EXE + ".stamp"), "w").close()
    carve_opt(SCRATCH, EXE, tu, tgt, "-O0 -G0")  # positive control: a C-definition chunk (or its role file) moves
    t = not os.path.exists(os.path.join(SCRATCH, ASM_REL, EXE)) and \
        not os.path.exists(os.path.join(SCRATCH, BUILD, "split", EXE + ".stamp"))
    print("control opt-resplit   %s" % ("dropped" if t else "WRONG"))
    ok &= t
    src = os.path.join(SCRATCH, "src", EXE)
    with open(os.path.join(src, nt + ".c")) as f:
        new = f.read()
    with open(os.path.join(src, tu + ".c")) as f:
        head = f.read()
    f429 = fns[tgt][0]
    if role:  # a role file's first function: its include moves, its INCLUDE_ASM folders name the new unit
        inc = '#include "%s"' % os.path.relpath(role, src)
        moved = inc in new.split("\n") and inc not in head.split("\n") and \
            "nonmatchings/%s\"" % tu not in open(role).read()
    else:  # a C definition: it moves, the carried block between (T23) precedes it
        d = re.search(r"\n\n[^\n]*\b%s\s*\(" % f429, new)
        moved = d is not None and f429 not in new[:d.start()] and f429 not in head
    t = (new.startswith('#include "common.h"\n\n') and moved
         and "nonmatchings/%s\"" % tu not in new and "CFLAGS_%s := -O0 -G0" % nt in open(cfg(SCRATCH, "carve.%s.mk" % EXE)).read()
         and "%s %s" % (EXE, nt) in open(cfg(SCRATCH, "c_units.txt")).read())
    print("control opt-split     %s" % ("moved" if t else "WRONG"))
    ok &= t
    # rodata-follow (T23): a unit's carved rows split at a chunk between their owners: the later owners' rows move.
    # Target through the current layout (T16.c4): on L-B rock_04 ED3A4 sits mid role file (refuses role-split).
    p4, tu4, v4 = follow_target()
    n4 = segment.hexname(v4)
    print("control follow target %s %s 0x%08X" % (p4, tu4, v4))
    fns4 = corpus(p4)
    own = [(r[1], r[3], table_owner(fns4, p4, int(r[1], 16), int(r[2], 16)))
           for r in read_record(SCRATCH, p4) if r[0] == "rodata"]
    carve_opt(SCRATCH, p4, tu4, v4, "")
    got = [(r[1], r[3]) for r in read_record(SCRATCH, p4) if r[0] == "rodata"]
    want = [(lo, n4 if t == tu4 and f is not None and f >= v4 else t) for lo, t, f in own]
    lo1 = min([int(lo, 16) for lo, t in want if t == n4] or [0])
    blo = rodata_block(SCRATCH, p4, read_record(SCRATCH, p4))[0] - (segment.EXE["header"] if p4 == EXE else 0)
    t = got == want and {n4, tu4} <= {t for _, t in want} and \
        "- [0x%X, .rodata, %s]\n" % (lo1 - blo, n4) in open(cfg(SCRATCH, p4 + ".yaml")).read()
    print("control opt-rodata-follow %s" % ("moved" if t else "WRONG %s" % got))
    ok &= t
    ok &= preamble_control()
    ok &= role_controls()
    carve.CORPUS = live_corpus  # end of the pinned rock_04 record's corpus
    use_root(ROOT)
    if not ok:
        print("CARVE CONTROL FAILED")
        return 1
    print("CARVE CONTROL OK")
    return 0


def bridge_controls():
    """T11.c1: a jtbl carve bridging a gap of same-TU tables. Target through the record and boundaries (C0307): the
    first exe TU whose record rows are jtbl/rodata rows, one of them (the cut; any row, T11.c3) followed by a chain (>= 2)
    of tables of its dispatchers' TU (zero pad < alignment between); the scratch record keeps the TU's rows up to the cut,
    the chain's last table is carved. A gap dispatcher planted into another TU refuses non-contiguous; as is, one row per
    table."""
    rec, rows, fns = read_record(SCRATCH, EXE), jtbl_rows(EXE), corpus(EXE)
    tus = []
    for r in rec:
        if r[0] in ("jtbl", "rodata", "data") and r[-1] not in tus:
            tus.append(r[-1])
    found = None
    for t in tus:
        tr = sorted([r for r in rec if r[0] in ("jtbl", "rodata", "data") and r[-1] == t], key=lambda r: int(r[1], 16))
        if any(r[0] == "data" for r in tr):
            continue
        align = unit_align(EXE, t)
        for i, cut in enumerate(tr):
            if int(cut[1], 16) not in rows:
                continue
            # a rodata row's hi already carries its pad; a jtbl row ends at its boundaries hi
            chain, p = [], int(cut[2], 16) if cut[0] == "rodata" else rows[int(cut[1], 16)][0]
            while p in rows and rows[p][1] is not None and fns.get(rows[p][1], (0, None))[1] == t:
                chain.append(p)
                q = rows[p][0]
                while q not in rows and q - rows[p][0] < align and dict(retail_words(EXE, q, q + 4)).get(q) == 0:
                    q += 4
                p = q
            gap = [g for g in chain[:-1] if rows[g][1] != rows[chain[-1]][1]] if len(chain) >= 2 else []
            if gap:
                found = (t, tr[:i + 1], tr[i + 1:], chain, gap)
                break
        if found:
            break
    if not found:
        print("control bridge target  NOT FOUND")
        return False
    t, kept, tr, chain, gap = found
    print("control bridge target  %s 0x%08X <- 0x%08X (%d gap tables)" % (t, int(kept[-1][1], 16), chain[-1], len(chain) - 1))
    regenerate(SCRATCH, EXE, [r for r in rec if r not in tr])
    real, carve.CORPUS = carve.CORPUS, os.path.join(SCRATCH, "functions.jsonl")
    with open(real) as f, open(carve.CORPUS, "w") as g:
        for line in f:
            j = json.loads(line)
            if j["prog"] == EXE and int(j["vram"], 16) == rows[gap[0]][1]:
                j["tu"] = "PLANT"
                line = json.dumps(j) + "\n"
            g.write(line)
    ok = expect("non-contiguous", carve_jtbl, SCRATCH, EXE, chain[-1])  # a foreign-TU table in the gap
    carve.CORPUS = real
    carve_jtbl(SCRATCH, EXE, chain[-1])
    got = sorted(int(r[1], 16) for r in read_record(SCRATCH, EXE) if r[0] in ("jtbl", "rodata") and r[-1] == t)
    t2 = got == [int(r[1], 16) for r in kept] + chain and check(SCRATCH, quiet=True) == 0
    print("control jtbl-bridge    %s" % ("placed" if t2 else "WRONG %s" % " ".join("0x%08X" % v for v in got)))
    regenerate(SCRATCH, EXE, rec)
    return ok and t2


def data_controls():
    """T28.c1: a same-unit run between two of a unit's exe tables (a middle `rodata` row dropped, a C reference planted
    in the unit) carves `data` as one block; the same run referenced from another unit's C refuses `foreign-rodata`.
    The record and the C files are restored after."""
    rec0 = read_record(SCRATCH, EXE)
    ro = [(int(r[1], 16), int(r[2], 16), r[3]) for r in rec0 if r[0] == "rodata"]
    mid = [m for m in ro if any(a[1] == m[0] and a[2] == m[2] for a in ro) and any(b[0] == m[1] and b[2] == m[2] for b in ro)]
    if not mid:
        print("control data-plant    WRONG: no unit with three adjacent exe rodata rows")
        return False
    lo, hi, tu = mid[0]
    other = [t for _, t in layout.Tree(SCRATCH).units(EXE) if t != tu][0]
    paths = [os.path.join(SCRATCH, "src", EXE, x + ".c") for x in (tu, other)]
    saved = [open(x).read() for x in paths]
    regenerate(SCRATCH, EXE, [r for r in rec0 if r[:3] != ["rodata", "0x%08X" % lo, "0x%08X" % hi]])
    with open(paths[0], "a") as f:
        f.write("extern s32 D_%08X[];\n" % lo)
    with open(paths[1], "a") as f:
        f.write("extern s32 D_%08X[];\n" % lo)
    ok = expect("foreign-rodata", carve_data, SCRATCH, EXE, lo, tu, hi)
    with open(paths[1], "w") as f:
        f.write(saved[1])
    # C0540 plant: the same D_ name in another program's .s and C is no ref of this program (overlays share addresses)
    plants = [os.path.join(ASM, OVL[1], "selftest_C0540.s"), os.path.join(SCRATCH, "src", OVL[1], "selftest_C0540.c")]
    try:
        for x, line in zip(plants, ("    lw $v0, %%lo(D_%08X)($v0)\n", "extern s32 D_%08X[];\n")):
            os.makedirs(os.path.dirname(x), exist_ok=True)
            with open(x, "w") as f:
                f.write(line % lo)
        carve_data(SCRATCH, EXE, lo, tu, hi)
    except Refuse as e:
        print("control data-foreign-prog WRONG: " + str(e))
        ok = False
    finally:
        for x in plants:
            if os.path.exists(x):
                os.remove(x)
    _, jt, ro2, _ = segment.read_carves(EXE)
    pieces = [(a, b) for a, b, t in segment.carved_rodata(EXE, jt, ro2) if t == tu]
    t = (["data", "0x%08X" % lo, "0x%08X" % hi, tu] in read_record(SCRATCH, EXE) and len(pieces) == 1
         and pieces[0][0] < lo and hi < pieces[0][1] and check(SCRATCH, quiet=True) == 0)
    print("control data-merge    %s %s 0x%08X-0x%08X" % ("placed" if t else "WRONG", tu, lo, hi))
    with open(paths[0], "w") as f:
        f.write(saved[0])
    regenerate(SCRATCH, EXE, rec0)
    return ok and t


def preamble_control():
    """T23: a declaration between chunks of the head, and a member body's file-scope extern/prototype (the block's
    #defines applied), reach the tail's preamble (a comment there does not); the head is written unchanged."""
    d = os.path.join(SCRATCH, "src", "Q")
    os.makedirs(d, exist_ok=True)
    unit, new = os.path.join(d, "unit.c"), os.path.join(d, "C0000.c")
    with open(os.path.join(d, "body.c"), "w") as f:  # a member body whose file-scope extern later bodies rely on
        f.write('#include "common.h"\n#include "mmx6/x4.h"\n'
                "extern s16 D_Y;\nvoid func_q(s32);\n#define MU s32\nMU func_m(void);\n#undef MU\n\n"  # MU: its own
                "void func_q(s32 a) {\n    D_Y = a;\n}\n")  # macro, so func_m's prototype is not carried
    head = ['#include "common.h"', "", layout.asm_line("Q", "unit", "func_a"), "", "extern u8 D_X;",
            "void func_b(void);", "", "// func_c: its doc comment stays with it", "void func_c(void) {", "}", "",
            "#define D_Y D_Y_s16", "#define func_q func_e", '#include "body.c"', "#undef D_Y", "#undef func_q"]
    with open(unit, "w") as f:
        f.write("\n".join(head + ["", layout.asm_line("Q", "unit", "func_d")]) + "\n")
    split_c(unit, new, "func_d", "unit", "C0000")
    t = (open(unit).read() == "\n".join(head) + "\n" and open(new).read() == "\n".join(
        ['#include "common.h"', "", "extern u8 D_X;", "void func_b(void);", "", '#include "mmx6/x4.h"', "extern s16 D_Y_s16;",
         "void func_e(s32);", "", layout.asm_line("Q", "C0000", "func_d")]) + "\n")
    print("control opt-preamble  %s" % ("kept" if t else "WRONG"))
    return t


def role_controls():
    """Second pass (T5): split_c on a planted thin unit over two role files (scratch src/P/, never src/): a split point
    inside a role file refuses `role-split`, the first chunk `tu-start`; the second role file's first function splits
    at its include, the moved role file's INCLUDE_ASM folders renamed to the new unit."""
    d = os.path.join(SCRATCH, "src", "P")
    thin, new, ra, rb = (os.path.join(d, x) for x in ("thin.c", "B0000.c", "sys/a.c", "sys/b.c"))
    plant = {thin: '#include "common.h"\n\n#include "sys/a.c"\n\n#include "sys/b.c"\n',
             ra: "%s\n\nvoid func_a2(void) {\n}\n" % layout.asm_line("P", "thin", "func_a1"),
             rb: "%s\n\n%s\n" % (layout.asm_line("P", "thin", "func_b1"), layout.asm_line("P", "thin", "func_b2"))}
    os.makedirs(os.path.dirname(ra), exist_ok=True)
    for p, t in plant.items():
        with open(p, "w") as f:
            f.write(t)
    print("control role-tree pass: thin unit %s over sys/a.c sys/b.c" % os.path.relpath(thin, SCRATCH))
    ok = expect("role-split", split_c, thin, new, "func_b2", "thin", "B0000")
    ok &= expect("role-split", split_c, thin, new, "func_a2", "thin", "B0000")
    ok &= expect("tu-start", split_c, thin, new, "func_a1", "thin", "B0000")
    split_c(thin, new, "func_b1", "thin", "B0000")
    t = (open(thin).read() == '#include "common.h"\n\n#include "sys/a.c"\n'
         and open(new).read() == '#include "common.h"\n\n#include "sys/b.c"\n'
         and open(rb).read() == plant[rb].replace("nonmatchings/thin\"", "nonmatchings/B0000\"") and open(ra).read() == plant[ra])
    print("control role-opt-split %s" % ("moved" if t else "WRONG"))
    return ok and t


if __name__ == "__main__":
    try:
        sys.exit(self_test())
    except Refuse as e:
        print(e)
        sys.exit(1)
