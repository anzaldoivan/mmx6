#!/usr/bin/env python3
"""carve.py -- deliberate segment edges per binary: jump-table rodata carves and opt-level unit splits (stdlib only).

    carve.py jtbl <prog> <table_lo>                         table = config/us/boundaries.txt `jtbl` row lo
    carve.py rodata <prog> <func_vram> [--bytes N]          tables = retail words of the rodata block inside func
    carve.py data <prog> <lo>                               same-unit const data run at a dlabel lo (T28.c1)
    carve.py opt <prog> <tu> <split vram> [--cflags "<f>"] [--gate]  split <tu> at a corpus function start
    carve.py --check                                        every record still valid (fail-closed)

Record config/us/carve.<prog>.txt (tracked, written only here): `jtbl <table_lo> <tu>` | `rodata <lo> <hi> <tu>` |
`data <lo> <hi> <tu>` | `block <hi>` | `opt <tu> <vram> <newtu> [cflags...]`, newtu = vram hex without 0x80. tools/mmx6/segment.py applies it to
the generated yaml block: an opt row is a text edge (TU <newtu>, kind of its parent); a jtbl row cuts the rodata block
at [lo, hi) into `.rodata <tu>`, which splat pairs with unit <tu> (the table migrates into its dispatcher's INCLUDE_ASM
.s). rodata: the table ranges are the maximal runs (>= 2 words) of retail words in the rodata block whose values all
lie in [func, func end) (corpus); --bytes N asserts their byte sum T (T + pad P = N, 0 <= P < the unit object's
.rodata alignment; T44.c1); one `rodata` row per run. Several tables of one unit: the unit's rows are merged into one
contiguous range in TU function order, one row per table (its trailing zero pad < alignment included); any other byte
in that range refuses `foreign-rodata` (T44.c1). jtbl: a gap between the table and the unit's carved piece made only of
boundaries jtbl tables whose dispatchers are corpus functions of the unit (each followed by zero pad < alignment) is
carved with it, one row per table in address order (`jtbl <lo> <tu>`, or `rodata <lo> <hi+pad> <tu>` when padded) and
one `CARVE jtbl OK` line each; any other byte in the gap refuses `non-contiguous` (T11.c1). data (T28.c1): [lo, hi) = the dlabel at lo to the next asm symbol
(asm/us/<prog>); tu = the TU of every reference to a D_/jtbl_ name inside [lo, hi): asm .s of every program outside
asm/us/<prog>/nonmatchings/<tu>/ (dlabel/enddlabel/.size lines are the definition) and src C (comments stripped) outside
<tu>'s include closure; none, or any foreign one, refuses `foreign-rodata`. The run must touch a `jtbl`/`rodata`/`data`
row of tu or a boundaries jtbl row whose dispatcher is in tu (else `not-adjacent`), then the jtbl refusals; the row merges
with the unit's tables like a `rodata` row (its bytes: INCLUDE_RODATA in the unit's C at its rodata-order position, by
hand). Rodata block: exe
[0x80010000, 0x800120A0); overlay [base, first text function) when its first TU is a c unit whose .c holds
`INCLUDE_ASM(..., D_<base>)`: the first carve of an overlay drops that line and records `block <hi>` (hi = the first
text function), from which segment.py cuts [base, hi) and starts the unit at hi. On a c parent, opt moves the
tail of src/<prog>/<tu>.c (from the split function's chunk) to src/<prog>/<newtu>.c and adds `<prog> <newtu>` to
config/c_units.txt; a thin unit (L-B, layout.py) splits at its role-file includes only (a split point inside a role file
refuses `role-split`; a moved role file's INCLUDE_ASM folders are renamed to <newtu>, C0070); the self-test's second
pass plants a thin unit over two role files in its scratch. The tail's preamble is the head's header plus every
non-chunk, non-comment line between its chunks (declarations, externs, #defines) plus the file-scope extern/prototype
lines of the head's member bodies (their block's #defines applied); the head is written unchanged. opt moves the
parent's `jtbl` rows whose dispatcher, and `rodata` rows whose retail words' function (corpus), starts >= the split
vram to <newtu> (rodata-follow), and removes asm/us/<prog> and build/us/split/<prog>.stamp so the next make re-splits
(C0289; T23). --gate snapshots every file the carve writes (unit, tail, role files, c_units, record, .mk, yaml),
re-splits, rebuilds the program clean and runs `sha1sum -c config/check.<prog>.sha` (log
.run/carve/gate.<prog>.log): green prints `CARVE opt GATE OK ...`; red restores the snapshot, re-splits and refuses
`carve-red`. config/us/carve.<prog>.mk (generated from the record, included by the Makefile) sets the per-unit cc1 flags
`CFLAGS_<newtu>`. Inputs: build/us/corpus/functions.jsonl (corpus.py --all) for function starts and TUs.
Retail words: extracted/us/iso/SLUS_013.95 | extracted/us/rock/NN.bin.
Prints `CARVE jtbl OK <prog> 0x<lo>` / `CARVE data OK <prog> 0x<lo>-0x<hi> <tu>` / `CARVE rodata OK <prog> 0x<func> 0x<lo>-0x<hi> <bytes>` (per range) /
`CARVE opt OK <prog> <tu>@0x<vram>`; --check prints those per verified row (rodata: `CARVE rodata OK <prog> 0x<lo>-0x<hi>`; data:
`CARVE data OK <prog> 0x<lo>-0x<hi>`) and
ends `CARVE CHECK OK <n> carves`. A refusal prints `CARVE REFUSE <code> ...`, rc 1.
"""
import json
import os
import re
import shutil
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import layout  # noqa: E402  (ASM_RE, asm_line: the INCLUDE_ASM regex and literal)
import segment  # noqa: E402
from paths import BUILD, CONFIG_V, EXTRACTED, ASM as ASM_REL, MAIN_EXE  # noqa: E402  (the version axis, 3.3 T37)

CORPUS = os.path.join(ROOT, BUILD, "corpus", "functions.jsonl")
INC_RE = layout.ASM_RE  # an INCLUDE_ASM line (the one regex, tools/mmx6/layout.py)
CDEF_RE = re.compile(r"(?!INCLUDE_ASM\b)[A-Za-z_][^;{}()#]*?\b([A-Za-z_]\w*)\s*\([^;{}]*?\)\s*\{(\s*\})?")
CINC_RE = re.compile(r"^#include \"([^\"]+\.c)\"[ \t]*$")


class Refuse(Exception):
    pass


def refuse(code, msg):
    raise Refuse("CARVE REFUSE %s %s" % (code, msg))


