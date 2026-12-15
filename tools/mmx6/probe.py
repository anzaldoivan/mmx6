#!/usr/bin/env python3
"""probe.py -- compile one function's C under a compiler triple and compare it to retail (container, stdlib only).

  probe.py <func> --prog <p> --src <c> --triple <name>
      -> `<func> <triple> MATCH|FAIL <matched>/<words> words`
  probe.py --ladder [--probes config/probes.txt] [--triples config/triples.txt]
      -> one line per triple x probe, then `PIN <t> <k> of <k>` | `PIN NONE` | `PIN AMBIGUOUS <t1>,<t2>,...`;
         rc 0 only on a unique PIN (exactly one triple matching every probe, k >= 1)
  probe.py --self-test [--triples ...]
      -> known-true control (main 0x80055A04, its INCLUDE_ASM written to .run/<phase>/probe/mut/) must MATCH under
         every triple; planted names that spell no address (.run/<phase>/probe/plant/) resolve from symbols file + asm rows;
         planted mutation (.run/<phase>/probe/mut/, one unrelocated instruction -> nop) must FAIL n-1/n; ends
         `SELF-TEST OK` (rc 0) or `SELF-TEST FAIL` (rc 1)

Compiles through the product C rule (`make -s -B TRIPLE=<t> build/us/<src>.o`), serially, copying each object to
.run/<phase>/probe/<t>/<src dir, / -> _>/ (run_dir: run.sh's phase; .run/probe outside one); a stored draft drafts/<p>/<func>.c gets its TU's CFLAGS_<tu> override (draft_cflags).
Retail extent: splat glabel..endlabel (or next glabel) under asm/us/<p>/ (a body #included from src/shared/: its build/us/corpus/functions.jsonl row); bytes from the yaml
target_path at segment start + (vram - segment vram); both sides trimmed to the last `jr $ra` + delay slot (C0021).
Relocated fields of the compiled .o (.rel.text) are masked on both sides: R_MIPS_26 low 26 bits, HI16/LO16/GPREL16
low 16 bits. Firewall G12: prints counts and offsets only, never bytes, words or disassembly; scratch under .run/.
"""
import argparse
import glob
import json
import os
import re
import shutil
import struct
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import dumps  # noqa: E402  (the C rule's dry-run recipe)
from paths import BUILD, CONFIG_V, ASM  # noqa: E402  (the version axis, 3.3 T37)
import layout  # noqa: E402  (includers: a fragment's unit TU, 3.3b T4)

JR_RA = 0x03E00008
MASKS = {4: 0x03FFFFFF, 5: 0xFFFF, 6: 0xFFFF, 7: 0xFFFF}  # R_MIPS_26, HI16, LO16, GPREL16
FRAGMENT_PLANT = ("func_800EA448", "rock_15", "src/rock_15/800E9860.c", "gcc2.95.2-psx-aspsx2.86")  # a fragment of
# src/rock_15/E9860.c under the pinned triple (3.3b T4)
SELFTEST_PROG, SELFTEST_VRAM = "main", 0x80055A04  # the known-true control; its name is looked up (sym_name)


def run_dir():
    """The phase's scratch root (3.5b I98): `.run/<phase>` with <phase> the open plan's `# Phase <id>` line, as
    tools/run.sh takes it; `.run` outside an open phase (run.sh's fallback)."""
    try:
        with open("phase-ends/current/PHASE_PLAN.md") as f:
            m = re.match(r"#\s*Phase\s+([A-Za-z0-9._-]+)", f.readline())
    except OSError:
        m = None
    return f".run/{m.group(1)}" if m and m.group(1) not in (".", "..") else ".run"


PROBE_DIR = os.path.join(run_dir(), "probe")
MUT_DIR = os.path.join(PROBE_DIR, "mut")
PLANT_DIR = os.path.join(PROBE_DIR, "plant")  # self-test: a planted tree whose symbols are not spelled with their address
CORPUS = f"{BUILD}/corpus/functions.jsonl"
SYMBOLS = CONFIG_V + "/symbols.{}.txt"
SYM_RE = re.compile(r"^\s*(\w+)\s*=\s*0x([0-9A-Fa-f]+)\s*;(.*)$")
LABEL_RE = re.compile(r"^\s*([gjda])label\s+(\S+)\s*$")
ROW_RE = re.compile(r"^\s*/\*\s+(?:[0-9A-Fa-f]+\s+)?([0-9A-Fa-f]{8})\s")  # spimdisasm `/* [off] vram [word] */`
INSN_RE = re.compile(r"/\*\s+[0-9A-Fa-f]+\s+([0-9A-Fa-f]{8})\s+[0-9A-Fa-f]{8}\s+\*/\s+(\S+)(.*)")
MUT_OPS = ("addu", "subu", "and", "or", "xor", "nor", "slt", "sltu")  # one-word R-type, never relocated