def use_root(root):
    """Point segment.py's inputs at root (the repo, or the self-test scratch copy)."""
    segment.ROOT = root
    segment.BOUNDARIES = os.path.join(root, CONFIG_V, "boundaries.txt")
    segment.C_UNITS = os.path.join(root, "config", "c_units.txt")


def cfg(root, *p):
    """root's config file p: c_units.txt is shared (config/), the rest address-bound (config/<VERSION>/, 3.3 T37)."""
    if p and p[0] == "c_units.txt":
        return os.path.join(root, "config", *p)
    return os.path.join(root, CONFIG_V, *p)


# ---- inputs --------------------------------------------------------------------------------------------------------

def jtbl_rows(prog):
    """{lo: (hi, func, src, note)} of prog's boundaries.txt jtbl rows (func None for `-`). Rows with hi `unknown`
    (label-inside-scan-table) are labels inside another table, not tables (config/segmentation.md): skipped."""
    out, cur = {}, None
    with open(segment.BOUNDARIES) as f:
        for line in f:
            w = line.split()
            if line.startswith("# program "):
                cur = w[2]
            elif cur == prog and len(w) >= 5 and w[0] == "jtbl" and w[2] != "unknown":
                out[int(w[1], 16)] = (int(w[2], 16), None if w[3] == "-" else int(w[3], 16), w[4], " ".join(w[5:]))
    return out


def jtbl_carved(prog, lo):
    """True when prog's boundaries jtbl row at lo lies inside a recorded `jtbl` or `rodata` range (a `rodata` row may
    cover a once-`jtbl`-carved table, T35.c53)."""
    hi = jtbl_rows(prog)[lo][0]
    _, jt, ro, _ = segment.read_carves(prog)
    return any(clo <= lo and hi <= chi for clo, chi, _ in segment.carved_rodata(prog, jt, ro))


def corpus(prog):
    """{vram: (name, tu, end)} of prog's corpus functions."""
    if not os.path.exists(CORPUS):
        refuse("no-corpus", "%s missing (run corpus.py --all after the build)" % CORPUS)
    out = {}
    with open(CORPUS) as f:
        for line in f:
            r = json.loads(line)
            if r["prog"] == prog:
                out[int(r["vram"], 16)] = (r["name"], r["tu"], int(r["end"], 16))
    return out


def retail_words(prog, lo, hi):
    """[(vram, word)] of the retail image of prog over [lo, hi), little-endian, lo 4-aligned."""
    base = segment.read_programs(segment.BOUNDARIES)[prog][0]
    if prog == segment.EXE["name"]:
        path, off = os.path.join(ROOT, EXTRACTED, "iso", MAIN_EXE), lo - base + segment.EXE["header"]
    else:
        path, off = os.path.join(ROOT, EXTRACTED, "rock", "%02d.bin" % int(prog[5:])), lo - base
    with open(path, "rb") as f:
        f.seek(off)
        b = f.read(hi - lo)
    return [(lo + i, int.from_bytes(b[i:i + 4], "little")) for i in range(0, len(b) - 3, 4)]


def d_line(prog, base):
    """The overlay's leading data-chunk INCLUDE_ASM name."""
    return "D_%08X" % base


def rodata_block(root, prog, rec):
    """(lo, hi, path) of prog's rodata block; path = the repo path of the file (the first c unit or a role file in its
    include closure, found via layout.find_asm) whose D_<base> line a first carve drops (None for the exe or an overlay
    whose record already has its `block` row)."""
    if prog == segment.EXE["name"]:
        return segment.EXE["rodata_lo"], segment.EXE["text_lo"], None
    base = segment.read_programs(segment.BOUNDARIES)[prog][0]
    his = [int(r[1], 16) for r in rec if r[0] == "block"]
    if his:
        return base, his[0], None
    tus = text_tus(prog)
    unit = tus[0][1] if tus and tus[0][0] == base else None
    hit = layout.find_asm(prog, d_line(prog, base), root) if unit in segment.c_units(prog) else None
    has = hit is not None and hit[2] == unit
    first = min([v for v in corpus(prog) if v > base], default=None)
    if not has or first is None:
        refuse("no-rodata-block", "%s first TU %s is not a c unit with INCLUDE_ASM(..., %s)" % (prog, unit, d_line(prog, base)))
    return base, first, hit[0]


def place(root, prog, rec, unit, hi, rows):
    """Append rows to the record; an overlay's first carve also drops its D_<base> line (in the file `unit`, a repo
    path from rodata_block) and records `block <hi>`."""
    if unit is not None:
        base = segment.read_programs(segment.BOUNDARIES)[prog][0]
        path = os.path.join(root, unit)
        with open(path) as f:
            lines = f.read().split("\n")
        i = [k for k, l in enumerate(lines) if (lambda m: m and m.group(1) == d_line(prog, base))(INC_RE.match(l))][0]
        del lines[i:i + (2 if i + 1 < len(lines) and not lines[i + 1].strip() else 1)]
        with open(path, "w") as f:
            f.write("\n".join(lines))
        sym = cfg(root, "symbols.%s.txt" % prog)  # a sized D_<base> hides the block's jtbls from spimdisasm (no migration)
        if os.path.exists(sym):
            with open(sym) as f:
                s = f.read()
            with open(sym, "w") as f:
                f.write(re.sub(r"(?m)^(%s = 0x%08X;)[ \t]*//.*$" % (d_line(prog, base), base), r"\1", s))
        rec = rec + [["block", "0x%08X" % hi]]
    regenerate(root, prog, rec + rows)


def placement_refusals(prog, ranges, tu, carved, blo, bhi):
    """The jtbl refusals for new ranges [(lo, hi)] of TU tu against the carved ranges and the block pieces."""
    for lo, hi in ranges:
        for clo, chi, ctu in carved:
            if lo < chi and clo < hi:
                refuse("overlaps-carve", "%s [0x%08X,0x%08X) overlaps carved [0x%08X,0x%08X) %s" % (prog, lo, hi, clo, chi, ctu))
    pieces = segment.rodata_pieces(blo, bhi, carved)
    ends = [p[0] for p in pieces[1:]] + [bhi]
    for lo, hi in ranges:
        if not any(p[0] <= lo and hi <= e for p, e in zip(pieces, ends)):
            refuse("straddles", "%s [0x%08X,0x%08X) is not inside one rodata subsegment" % (prog, lo, hi))
    if tu not in segment.c_units(prog):
        refuse("not-c", "%s TU %s is asm (rodata pairs only with a c unit)" % (prog, tu))
    merged = []
    for a, b in sorted([(a, b) for a, b, t in carved if t == tu] + list(ranges)):
        if merged and merged[-1][1] == a:
            merged[-1] = (merged[-1][0], b)
        else:
            merged.append((a, b))
    if len(merged) > 1:
        refuse("non-contiguous", "%s TU %s rodata would not be contiguous (%s)" % (
            prog, tu, " ".join("0x%08X-0x%08X" % m for m in merged)))