def symbols(prog, root="."):
    """[(name, vram, type or None)] of config/us/symbols.<prog>.txt (`name = 0xADDR; // type:func size:0x14`)."""
    path = os.path.join(root, SYMBOLS.format(prog))
    rows = []
    if os.path.isfile(path):
        with open(path) as f:
            for line in f:
                m = SYM_RE.match(line)
                if m:
                    t = re.search(r"\btype:(\w+)", m.group(3))
                    rows.append((m.group(1), int(m.group(2), 16), t.group(1) if t else None))
    return rows


_SYMTAB = {}


def symtab(prog, root="."):
    """(name -> vram, function vram -> name, data vram -> name) of prog from config/us/symbols.<prog>.txt and the
    build/us/corpus/functions.jsonl rows (the corpus names a function as the build does now). A name's spelling is never
    read as an address: a symbol is resolved by these tables or not at all."""
    key = (os.path.abspath(root), prog)
    if key not in _SYMTAB:
        n2v, fv, dv = {}, {}, {}
        for n, v, t in symbols(prog, root):
            n2v.setdefault(n, v)
            (fv if t == "func" else dv).setdefault(v, n)
        path = os.path.join(root, CORPUS)
        if os.path.isfile(path):
            with open(path) as f:
                for line in f:
                    r = json.loads(line)
                    if r["prog"] == prog:
                        v = int(r["vram"], 16)
                        n2v[r["name"]] = v
                        fv[v] = r["name"]
        _SYMTAB[key] = (n2v, fv, dv)
    return _SYMTAB[key]


def sym_vram(prog, name, root="."):
    """vram of prog's symbol `name` (symbols file or corpus), else None."""
    return symtab(prog, root)[0].get(name)


def sym_name(prog, vram, prefix="func", root="."):
    """prog's current name of the function (prefix func) or datum (prefix D) at vram; splat's default
    <prefix>_<VRAM> (address -> name) when no table names it."""
    return symtab(prog, root)[1 if prefix == "func" else 2].get(vram, f"{prefix}_{vram:08X}")


def plant_lookup(tool, prog, vram, prefix="func"):
    """Self-test plant: a scratch symbols file naming (prog, vram) `alpha_helper`, a name that spells no address;
    True iff both lookups read the table and the splat-default spelling resolves to nothing."""
    root = os.path.join(run_dir(), tool, "lookup-plant")
    shutil.rmtree(root, ignore_errors=True)
    os.makedirs(os.path.join(root, CONFIG_V))
    with open(os.path.join(root, SYMBOLS.format(prog)), "w") as f:
        f.write(f"// basis: planted\nalpha_helper = 0x{vram:08X}; // type:{'func' if prefix == 'func' else 'data'}\n")
    got = (sym_name(prog, vram, prefix, root), sym_vram(prog, "alpha_helper", root),
           sym_vram(prog, f"{prefix}_{vram:08X}", root))
    _SYMTAB.pop((os.path.abspath(root), prog), None)
    shutil.rmtree(root, ignore_errors=True)
    ok = got == ("alpha_helper", vram, None)
    print(f"{tool} self-test {'ok' if ok else 'FAIL'}: planted non-address name {prog} 0x{vram:08X} -> {got}")
    return ok


def asm_labels(text):
    """[(kind g|j|d|a, name, vram)] of a split .s text's label lines: vram is the first row after the label, never
    the label's spelling."""
    out, pend = [], []
    for line in text.splitlines():
        m = LABEL_RE.match(line)
        if m:
            pend.append((m.group(1), m.group(2)))
            continue
        r = ROW_RE.match(line) if pend else None
        if r:
            out += [(k, n, int(r.group(1), 16)) for k, n in pend]
            pend = []
    return out


def read_rows(path):
    rows = []
    with open(path) as f:
        for line in f:
            line = line.split("#", 1)[0].strip()
            if line:
                rows.append(line)
    return rows