def read_record(root, prog):
    """[[kind, ...fields]] rows of config/us/carve.<prog>.txt, comments dropped."""
    path = cfg(root, "carve.%s.txt" % prog)
    if not os.path.exists(path):
        return []
    with open(path) as f:
        return [w for w in (l.split("#", 1)[0].split() for l in f) if w]


def write_record(root, prog, rows):
    with open(cfg(root, "carve.%s.txt" % prog), "w") as f:
        f.write("# config/us/carve.%s.txt -- carves of %s, written only by tools/mmx6/carve.py (config/segmentation.md).\n"
                "# jtbl <table_lo> <tu> | rodata <lo> <hi> <tu> | data <lo> <hi> <tu> | block <hi> | opt <tu> <vram> <newtu> [cflags...]\n"
                % (prog, prog))
        f.writelines(" ".join(r) + "\n" for r in rows)


def render_mk(prog, rows):
    out = ["# config/us/carve.%s.mk -- generated by tools/mmx6/carve.py from config/us/carve.%s.txt; included by the "
           "Makefile.\n" % (prog, prog)]
    out += ["$(B)/src/%s/%s.c.o: CFLAGS_%s := %s\n" % (prog, r[3], r[3], " ".join(r[4:]))
            for r in rows if r[0] == "opt" and len(r) > 4]
    return "".join(out)


def text_tus(prog):
    """[(vram, name)] text TUs of prog's generated block (carves applied)."""
    progs = segment.read_programs(segment.BOUNDARIES)
    out = []
    for l in segment.block(prog, progs)[1:-1]:
        w = l.strip()[3:-1].split(", ")
        if len(w) == 3 and w[1] in ("asm", "c"):
            out.append((int(w[0], 16), w[2]))
    base = progs[prog][0]
    off = (lambda o: o - segment.EXE["header"] + base) if prog == segment.EXE["name"] else (lambda o: o + base)
    return [(off(o), n) for o, n in out]


def regenerate(root, prog, rows):
    """Record, .mk and yaml block of prog from rows."""
    write_record(root, prog, rows)
    with open(cfg(root, "carve.%s.mk" % prog), "w") as f:
        f.write(render_mk(prog, rows))
    out = segment.block(prog, segment.read_programs(segment.BOUNDARIES))
    if segment.splice(cfg(root, prog + ".yaml"), out):
        refuse("yaml", "%s has no single BEGIN/END block" % cfg(root, prog + ".yaml"))


# ---- jtbl ----------------------------------------------------------------------------------------------------------

def carve_jtbl(root, prog, lo):
    rows = jtbl_rows(prog)
    if lo not in rows:
        refuse("not-a-row", "%s 0x%08X is not a jtbl row lo of config/us/boundaries.txt" % (prog, lo))
    hi, func, _, note = rows[lo]
    if func is None or "label-inside-scan-table" in note:
        refuse("no-dispatcher", "%s 0x%08X row has func `-` or note label-inside-scan-table" % (prog, lo))
    rec = read_record(root, prog)
    blo, bhi, unit = rodata_block(root, prog, rec)
    _, jt, ro, _ = segment.read_carves(prog)
    carved = segment.carved_rodata(prog, jt, ro)
    fns = corpus(prog)
    fn = fns.get(func)
    if fn is None:
        refuse("no-function", "%s dispatcher 0x%08X is not a corpus function start" % (prog, func))
    tables = bridge(prog, lo, hi, fn[1], carved, rows, fns) or [(lo, hi, hi)]
    placement_refusals(prog, [(a, p) for a, _, p in tables], fn[1], carved, blo, bhi)
    place(root, prog, rec, unit, bhi, [["jtbl", "0x%08X" % a, fn[1]] if p == b else
                                       ["rodata", "0x%08X" % a, "0x%08X" % p, fn[1]] for a, b, p in tables])
    for a, b, p in tables:
        print("CARVE jtbl OK %s 0x%08X%s" % (prog, a, "" if p == b else " as rodata 0x%08X-0x%08X (pad)" % (a, p)))


def bridge(prog, lo, hi, tu, carved, rows, fns):
    """T11.c1: [(lo, hi, hi_with_pad)] in address order of the target and the gap tables between it and tu's carved
    piece, when that gap is only boundaries jtbl tables whose dispatchers are corpus functions of tu, each followed by
    zero pad < the unit object's .rodata alignment; None when there is no gap or it holds anything else
    (placement_refusals then decides: overlaps-carve, straddles, non-contiguous)."""
    own = [(a, b) for a, b, t in carved if t == tu]
    if len(own) != 1 or not (hi <= own[0][0] or own[0][1] <= lo):
        return None
    glo, ghi = (hi, own[0][0]) if hi <= own[0][0] else (own[0][1], lo)
    if glo == ghi:
        return None
    align, words = unit_align(prog, tu), dict(retail_words(prog, glo, ghi))
    out, p = [[lo, hi, hi]] if hi <= own[0][0] else [], glo
    while p < ghi:
        if p in rows:
            h, f = rows[p][0], rows[p][1]
            if f is None or "label-inside-scan-table" in rows[p][3] or fns.get(f, (0, None))[1] != tu or h > ghi:
                break
            out.append([p, h, h])
            p = h
            continue
        q = p
        while q < ghi and q not in rows and words.get(q) == 0:
            q += 4
        if not out or q == p or q - p >= align or (q < ghi and q not in rows):
            break
        out[-1][2] = q
        p = q
    if p < ghi:  # not bridgeable: placement_refusals refuses (straddles, ..., non-contiguous) as before T11.c1
        return None
    if not out or out[0][0] != lo:
        out.append([lo, hi, hi])
    return [tuple(x) for x in out]


# ---- data ----------------------------------------------------------------------------------------------------------

ASM = os.path.join(ROOT, ASM_REL)
NAME_RE = re.compile(r"\b(?:D|jtbl)_([0-9A-F]{8})\b")
LABEL_RE = re.compile(r"^\s*(dlabel|glabel|jlabel)\s+(\w+)")
WORD_RE = re.compile(r"^\s*/\*\s*[0-9A-F]+\s+([0-9A-F]{8})\s")
DEF_RE = re.compile(r"^\s*(dlabel|enddlabel|nonmatching|\.size)\b")