def triple_names(path):
    return [r.split("|", 1)[0].strip() for r in read_rows(path)]


def trim(words):
    """Cut after the last `jr $ra` + its delay slot (C0021); unchanged when there is none."""
    for i in range(len(words) - 1, -1, -1):
        if words[i] == JR_RA:
            return words[: min(i + 2, len(words))]
    return words


# ---- retail side -------------------------------------------------------------------------------------------------

def yaml_layout(prog):
    """(target_path, segment start, segment vram) of config/us/<prog>.yaml (first dict-style code segment)."""
    target = start = vram = None
    in_segments = False
    with open(f"{CONFIG_V}/{prog}.yaml") as f:
        for line in f:
            m = re.match(r"\s+target_path:\s*(\S+)", line)
            if m and target is None:
                target = m.group(1)
            if line.startswith("segments:"):
                in_segments = True
            if not in_segments:
                continue
            m = re.match(r"\s+(?:- )?(start|vram):\s*(0x[0-9A-Fa-f]+|\d+)\s*$", line)
            if m:
                v = int(m.group(2), 0)
                if m.group(1) == "start" and start is None:
                    start = v
                elif m.group(1) == "vram" and vram is None and start is not None:
                    vram = v
            if start is not None and vram is not None:
                break
    if target is None or start is None or vram is None:
        sys.exit(f"probe: cannot read target_path/segment start/vram from {CONFIG_V}/{prog}.yaml")
    return target, start, vram


def find_extent(prog, func, root="."):
    """(first vram, word count) of func's glabel..endlabel in asm/us/<prog>/ (paths under root: the self-test's plant)."""
    asm = os.path.join(root, f"{ASM}/{prog}")
    if not os.path.isdir(asm):
        subprocess.run(["make", "-s", f"{BUILD}/split/{prog}.stamp"], check=True, stdout=subprocess.DEVNULL)
    tag = f"glabel {func}"
    starts = set()  # every glabel's first-row vram: bounds a function banked as C (no .s, T8)
    for d, dirs, files in sorted(os.walk(asm)):
        dirs.sort()
        for name in sorted(files):
            if not name.endswith(".s"):
                continue
            with open(os.path.join(d, name), errors="replace") as f:
                text = f.read()
            starts.update(v for k, _, v in asm_labels(text) if k == "g")
            if tag not in text:
                continue
            vrams, inside = [], False
            for line in text.splitlines():
                s = line.strip()
                if not inside:
                    inside = s == tag
                    continue
                if s.startswith("glabel ") or s == f"endlabel {func}":
                    break
                m = INSN_RE.search(line)
                if m:
                    vrams.append(int(m.group(1), 16))
            if vrams:
                return vrams[0], len(vrams)
    # Banked as C: the linked build's corpus row is the exact extent (2.6 T15: the neighbour scan overran
    # one-function member files); also the only source for a body reached through an #include (src/shared, T5).
    if os.path.isfile(os.path.join(root, CORPUS)):
        with open(os.path.join(root, CORPUS)) as f:
            for line in f:
                r = json.loads(line)
                if r["prog"] == prog and r["name"] == func:
                    lo = int(r["vram"], 16)
                    return lo, (int(r["end"], 16) - lo) // 4
    # No corpus row, banked as C in src/<prog>/ (splat writes no .s): [func's vram, next function start);
    # retail_words trims (C0021). Every name's vram comes from the symbols file / corpus (sym_vram), never from its
    # spelling; every known function start (symbols file + corpus) is a possible end.
    lo = sym_vram(prog, func, root)
    if lo is not None:
        starts.update(symtab(prog, root)[1])
        for d, dirs, files in os.walk(os.path.join(root, f"src/{prog}")):
            for name in files:
                if name.endswith(".c"):
                    with open(os.path.join(d, name), errors="replace") as f:
                        src = f.read()
                    # Definition only: an L-B role file can carry a prototype of func (2.4 T15).
                    if not re.search(rf"^\w[^;(]*\b{re.escape(func)}\([^;]*?\)\s*\{{", src, re.M):
                        continue
                    names = re.findall(r"^\w[^;(]*\b(\w+)\(", src, re.M)
                    names += re.findall(r"^INCLUDE_ASM\([^,]*, *(\w+)\)", src, re.M)
                    names += re.findall(r'^#include "[^"]*/(\w+)\.c"', src, re.M)
                    starts.update(v for v in (sym_vram(prog, n, root) for n in names) if v is not None)
                    hi = min((a for a in starts if a > lo), default=None)
                    if hi is not None:
                        return lo, (hi - lo) // 4
    sys.exit(f"probe: {func} not found under {asm}/ (a C body's vram needs {CONFIG_V}/symbols.{prog}.txt or {CORPUS})")