def asm_files(prog=None):
    """Every .s path under asm/ (asm/us/<prog>/ when prog is given), sorted."""
    top = os.path.join(ASM, prog) if prog else ASM
    return sorted(os.path.join(d, n) for d, _, ns in os.walk(top) for n in ns if n.endswith(".s"))


def data_hi(prog, lo):
    """hi of the data run at the dlabel lo: the next asm symbol after it in its .s, else the file's last word + 4."""
    for path in asm_files(prog):
        with open(path, errors="replace") as f:
            lines = f.read().split("\n")
        at = [i for i, l in enumerate(lines) if (lambda m: m and m.group(1) == "dlabel" and
                                                 NAME_RE.fullmatch(m.group(2)) and int(m.group(2)[-8:], 16) == lo)(LABEL_RE.match(l))]
        if not at:
            continue
        hi = None
        for l in lines[at[0] + 1:]:
            m, w = LABEL_RE.match(l), WORD_RE.match(l)
            if m and m.group(1) != "jlabel" and re.search(r"_([0-9A-F]{8})$", m.group(2)) and int(m.group(2)[-8:], 16) > lo:
                return int(m.group(2)[-8:], 16)
            if w:
                hi = int(w.group(1), 16) + 4
        if hi is not None:
            return hi
    refuse("no-symbol", "%s no `dlabel` at 0x%08X in asm/%s (split first)" % (prog, lo, prog))


def unit_closure(root, prog, tu):
    """Repo paths of src/<prog>/<tu>.c and every file it includes (transitively)."""
    tree, seen = layout.Tree(root), set()
    todo = [tree.unit_rel(prog, tu)]
    while todo:
        r = todo.pop()
        if r in seen or not tree.exists(r):
            continue
        seen.add(r)
        todo += [e.target if e.target.startswith("src/") else layout.norm(r, e.target)
                 for e in layout.parse(tree.lines(r)) if e.kind == "inc"]
    return seen


def data_refs(root, prog, lo, hi):
    """[("path:line", tu | None)] of the references to a D_/jtbl_ name inside [lo, hi): asm .s of prog only
    (definition lines skipped; tu = <x> under asm/us/<prog>/nonmatchings/<x>/, else None) and the src C of prog only:
    under src/<prog>/ or in a unit's include closure (comments stripped; tu = each unit of prog whose include closure
    holds the file, None when none does). Overlays share addresses: another program's same-named D_ is no ref (C0540)."""
    out = []
    hit = lambda l: any(lo <= int(x, 16) < hi for x in NAME_RE.findall(l))
    mine = os.path.join(ASM, prog, "nonmatchings") + os.sep
    for path in asm_files(prog):
        with open(path, errors="replace") as f:
            for i, l in enumerate(f, 1):
                if hit(l) and not DEF_RE.match(l):
                    tu = path[len(mine):].split(os.sep)[0] if path.startswith(mine) else None
                    out.append(("%s:%d" % (os.path.relpath(path, ROOT), i), tu))
    closures = [(t, unit_closure(root, prog, t)) for _, t in layout.Tree(root).units(prog)]
    for d, _, ns in os.walk(os.path.join(root, "src")):
        for n in sorted(ns):
            if not n.endswith((".c", ".h")):
                continue
            rel = os.path.relpath(os.path.join(d, n), root)
            if not rel.startswith("src/%s/" % prog) and not any(rel in c for _, c in closures):
                continue
            with open(os.path.join(d, n), errors="replace") as f:
                t = re.sub(r"/\*.*?\*/", lambda m: "\n" * m.group(0).count("\n"), f.read(), flags=re.S)
            for i, l in enumerate(t.split("\n"), 1):
                if hit(l.split("//", 1)[0]):
                    out += [("%s:%d" % (rel, i), u) for u in ([u for u, c in closures if rel in c] or [None])]
    return out


def data_adjacent(prog, lo, hi, tu, rec, fns):
    """True when [lo, hi) touches a `jtbl`/`rodata`/`data` row of tu, or a boundaries jtbl row whose dispatcher is in tu."""
    rows = jtbl_rows(prog)
    ranges = [(int(r[1], 16), rows.get(int(r[1], 16), (0,))[0]) for r in rec if r[0] == "jtbl" and r[2] == tu]
    ranges += [(int(r[1], 16), int(r[2], 16)) for r in rec if r[0] in ("rodata", "data") and r[3] == tu]
    ranges += [(a, b) for a, (b, f, _, n) in rows.items() if f is not None and "label-inside-scan-table" not in n
               and fns.get(f, (None, None))[1] == tu]
    return any(b == lo or a == hi for a, b in ranges)


def carve_data(root, prog, lo, tu=None, hi=None):
    """Carve the const data run at the dlabel lo into the rodata of the one TU that references it (tu: asserted, hi: given
    instead of read from asm/; the self-test's plants)."""
    rec = read_record(root, prog)
    blo, bhi, unit = rodata_block(root, prog, rec)
    hi = data_hi(prog, lo) if hi is None else hi
    refs = data_refs(root, prog, lo, hi)
    tus = sorted({u or "-" for _, u in refs})
    if len(tus) != 1 or tus[0] == "-" or tu not in (None, tus[0]):
        refuse("foreign-rodata", "%s [0x%08X,0x%08X) referenced from TUs %s: %s" % (
            prog, lo, hi, " ".join(tus) or "none", " ".join("%s(%s)" % (p, u or "-") for p, u in refs) or "no reference"))
    tu = tus[0]
    if not data_adjacent(prog, lo, hi, tu, rec, corpus(prog)):
        refuse("not-adjacent", "%s [0x%08X,0x%08X) touches no table of TU %s" % (prog, lo, hi, tu))
    _, jt, ro, _ = segment.read_carves(prog)
    placement_refusals(prog, [(lo, hi)], tu, segment.carved_rodata(prog, jt, ro), blo, bhi)
    place(root, prog, rec, unit, bhi, [["data", "0x%08X" % lo, "0x%08X" % hi, tu]])
    print("CARVE data OK %s 0x%08X-0x%08X %s" % (prog, lo, hi, tu))


# ---- rodata --------------------------------------------------------------------------------------------------------

def table_runs(prog, blo, bhi, flo, fend):
    """[(lo, hi)] maximal runs (>= 2 words) of retail words in [blo, bhi) whose values all lie in [flo, fend)."""
    runs, cur = [], None
    for v, w in retail_words(prog, blo, bhi) + [(bhi, None)]:
        if w is not None and flo <= w < fend:
            cur = [cur[0], v + 4] if cur else [v, v + 4]
            continue
        if cur and cur[1] - cur[0] >= 8:
            runs.append(tuple(cur))
        cur = None
    return runs


def unit_align(prog, tu):
    """sh_addralign of the .rodata section of the built unit object build/us/src/<prog>/<tu>.c.o (1 when absent: no pad)."""
    path = os.path.join(ROOT, BUILD, "src", prog, "%s.c.o" % tu)
    if not os.path.exists(path):
        return 1
    with open(path, "rb") as f:
        b = f.read()
    shoff, = struct.unpack_from("<I", b, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", b, 0x2E)
    secs = [struct.unpack_from("<10I", b, shoff + i * shentsize) for i in range(shnum)]
    stro = secs[shstrndx][4]
    for s in secs:
        if b[stro + s[0]:b.index(b"\0", stro + s[0])] == b".rodata":
            return max(1, s[8])
    return 1


def unit_layout(prog, tu, lo, hi, align, data=()):
    """[(lo, hi_with_pad, owner)] of the tables of tu's functions tiling [lo, hi), each followed by its zero pad
    (< align bytes); refuse foreign-rodata on any other byte, a table of another TU, or tables out of TU order.
    data = tu's recorded `data` runs [(lo, hi)] (T28.c1): tiles with owner None, no pad after them."""
    fns = corpus(prog)
    starts = {}
    for v, (_, t, e) in fns.items():
        for a, b in table_runs(prog, lo, hi, v, e):
            starts[a] = (b, v, t)
    dstarts = dict(data)
    words = dict(retail_words(prog, lo, hi))
    out, p = [], lo
    while p < hi:
        if p in dstarts:
            out.append([p, dstarts[p], None])
            p = dstarts[p]
            continue
        if p in starts:
            b, v, t = starts[p]
            last = [x[2] for x in out if x[2] is not None]
            if t != tu or (last and v < last[-1]):
                refuse("foreign-rodata", "%s [0x%08X,0x%08X) holds 0x%08X-0x%08X, a table of 0x%08X (TU %s)%s" % (
                    prog, lo, hi, p, b, v, t, "" if t != tu else " out of TU function order"))
            out.append([p, b, v])
            p = b
            continue
        q = p
        while q < hi and q not in starts and q not in dstarts and words.get(q) == 0:
            q += 4
        if not out or out[-1][2] is None or q == p or q - p >= align or q >= hi or (q not in starts and q not in dstarts):
            refuse("foreign-rodata", "%s [0x%08X,0x%08X) holds 0x%08X-0x%08X, neither a table of TU %s nor pad < %d" % (
                prog, lo, hi, p, max(q, p + 4), tu, align))
        out[-1][1] = q
        p = q
    return [tuple(x) for x in out]


def carve_rodata(root, prog, func, nbytes):
    """Carve func's tables; several tables of one unit become one contiguous range in TU function order (the unit's
    existing `rodata` rows merged), one row per table with its trailing pad. --bytes N accepts tables T + pad P = N,
    0 <= P < the unit object's .rodata alignment."""
    fn = corpus(prog).get(func)
    if fn is None:
        refuse("no-function", "%s 0x%08X is not a corpus function start" % (prog, func))
    tu = fn[1]
    rec = read_record(root, prog)
    blo, bhi, unit = rodata_block(root, prog, rec)
    runs = table_runs(prog, blo, bhi, func, fn[2])
    if not runs:
        refuse("no-table", "%s no run of >= 2 words in [0x%08X,0x%08X) points into 0x%08X" % (prog, blo, bhi, func))
    total = sum(b - a for a, b in runs)
    align = unit_align(prog, tu)
    if nbytes is not None and not 0 <= nbytes - total < align:
        refuse("size-mismatch", "%s 0x%08X tables are %d bytes, not %d (pad < %d; %s)" % (
            prog, func, total, nbytes, align, " ".join("0x%08X-0x%08X" % r for r in runs)))
    _, jt, ro, _ = segment.read_carves(prog)
    carved = segment.carved_rodata(prog, jt, ro)
    for lo, hi in runs:
        for clo, chi, ctu in carved:
            if lo < chi and clo < hi:
                refuse("overlaps-carve", "%s [0x%08X,0x%08X) overlaps carved [0x%08X,0x%08X) %s" % (prog, lo, hi, clo, chi, ctu))
    own = [(a, b) for a, b, t in ro if t == tu]  # its `rodata` and `data` rows (segment.read_carves)
    data = [(int(r[1], 16), int(r[2], 16)) for r in rec if r[0] == "data" and r[3] == tu]
    mlo, mhi = min([a for a, _ in runs + own]), max([b for _, b in runs + own])
    layout = [x for x in unit_layout(prog, tu, mlo, mhi, align, data) if x[2] is not None]
    placement_refusals(prog, [(mlo, mhi)], tu, segment.carved_rodata(prog, jt, [r for r in ro if r[2] != tu]), blo, bhi)
    keep = [r for r in rec if not (r[0] == "rodata" and r[3] == tu)]
    place(root, prog, keep, unit, bhi, [["rodata", "0x%08X" % a, "0x%08X" % b, tu] for a, b, _ in layout])
    for a, b in runs:
        print("CARVE rodata OK %s 0x%08X 0x%08X-0x%08X %d" % (prog, func, a, b, b - a))
    if len(layout) > 1:
        print("CARVE rodata MERGED %s %s 0x%08X-0x%08X %d rows" % (prog, tu, mlo, mhi, len(layout)))


def uncarve_rodata(root, prog, func):
    """Inverse of carve_rodata for a planted control (gate.py --self-test case I): drop func's `rodata` rows and
    regenerate; the `block` row and the dropped D_ line stay (the next carve of func re-adds the same rows)."""
    fn = corpus(prog).get(func)
    rec = read_record(root, prog)
    blo, bhi, _ = rodata_block(root, prog, rec)
    runs = {"0x%08X" % a for a, b in table_runs(prog, blo, bhi, func, fn[2])} if fn else set()
    keep = [r for r in rec if not (r[0] == "rodata" and r[1] in runs)]  # by lo: a merged row carries its pad
    if len(keep) == len(rec):
        refuse("not-carved", "%s 0x%08X has no rodata row" % (prog, func))
    regenerate(root, prog, keep)


# ---- opt -----------------------------------------------------------------------------------------------------------

def anchors(lines, srcdir):
    """[(start, end, names, role)] of the function chunks of a C unit: INCLUDE_ASM lines, C definitions, and
    `#define ... #include "<body>.c" #undef ...` member blocks (names = the define targets, or the body's defs); a
    bare include of a file outside src/shared/ is a role file (L-B, layout.py): names = every function of its chunks,
    role = (its path, the names of its first chunk); else role = None."""
    out, i, text = [], 0, "\n".join(lines)
    offs = [0]
    for l in lines:
        offs.append(offs[-1] + len(l) + 1)
    while i < len(lines):
        l = lines[i]
        m = INC_RE.match(l)
        if m:
            out.append((i, i, {m.group(1)}, None))
            i += 1
            continue
        if l.startswith("#define ") or CINC_RE.match(l):
            j, names = i, set()
            while j < len(lines) and lines[j].startswith("#define "):
                names.update(lines[j].split()[2:3])
                j += 1
            m = CINC_RE.match(lines[j]) if j < len(lines) else None
            if m:
                role, target = None, os.path.normpath(os.path.join(srcdir, m.group(1)))
                if not names and "shared" not in target.split(os.sep):  # a role file: its own chunks, in order
                    with open(target) as f:
                        sub = anchors(f.read().rstrip("\n").split("\n"), os.path.dirname(target))
                    names = set().union(*(a[2] for a in sub))
                    role = (target, sub[0][2] if sub else set())
                elif not names:
                    with open(target) as f:
                        names = {d.group(1) for d in (CDEF_RE.match(x) for x in f) if d}
                k = j + 1
                while k < len(lines) and lines[k].startswith("#undef "):
                    k += 1
                out.append((i, k - 1, names, role))
                i = k
                continue
        m = CDEF_RE.match(text, offs[i]) if l[:1].isalpha() and not l.startswith("extern") else None
        if m and "{" in text[offs[i]:m.end()]:
            e = i
            while offs[e + 1] <= m.end() - 1:
                e += 1
            if not m.group(2):
                while lines[e] != "}":
                    e += 1
            out.append((i, e, {m.group(1)}, None))
            i = e + 1
            continue
        i += 1
    return out


DECL_RE = re.compile(r"(extern\s[^;{}]*|(?!static\b|typedef\b|return\b)[A-Za-z_][\w \t*]*[ \t*]\w+\s*\([^;{}=]*\))"
                     r"\s*;\s*$")  # a file-scope extern or prototype line


def member_decls(block, srcdir):
    """File-scope `extern` and prototype lines (and `#include "<x>.h"` lines, no `..`) of the .c body a member block
    (#define... #include #undef...) includes, in order, each with the block's #defines applied as cpp would (whole
    words); a line using a macro the body itself defines is skipped; [] for an INCLUDE_ASM or C-definition chunk."""
    m = next((CINC_RE.match(l) for l in block if CINC_RE.match(l)), None)
    if m is None:
        return []
    defs = [l.split()[1:3] for l in block if l.startswith("#define ") and len(l.split()) == 3]
    out, depth, own = [], 0, set()  # own: the body's own macros active at this line (a line using one is not carried)
    with open(os.path.normpath(os.path.join(srcdir, m.group(1)))) as f:
        for l in f:
            w = l.split()
            if w[:1] in (["#define"], ["#undef"]) and len(w) > 1:
                (own.add if w[0] == "#define" else own.discard)(w[1].split("(")[0])
            elif depth == 0 and re.match(r'#include "[^".]+(/[^".]+)*\.h"\s*$', l):  # the header a decl's types need
                out.append(l.rstrip())
            elif depth == 0 and DECL_RE.match(l) and not own & set(re.findall(r"\w+", l)):
                d = l.rstrip()
                for a, b in defs:
                    d = re.sub(r"\b%s\b" % re.escape(a), b, d)
                out.append(d)
            depth += l.count("{") - l.count("}")
    return out


def split_c(path, newpath, name, tu, newtu):
    with open(path) as f:
        lines = f.read().rstrip("\n").split("\n")
    an = anchors(lines, os.path.dirname(path))
    k = [i for i, a in enumerate(an) if name in a[2]]
    if not k:
        refuse("no-chunk", "%s has no INCLUDE_ASM, C definition or member block of %s" % (path, name))
    if an[k[0]][3] and name not in an[k[0]][3][1]:  # a thin unit splits at its role includes only
        refuse("role-split", "%s is inside role file %s, not its first function" % (name, an[k[0]][3][0]))
    if k[0] == 0:
        refuse("tu-start", "%s is the first chunk of %s" % (name, path))
    cut = an[k[0] - 1][1] + 1
    head = lines[:cut]
    while head and not head[-1].strip():
        head.pop()
    inside = {j for a in an[:k[0]] for j in range(a[0], a[1] + 1)}
    pre, cmt = lines[:an[0][0]], False  # the tail's preamble: the header + every non-chunk, non-comment line between
    for j in range(an[0][0], cut):  # the head's chunks (declarations, externs, #defines; T23)
        s = lines[j].strip()
        if j in inside or cmt or s.startswith("//") or s.startswith("/*"):
            cmt = (cmt or s.startswith("/*")) and "*/" not in s
            continue
        if s or (pre and pre[-1].strip()):
            pre.append(lines[j])
    while pre and not pre[-1].strip():
        pre.pop()
    carried = []  # file-scope declarations the head's member bodies made, which later bodies rely on (rock_39; T23)
    for a in an[:k[0]]:
        for d in member_decls(lines[a[0]:a[1] + 1], os.path.dirname(path)) if not a[3] else []:
            if d not in carried and d not in pre:
                carried.append(d)
    pre += [""] + carried if carried else []
    tail = lines[cut:]
    while tail and not tail[0].strip():
        tail.pop(0)
    old = "nonmatchings/%s\"" % tu
    tail = [l.replace(old, "nonmatchings/%s\"" % newtu) if INC_RE.match(l) else l for l in tail]
    for a in an[k[0]:]:  # role files moving to newtu: their INCLUDE_ASM folders name the new unit (C0070)
        if a[3]:
            with open(a[3][0]) as f:
                rl = f.read().split("\n")
            with open(a[3][0], "w") as f:
                f.write("\n".join(l.replace(old, "nonmatchings/%s\"" % newtu) if INC_RE.match(l) else l for l in rl))
    with open(path, "w") as f:
        f.write("\n".join(head) + "\n")
    with open(newpath, "w") as f:
        f.write("\n".join(pre + [""] + tail) + "\n")


def table_owner(fns, prog, lo, hi):
    """Start vram of the corpus function holding the first retail word of [lo, hi) (as table_runs), or None."""
    ws = retail_words(prog, lo, hi) if lo % 4 == 0 and hi > lo else []
    return next((v for v, (_, _, e) in fns.items() if ws and v <= ws[0][1] < e), None)


def opt_paths(root, prog, tu, newtu):
    """Every path carve_opt may write: the unit, its tail, the unit's role files, c_units, record, .mk, yaml."""
    src = os.path.join(root, "src", prog)
    out = [os.path.join(src, tu + ".c"), os.path.join(src, newtu + ".c")]
    if os.path.exists(out[0]):
        with open(out[0]) as f:
            out += [a[3][0] for a in anchors(f.read().rstrip("\n").split("\n"), src) if a[3]]
    return out + [cfg(root, p) for p in ("c_units.txt", "carve.%s.txt" % prog, "carve.%s.mk" % prog, prog + ".yaml")]


def resplit(root, prog):
    """Drop asm/<version>/<prog> and its split stamp: the next make re-splits (splat never deletes a moved function's .s; C0289)."""
    shutil.rmtree(os.path.join(root, ASM_REL, prog), ignore_errors=True)
    stamp = os.path.join(root, BUILD, "split", prog + ".stamp")
    if os.path.exists(stamp):
        os.remove(stamp)


def run_log(root, prog, cmd):
    """rc of cmd run in root, output appended to .run/carve/gate.<prog>.log."""
    os.makedirs(os.path.join(root, ".run", "carve"), exist_ok=True)
    with open(os.path.join(root, ".run", "carve", "gate.%s.log" % prog), "a") as f:
        f.write("$ " + " ".join(cmd) + "\n")
        f.flush()
        return subprocess.run(cmd, cwd=root, stdout=f, stderr=subprocess.STDOUT).returncode


def gate_build(root, prog):
    """Re-split, clean rebuild of prog, `sha1sum -c config/check.<prog>.sha`: '' when green, else the failing step."""
    resplit(root, prog)
    if run_log(root, prog, ["make", "-s", f"{BUILD}/split/%s.stamp" % prog]):
        return "split"
    out = f"{BUILD}/rock/%s.bin" % prog[5:] if prog.startswith("rock_") else f"{BUILD}/" + MAIN_EXE
    objs = [os.path.join(dp, n) for dp, _, ns in os.walk(os.path.join(root, BUILD, "src", prog)) for n in ns
            if n.endswith(".c.o")]
    for p in objs + [os.path.join(root, BUILD, prog + ".elf"), os.path.join(root, out)]:
        if os.path.exists(p):
            os.remove(p)
    if run_log(root, prog, ["make", "-s", out]):
        return "build"
    # config/check.<prog>.sha spells build/<out>: mapped to BUILD as the Makefile's CHECK does (3.3 T37)
    check = "sed 's|  build/|  %s/|' config/check.%s.sha | sha1sum -c -" % (BUILD, prog if prog.startswith("rock_") else MAIN_EXE)
    return "sha" if run_log(root, prog, ["bash", "-o", "pipefail", "-c", check]) else ""


def gate_split(root, prog):
    """Re-split prog after a restore; rc."""
    resplit(root, prog)
    return run_log(root, prog, ["make", "-s", f"{BUILD}/split/%s.stamp" % prog])


def carve_opt_gated(root, prog, tu, vram, cflags):
    """carve_opt, then the gate: a red split/build/hash restores every written file byte-exact, re-splits and refuses
    `carve-red` (the gate is the arbiter; T23)."""
    newtu = segment.hexname(vram)
    saved = {}
    for p in opt_paths(root, prog, tu, newtu):
        saved[p] = None
        if os.path.exists(p):
            with open(p, "rb") as f:
                saved[p] = f.read()
    carve_opt(root, prog, tu, vram, cflags)
    step = gate_build(root, prog)
    if not step:
        print("CARVE opt GATE OK %s %s@0x%08X" % (prog, tu, vram))
        return
    for p, b in saved.items():
        if b is None:
            if os.path.exists(p):
                os.remove(p)
        else:
            with open(p, "wb") as f:
                f.write(b)
    rc = gate_split(root, prog)
    refuse("carve-red", "%s %s@0x%08X: %s red after the carve; restored%s" % (
        prog, tu, vram, step, "" if rc == 0 else ", re-split FAILED"))


def carve_opt(root, prog, tu, vram, cflags):
    fns = corpus(prog)
    fn = fns.get(vram)
    if fn is None or fn[1] != tu:
        refuse("not-a-start", "%s 0x%08X is not a corpus function start inside TU %s" % (prog, vram, tu))
    start = dict((n, v) for v, n in text_tus(prog)).get(tu)
    if start is None:
        refuse("no-tu", "%s has no text TU %s" % (prog, tu))
    if vram == start:
        refuse("tu-start", "%s 0x%08X is the start of TU %s" % (prog, vram, tu))
    newtu = segment.hexname(vram)
    rec = read_record(root, prog)
    if tu in segment.c_units(prog):
        src = os.path.join(root, "src", prog)
        split_c(os.path.join(src, tu + ".c"), os.path.join(src, newtu + ".c"), fn[0], tu, newtu)
        with open(cfg(root, "c_units.txt"), "a") as f:
            f.write("%s %s\n" % (prog, newtu))
    for r in rec:  # a carved table whose dispatcher moves to the new TU follows it
        if r[0] == "jtbl":
            f = jtbl_rows(prog)[int(r[1], 16)][1]
            if r[2] == tu and f >= vram:
                r[2] = newtu
        elif r[0] == "rodata" and r[3] == tu:  # rodata-follow (T23): rows are in TU function order, so a suffix moves
            f = table_owner(fns, prog, int(r[1], 16), int(r[2], 16))
            if f is not None and f >= vram:
                r[3] = newtu
    regenerate(root, prog, rec + [["opt", tu, "0x%08X" % vram, newtu] + cflags.split()])
    resplit(root, prog)  # the tail's INCLUDE_ASM .s regenerate at the next make (C0289)
    print("CARVE opt OK %s %s@0x%08X" % (prog, tu, vram))


# ---- check ---------------------------------------------------------------------------------------------------------

def check(root, quiet=False):
    """Fail-closed: every record row valid against boundaries.txt + corpus, yaml block, .mk, c_units; count."""
    use_root(root)
    errs, n = [], 0
    say = (lambda s: None) if quiet else print
    progs = sorted(os.path.basename(p)[len("carve."):-len(".txt")] for p in os.listdir(cfg(root))
                   if p.startswith("carve.") and p.endswith(".txt"))
    mks = sorted(p[len("carve."):-len(".mk")] for p in os.listdir(cfg(root)) if p.startswith("carve.") and p.endswith(".mk"))
    errs += ["%s: config/us/carve.%s.mk without a record" % (p, p) for p in mks if p not in progs]
    for prog in progs:
        rec, fns, cset, rows = read_record(root, prog), corpus(prog), segment.c_units(prog), jtbl_rows(prog)
        for r in rec:
            if r[0] == "opt" and len(r) >= 4:
                fn = fns.get(int(r[2], 16))
                if fn is None or fn[1] != r[3] or r[3] != segment.hexname(int(r[2], 16)):
                    errs.append("%s opt %s %s: not a corpus function start of TU %s" % (prog, r[1], r[2], r[3]))
                elif r[1] in cset and r[3] not in cset:
                    errs.append("%s opt %s: c parent but no `%s %s` in config/c_units.txt" % (prog, r[3], prog, r[3]))
                else:
                    n += 1
                    say("CARVE opt OK %s %s@%s" % (prog, r[1], r[2]))
            elif r[0] == "jtbl" and len(r) == 3:
                row = rows.get(int(r[1], 16))
                fn = fns.get(row[1]) if row and row[1] is not None else None
                if row is None or "label-inside-scan-table" in row[3] or fn is None or fn[1] != r[2]:
                    errs.append("%s jtbl %s: row gone, no dispatcher, or dispatcher not in TU %s" % (prog, r[1], r[2]))
                else:
                    n += 1
                    say("CARVE jtbl OK %s %s" % (prog, r[1]))
            elif r[0] == "rodata" and len(r) == 4:
                lo, hi = int(r[1], 16), int(r[2], 16)
                ws = retail_words(prog, lo, hi) if lo % 4 == 0 and hi - lo >= 8 else []
                pad = 0
                while len(ws) > 2 and ws[-1][1] == 0:  # a merged row's trailing pad (< the unit's .rodata alignment)
                    ws, pad = ws[:-1], pad + 4
                f = [(v, e) for v, (_, t, e) in fns.items() if t == r[3] and ws and v <= ws[0][1] < e]
                if r[3] not in cset or not f or not all(f[0][0] <= w < f[0][1] for _, w in ws) \
                        or (pad and pad >= unit_align(prog, r[3])):
                    errs.append("%s rodata %s %s: not a c-unit TU %s table (retail words outside one function, or pad"
                                " >= alignment)" % (prog, r[1], r[2], r[3]))
                else:
                    n += 1
                    say("CARVE rodata OK %s %s-%s" % (prog, r[1], r[2]))
            elif r[0] == "data" and len(r) == 4:  # T28.c1: kinds here; contiguity with the unit's tables below
                lo, hi = int(r[1], 16), int(r[2], 16)
                if r[3] not in cset or lo % 4 or hi <= lo or not data_adjacent(prog, lo, hi, r[3], rec, fns):
                    errs.append("%s data %s %s: not a 4-aligned run of c-unit TU %s touching one of its tables" % (
                        prog, r[1], r[2], r[3]))
                else:
                    n += 1
                    say("CARVE data OK %s %s-%s" % (prog, r[1], r[2]))
            elif r[0] == "block" and len(r) == 2:
                base = segment.read_programs(segment.BOUNDARIES)[prog][0]
                tus = text_tus(prog)
                src = "src/%s/%s.c (closure)" % (prog, tus[0][1])
                hit = layout.find_asm(prog, d_line(prog, base), root)
                dl = hit is not None and hit[2] == tus[0][1]
                sym = cfg(root, "symbols.%s.txt" % prog)
                dl = dl or os.path.exists(sym) and re.search(r"(?m)^%s = 0x%08X;[ \t]*//" % (d_line(prog, base), base),
                                                              open(sym).read()) is not None
                if prog == segment.EXE["name"] or int(r[1], 16) != min(v for v in fns if v > base) or dl:
                    errs.append("%s block %s: not the first text function, or %s still in %s or attributed in %s" % (
                        prog, r[1], d_line(prog, base), src, sym))
            else:
                errs.append("%s: malformed record row %s" % (prog, " ".join(r)))
        if prog != segment.EXE["name"] and any(r[0] in ("jtbl", "rodata", "data") for r in rec) and \
                not any(r[0] == "block" for r in rec):
            errs.append("%s: rodata carves without a `block` row" % prog)
        _, jt, ro, _ = segment.read_carves(prog)
        pts = [t for _, _, t in segment.carved_rodata(prog, jt, ro)]
        errs += ["%s: TU %s rodata is not one contiguous `.rodata` piece" % (prog, t) for t in sorted(set(pts))
                 if pts.count(t) > 1]
        mk = cfg(root, "carve.%s.mk" % prog)
        if not os.path.exists(mk) or open(mk).read() != render_mk(prog, rec):
            errs.append("%s: config/us/carve.%s.mk != the record" % (prog, prog))
    allprogs = segment.read_programs(segment.BOUNDARIES)
    for prog in sorted(p for p in allprogs if os.path.exists(cfg(root, p + ".yaml"))):
        with open(cfg(root, prog + ".yaml")) as f:
            lines = f.read().split("\n")
        m = segment.marked(lines)
        want = segment.block(prog, allprogs)
        if m is None or lines[m[0]:m[1] + 1] != want:
            errs.append("%s: config/us/%s.yaml block != segment.py regeneration" % (prog, prog))
    for e in [] if quiet else errs:
        print("CARVE CHECK FAIL " + e)
    if errs:
        return 1
    say("CARVE CHECK OK %d carves" % n)
    return 0


def main(argv):
    try:
        if argv[:1] == ["--check"]:
            return check(ROOT)
        use_root(ROOT)
        if len(argv) == 3 and argv[0] == "jtbl":
            carve_jtbl(ROOT, argv[1], int(argv[2], 16))
            return 0
        if len(argv) == 3 and argv[0] == "data":
            carve_data(ROOT, argv[1], int(argv[2], 16))
            return 0
        if len(argv) in (3, 5) and argv[0] == "rodata" and (len(argv) == 3 or argv[3] == "--bytes"):
            carve_rodata(ROOT, argv[1], int(argv[2], 16), int(argv[4], 0) if len(argv) == 5 else None)
            return 0
        gate = argv[-1:] == ["--gate"]
        args = argv[:-1] if gate else argv
        if len(args) in (4, 6) and args[0] == "opt" and (len(args) == 4 or args[4] == "--cflags"):
            (carve_opt_gated if gate else carve_opt)(ROOT, args[1], args[2], int(args[3], 16),
                                                       args[5] if len(args) == 6 else "")
            return 0
    except Refuse as e:
        print(e)
        return 1
    print(__doc__.strip())
    return 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