def retail_words(prog, func):
    target, seg_start, seg_vram = yaml_layout(prog)
    vram, n = find_extent(prog, func)
    off = seg_start + vram - seg_vram
    with open(target, "rb") as f:
        f.seek(off)
        data = f.read(4 * n)
    if len(data) != 4 * n:
        sys.exit(f"probe: {target} short read at 0x{off:X}")
    return trim(list(struct.unpack(f"<{n}I", data)))


# ---- compiled side -----------------------------------------------------------------------------------------------

def elf_function(path, func):
    """(words, {word index: mask}) of func in an ELF32 LE relocatable object."""
    with open(path, "rb") as f:
        elf = f.read()
    if elf[:4] != b"\x7fELF" or elf[4] != 1 or elf[5] != 1:
        sys.exit(f"probe: {path} is not ELF32 LE")
    e_shoff, = struct.unpack_from("<I", elf, 0x20)
    e_shentsize, e_shnum = struct.unpack_from("<HH", elf, 0x2E)
    secs = [struct.unpack_from("<10I", elf, e_shoff + i * e_shentsize) for i in range(e_shnum)]
    # (name, type, flags, addr, offset, size, link, info, align, entsize)
    symtab = next((i for i, s in enumerate(secs) if s[1] == 2), None)
    if symtab is None:
        sys.exit(f"probe: {path} has no .symtab")
    st = secs[symtab]
    strtab = secs[st[6]]

    def name_at(off):
        b = strtab[4] + off
        return elf[b : elf.index(b"\0", b)].decode()

    syms = []
    for k in range(st[5] // 16):
        st_name, st_value, st_size, st_info, _, st_shndx = struct.unpack_from("<IIIBBH", elf, st[4] + 16 * k)
        syms.append((name_at(st_name), st_value, st_size, st_info, st_shndx))
    hit = next((s for s in syms if s[0] == func and s[4] not in (0, 0xFFF1, 0xFFF2) and s[4] < 0xFF00), None)
    if hit is None:
        sys.exit(f"probe: {func} not defined in {path}")
    _, value, size, _, shndx = hit
    text = secs[shndx]
    if size == 0:
        later = [s[1] for s in syms if s[4] == shndx and s[1] > value and ((s[3] & 0xF) == 2 or (s[3] >> 4) != 0)]
        size = (min(later) if later else text[5]) - value
    n = size // 4
    words = list(struct.unpack_from(f"<{n}I", elf, text[4] + value))
    masks = {}
    for s in secs:
        if s[1] == 9 and s[7] == shndx:  # SHT_REL against the function's section
            for k in range(s[5] // 8):
                r_offset, r_info = struct.unpack_from("<II", elf, s[4] + 8 * k)
                m = MASKS.get(r_info & 0xFF)
                if m and value <= r_offset < value + size:
                    masks[(r_offset - value) // 4] = masks.get((r_offset - value) // 4, 0) | m
    return trim(words), masks


def draft_cflags(src, triple=None):
    """A stored draft drafts/<prog>/<func>.c compiles under its function's TU flags: the cc1 args of the C rule's
    dry-run recipe for src/<prog>/<tu>.c (tu = the asm/us/<prog>/nonmatchings/<tu>/ holding <func>.s), so a CFLAGS_<tu>
    override (config/us/carve.<prog>.mk) carries over; None outside drafts/ or when <func> is in no C TU. Never re-typed."""
    m = re.search(r"(?:^|/)drafts/([^/]+)/([A-Za-z_]\w*)\.c$", src)
    if not m:
        return None
    prog, func = m.groups()
    find_extent(prog, func)  # splits the program first when asm/ is missing
    hits = sorted(glob.glob(f"{ASM}/{prog}/nonmatchings/*/**/{func}.s", recursive=True))
    tu_c = f"src/{prog}/{hits[0].split('/')[3]}.c" if hits else None
    if not tu_c or not os.path.isfile(tu_c):
        return None
    return dumps.recipe(tu_c, [f"TRIPLE={triple}"] if triple else [])[1][1:]


def compile_log(src, triple):
    """compile_obj's log of src under triple: PROBE_DIR/<triple>/<src dir, / -> _>/<src name>.log (bank.py reads it)."""
    outdir = os.path.join(PROBE_DIR, triple, os.path.dirname(src).replace("/", "_").lstrip(".") or "_")  # keyed by
    # the source dir (holds the program): same-named functions of two programs never share a scratch path
    return os.path.join(outdir, os.path.basename(src) + ".log")


def compile_obj(src, triple):
    obj = f"{BUILD}/{src}.o"
    log = compile_log(src, triple)
    outdir = os.path.dirname(log)
    os.makedirs(outdir, exist_ok=True)
    cflags = draft_cflags(src, triple)
    over = [f"CFLAGS_{os.path.basename(src)[:-2]}={' '.join(cflags)}"] if cflags else []
    with open(log, "w") as lf:
        rc = subprocess.run(["make", "-s", "-B", f"TRIPLE={triple}", obj] + over, stdout=lf,
                            stderr=subprocess.STDOUT).returncode
    if rc != 0:
        print(f"probe: compile failed under {triple} (rc {rc}), log {log}", file=sys.stderr)
        return None
    dst = os.path.join(outdir, os.path.basename(obj))
    shutil.copyfile(obj, dst)
    return dst


def unit_tu(src, prog):
    """The unit TU of prog whose #include closure reaches src when src is a layout fragment (not itself a unit TU),
    else None: a fragment does not compile alone (no common.h), its unit does (3.3b T4)."""
    rel = os.path.normpath(src)
    hits = layout.includers().get(rel, [])
    if not hits or any(layout.Tree(layout.ROOT).unit_rel(p, tu) == rel for p, tu in hits):
        return None
    return next((f"src/{p}/{tu}.c" for p, tu in hits if p == prog), None)


def probe(func, prog, src, triple):
    """(match, matched, retail word count); prints the result line. A layout fragment compiles as its unit TU."""
    ret = retail_words(prog, func)
    via = unit_tu(src, prog)
    obj = compile_obj(via or src, triple)
    if obj is None:
        matched, ok = 0, False
    else:
        ours, masks = elf_function(obj, func)
        matched = 0
        for i in range(min(len(ret), len(ours))):
            keep = ~masks.get(i, 0) & 0xFFFFFFFF
            matched += (ret[i] & keep) == (ours[i] & keep)
        ok = len(ours) == len(ret) and matched == len(ret)
    print(f"{func} {triple} {'MATCH' if ok else 'FAIL'} {matched}/{len(ret)} words" + (f" (via {via})" if via else ""),
          flush=True)
    return ok, matched, len(ret)


# ---- modes -------------------------------------------------------------------------------------------------------

def ladder(probes_path, triples_path):
    probes = [r.split() for r in read_rows(probes_path)]
    triples = triple_names(triples_path)
    k = len(probes)
    full = []
    for t in triples:
        good = 0
        for p in probes:
            good += probe(p[0], p[1], p[2], t)[0]
        if k and good == k:
            full.append(t)
    if len(full) == 1:
        print(f"PIN {full[0]} {k} of {k}")
        return 0
    print("PIN NONE" if not full else "PIN AMBIGUOUS " + ",".join(full))
    return 1


def control(prog, vram):
    """(name, .s path, control .c path) of the known-true control at (prog, vram): its current name looked up, its
    INCLUDE_ASM written to MUT_DIR."""
    func = sym_name(prog, vram)
    paths = [os.path.join(d, func + ".s") for d, _, fs in sorted(os.walk(f"{ASM}/{prog}/nonmatchings")) if func + ".s" in fs]
    if len(paths) != 1:
        sys.exit(f"probe: control {func} has {len(paths)} .s files under {ASM}/{prog}/nonmatchings")
    os.makedirs(MUT_DIR, exist_ok=True)
    src = os.path.join(MUT_DIR, "selftest_ctl.c")
    with open(src, "w") as f:
        f.write(f'#include "common.h"\n\nINCLUDE_ASM("{os.path.relpath(os.path.dirname(paths[0]), ASM)}", {func});\n')
    return func, paths[0], src


def make_mutation(func, asm):
    """Copy the control .s with the first one-word R-type instruction -> nop; returns the .c path."""
    os.makedirs(MUT_DIR, exist_ok=True)
    with open(asm) as f:
        lines = f.read().split("\n")
    for i, line in enumerate(lines):
        m = INSN_RE.search(line)
        if m and m.group(2) in MUT_OPS and "%" not in m.group(3):
            lines[i] = line[: m.start(2)] + "nop"
            break
    else:
        sys.exit("probe: no mutable instruction in the control")
    with open(os.path.join(MUT_DIR, func + ".s"), "w") as f:
        f.write("\n".join(lines))
    src = os.path.join(MUT_DIR, "selftest_mut.c")
    with open(src, "w") as f:
        f.write(f'#include "common.h"\n\nINCLUDE_ASM("{MUT_DIR}", {func});\n')
    return src


def plant_names():
    """Planted tree: two functions whose names spell no address resolve from its symbols file and asm rows only."""
    shutil.rmtree(PLANT_DIR, ignore_errors=True)
    files = {CONFIG_V + "/symbols.P.txt": "// basis: planted\nbeta_helper = 0x80001000; // type:func size:0x8\n"
                                     "// basis: planted\nalpha_helper = 0x80001008; // type:func size:0x8\n",
             f"{ASM}/P/nonmatchings/T/alpha_helper.s": "glabel alpha_helper\n    /* 1008 80001008 03E00008 */  jr $ra\n"
                                                    "    /* 100C 8000100C 00000000 */   nop\nendlabel alpha_helper\n",
             "src/P/T.c": 'void beta_helper(void) {\n}\n\nINCLUDE_ASM("P/nonmatchings/T", alpha_helper);\n'}
    for rel, text in files.items():
        os.makedirs(os.path.dirname(os.path.join(PLANT_DIR, rel)), exist_ok=True)
        with open(os.path.join(PLANT_DIR, rel), "w") as f:
            f.write(text)
    got = (sym_vram("P", "alpha_helper", PLANT_DIR), sym_name("P", 0x80001000, root=PLANT_DIR),
           find_extent("P", "alpha_helper", PLANT_DIR), find_extent("P", "beta_helper", PLANT_DIR),
           asm_labels(files[f"{ASM}/P/nonmatchings/T/alpha_helper.s"]))
    ok = got == (0x80001008, "beta_helper", (0x80001008, 2), (0x80001000, 2), [("g", "alpha_helper", 0x80001008)])
    print(f"planted non-address names {'ok' if ok else 'FAIL'}: {got}")
    shutil.rmtree(PLANT_DIR, ignore_errors=True)
    return ok


def self_test(triples_path):
    triples = triple_names(triples_path)
    find_extent(SELFTEST_PROG, sym_name(SELFTEST_PROG, SELFTEST_VRAM))  # splits the program first when asm/ is missing
    func, asm, ctl = control(SELFTEST_PROG, SELFTEST_VRAM)
    mut = make_mutation(func, asm)
    ok = bool(triples) and plant_names()
    for t in triples:
        ok &= probe(func, SELFTEST_PROG, ctl, t)[0]
    for t in triples:
        match, matched, n = probe(func, SELFTEST_PROG, mut, t)
        ok &= (not match) and matched == n - 1
    ok &= probe(*FRAGMENT_PLANT)[0]  # a planted fragment: alone it fails to parse (0/35); via its unit TU it matches
    print("SELF-TEST OK" if ok else "SELF-TEST FAIL")
    return 0 if ok else 1


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n", 1)[0])
    ap.add_argument("func", nargs="?")
    ap.add_argument("--prog")
    ap.add_argument("--src")
    ap.add_argument("--triple")
    ap.add_argument("--ladder", action="store_true")
    ap.add_argument("--self-test", action="store_true")
    ap.add_argument("--probes", default="config/probes.txt")
    ap.add_argument("--triples", default="config/triples.txt")
    a = ap.parse_args()
    if a.self_test:
        return self_test(a.triples)
    if a.ladder:
        return ladder(a.probes, a.triples)
    if not (a.func and a.prog and a.src and a.triple):
        ap.error("need <func> --prog --src --triple, or --ladder, or --self-test")
    return 0 if probe(a.func, a.prog, a.src, a.triple)[0] else 1


if __name__ == "__main__":
    sys.exit(main())
