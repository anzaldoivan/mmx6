#!/usr/bin/env python3
"""optscan.py -- per-function codegen census over the splat asm of every program (container, stdlib only).

  optscan.py --prog <p>
  optscan.py --all            (programs = config/us/*.yaml stems, sorted)
      -> per function:  `<prog> <func> 0x<vram> <n>w <O0|O2> fp=<0|1> nopld=<a>/<b> gprel=<k> div=<expand>/<bare>`
         per program:   `<prog> functions <n> O0 <a> O2 <b> gprel <g> div-expand <d> div-bare <e> fp-only <f>
                        unsplit <u> dropped <w>w` (g, d, e = functions having >= 1; u, w: data-only fallback), then
                        `RUN <prog> <O0|O2> 0x<first>-0x<last> <k> functions <firstTU>..<lastTU>` per maximal
                        same-class run in vram order (first = first function's start vram, last = last function's
                        last instruction vram; TU = nonmatchings/<TU>/ dir, else the .s file stem)
         coverage (G28): N(p) = rows of build/us/corpus/functions.jsonl (corpus.py --all) with state asm|include_asm;
                        a .s for a function the corpus marks C (splat ignores #if, C0637) is skipped, not counted;
                        each n != N printed `optscan: <p> scanned <n> of <N>`
         last line:     `SCANNED <n> of <N> functions in <m> of <P> programs` (m = programs with n = N, P = programs
                        asked); rc 1 if the corpus file is absent, a program is missing from it, any n != N (incl.
                        n = 0 with N > 0), or a program has no asm/us/<p>/ after `make -s build/us/split/<p>.stamp`;
                        n = 0 with N = 0 prints `optscan: <p> fully C (0 asm functions)` and counts in m (rc unchanged)
  optscan.py --self-test
      -> two synthetic functions (encoder helpers, no literal words) written as splat .s under
         .run/optscan/selftest/ and scanned by the same parser; planted -O0 must be O0 gprel=1 div=1/0, planted
         -O2 must be O2 div=0/1; the same two plus one trailing word as one data-only dlabel .s must carve into
         2 functions (O0, O2, first named by its dlabel) and 1 dropped word; `SELF-TEST OK` or `SELF-TEST FAIL`;
         planted narrowing: the same coverage over .run/optscan/selftest/narrow/ (symlinks to every real asm/us/<p> but
         one, no make) must be refused naming that program; planted coverage under .../cover/: FULLC (empty, N 0)
         accepted and counted, EMPTYN (empty, N 3), NOROOT (no dir), NOCORPUS (not in corpus) refused, CSKIP (one asm
         .s + one corpus-C .s, N 1) accepted as 1 of 1; last line `OPTSCAN CONTROL OK` (rc 0) or
         `OPTSCAN CONTROL FAIL` (rc 1)

Functions: `glabel <f>` .. `endlabel <f>` or the next glabel, under asm/us/<p>/ (incl. nonmatchings/); words from the
splat comment `/* <off> <vram> <word> */` (word printed in file byte order, i.e. little-endian bytes); deduped by vram, sorted by vram; nothing trimmed.
Data-only fallback (C0021; a program with 0 glabel functions, e.g. text split as one dlabel `.word` block): the
words of every dlabel block inside `.section .text` (same comment parse, deduped, sorted by vram) are carved into
chunks; a chunk ends at `jr $ra` plus its delay slot, the next starts right after; trailing words with no `jr $ra`
are dropped (counted in `dropped`). Each chunk is a function named by the dlabel starting exactly there, else
`anon_<vram>`; its line ends ` unsplit`.
Classification decodes words (opcode/rs/rt/rd/funct), never mnemonic text:
  fp       `addu|or $fp,$sp,$zero` (rs=29 rt=0 rd=30) within the first 8 instructions
  nopld    a/b: b = loads (lb lh lwl lw lbu lhu lwr lwc2), a = loads immediately followed by word 0
  gprel    count of load/store/addiu with rs=28
  div      expand = div/divu followed within 4 instructions by `break 7`; bare = div/divu without it
  O0       fp and (b < 2 or a/b >= 0.5)
  O2       no -O0 tell (anything not O0)
  fp-only  fp tell without O0 (counted inside O2)
Firewall G12: prints names, addresses and counts only, never instruction words, bytes or disassembly; scratch
under .run/.
"""
import argparse
import json
import os
import re
import shutil
import subprocess
import sys
from paths import BUILD, CONFIG_V, ASM  # noqa: E402  (the version axis, 3.3 T37)

INSN_RE = re.compile(r"/\*\s+[0-9A-Fa-f]+\s+([0-9A-Fa-f]{8})\s+([0-9A-Fa-f]{8})\s+\*/")
LOAD_OPS = {0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x32}
STORE_OPS = {0x28, 0x29, 0x2A, 0x2B, 0x2E, 0x3A}
ADDIU = 0x09
F_ADDU, F_OR, F_DIV, F_DIVU, F_BREAK = 0x21, 0x25, 0x1A, 0x1B, 0x0D
SELFTEST_DIR = ".run/optscan/selftest"
CORPUS = f"{BUILD}/corpus/functions.jsonl"


# ---- encoders (self-test) ------------------------------------------------------------------------------------------

def r_type(rs, rt, rd, shamt, funct):
    return (rs << 21) | (rt << 16) | (rd << 11) | (shamt << 6) | funct


def i_type(op, rs, rt, imm):
    return (op << 26) | (rs << 21) | (rt << 16) | (imm & 0xFFFF)


def break_code(code):
    return (code << 16) | F_BREAK


# ---- parse ---------------------------------------------------------------------------------------------------------

def parse_dir(root):
    """{vram: (name, tu, [words])} of every glabel function under root."""
    funcs = {}
    for d, dirs, files in sorted(os.walk(root)):
        dirs.sort()
        for fname in sorted(files):
            if not fname.endswith(".s"):
                continue
            path = os.path.join(d, fname)
            rel = os.path.relpath(path, root).split(os.sep)
            tu = rel[rel.index("nonmatchings") + 1] if "nonmatchings" in rel[:-1] else fname[:-2]
            cur, rows = None, []

            def close():
                if cur is not None and rows:
                    v = rows[0][0]
                    if v not in funcs:
                        funcs[v] = (cur, tu, [w for _, w in sorted(rows)])

            with open(path, errors="replace") as f:
                for line in f:
                    s = line.strip()
                    if s.startswith("glabel "):
                        close()
                        cur, rows = s.split()[1], []
                        continue
                    if cur is None:
                        continue
                    if s == f"endlabel {cur}":
                        close()
                        cur, rows = None, []
                        continue
                    m = INSN_RE.search(line)
                    if m:
                        rows.append((int(m.group(1), 16), int.from_bytes(bytes.fromhex(m.group(2)), "little")))
            close()
    return funcs


def is_jr_ra(w):
    return w >> 26 == 0 and w & 63 == 0x08 and (w >> 21) & 31 == 31


def carve_dir(root):
    """Data-only fallback: ({vram: (name, tu, [words])}, dropped words) carved from the dlabel blocks under root."""
    rows, labels = {}, {}
    for d, dirs, files in sorted(os.walk(root)):
        dirs.sort()
        for fname in sorted(files):
            if not fname.endswith(".s"):
                continue
            path = os.path.join(d, fname)
            rel = os.path.relpath(path, root).split(os.sep)
            tu = rel[rel.index("nonmatchings") + 1] if "nonmatchings" in rel[:-1] else fname[:-2]
            text, cur, pending = False, None, None
            with open(path, errors="replace") as f:
                for line in f:
                    s = line.strip()
                    if s.startswith(".section") or s in (".text", ".data", ".rodata", ".bss"):
                        text, cur = s.split(",")[0].split()[-1] == ".text", None
                        continue
                    if s.startswith("dlabel "):
                        cur = pending = s.split()[1] if text else None
                        continue
                    if s.startswith("enddlabel "):
                        cur = None
                        continue
                    if cur is None:
                        continue
                    m = INSN_RE.search(line)
                    if m:
                        v = int(m.group(1), 16)
                        if v not in rows:
                            rows[v] = (int.from_bytes(bytes.fromhex(m.group(2)), "little"), tu)
                        if pending:
                            labels.setdefault(v, pending)
                            pending = None
    funcs, start = {}, None
    vs = sorted(rows)
    i = 0
    while i < len(vs):
        if start is None:
            start = i
        if is_jr_ra(rows[vs[i]][0]) and i + 1 < len(vs):
            v = vs[start]
            funcs[v] = (labels.get(v) or f"anon_{v:08X}", rows[v][1], [rows[u][0] for u in vs[start:i + 2]])
            start, i = None, i + 2
            continue
        i += 1
    return funcs, (len(vs) - start if start is not None else 0)


# ---- classify ------------------------------------------------------------------------------------------------------

def classify(words):
    op = [w >> 26 for w in words]
    rs = [(w >> 21) & 31 for w in words]
    rt = [(w >> 16) & 31 for w in words]
    rd = [(w >> 11) & 31 for w in words]
    fn = [w & 63 for w in words]
    n = len(words)
    fp = any(op[i] == 0 and fn[i] in (F_ADDU, F_OR) and rs[i] == 29 and rt[i] == 0 and rd[i] == 30
             for i in range(min(8, n)))
    loads = [i for i in range(n) if op[i] in LOAD_OPS]
    b = len(loads)
    a = sum(1 for i in loads if i + 1 < n and words[i + 1] == 0)
    gprel = sum(1 for i in range(n) if (op[i] in LOAD_OPS or op[i] in STORE_OPS or op[i] == ADDIU) and rs[i] == 28)
    expand = bare = 0
    for i in range(n):
        if op[i] == 0 and fn[i] in (F_DIV, F_DIVU):
            if any(words[j] & 0xFC00003F == F_BREAK and ((words[j] >> 6) & 0xFFFFF) in (7 << 10, 7)
                   for j in range(i + 1, min(i + 5, n))):
                expand += 1
            else:
                bare += 1
    o0 = fp and (b < 2 or a / b >= 0.5)
    return {"cls": "O0" if o0 else "O2", "fp": int(fp), "a": a, "b": b, "gprel": gprel,
            "expand": expand, "bare": bare, "fponly": fp and not o0}


def scan(prog, root, out, skip=()):
    """Print function, summary and RUN lines; return the function count (vrams in skip, corpus-C, left out)."""
    funcs, dropped, unsplit = parse_dir(root), 0, False
    if not funcs:
        (funcs, dropped), unsplit = carve_dir(root), True
    funcs = {v: f for v, f in funcs.items() if v not in skip}
    recs = []
    for v in sorted(funcs):
        name, tu, words = funcs[v]
        c = classify(words)
        recs.append((v, name, tu, len(words), c))
        out(f"{prog} {name} 0x{v:08X} {len(words)}w {c['cls']} fp={c['fp']} nopld={c['a']}/{c['b']} "
            f"gprel={c['gprel']} div={c['expand']}/{c['bare']}" + (" unsplit" if unsplit else ""))
    cs = [r[4] for r in recs]
    o0 = sum(1 for c in cs if c["cls"] == "O0")
    out(f"{prog} functions {len(recs)} O0 {o0} O2 {len(recs) - o0} gprel {sum(1 for c in cs if c['gprel'])} "
        f"div-expand {sum(1 for c in cs if c['expand'])} div-bare {sum(1 for c in cs if c['bare'])} "
        f"fp-only {sum(1 for c in cs if c['fponly'])} unsplit {len(recs) if unsplit else 0} dropped {dropped}w")
    i = 0
    while i < len(recs):
        j = i
        while j + 1 < len(recs) and recs[j + 1][4]["cls"] == recs[i][4]["cls"]:
            j += 1
        last = recs[j][0] + 4 * (recs[j][3] - 1)
        out(f"RUN {prog} {recs[i][4]['cls']} 0x{recs[i][0]:08X}-0x{last:08X} {j - i + 1} functions "
            f"{recs[i][2]}..{recs[j][2]}")
        i = j + 1
    return len(recs)


def corpus_counts(path=CORPUS):
    """{prog: N} = rows of the function corpus with state asm|include_asm; None if the corpus file is absent."""
    if not os.path.isfile(path):
        return None
    counts = {}
    with open(path) as f:
        for line in f:
            if line.strip():
                r = json.loads(line)
                counts.setdefault(r["prog"], 0)
                if r["state"] in ("asm", "include_asm"):
                    counts[r["prog"]] += 1
    return counts


def corpus_c(path=CORPUS):
    """{prog: {vram}} of the corpus rows that are C (state not asm|include_asm); {} if the corpus file is absent."""
    cf = {}
    if os.path.isfile(path):
        with open(path) as f:
            for line in f:
                if line.strip():
                    r = json.loads(line)
                    if r["state"] not in ("asm", "include_asm"):
                        cf.setdefault(r["prog"], set()).add(int(r["vram"], 16))
    return cf


def coverage(base, progs, expected, out, make=True, cfuncs=None):
    """Scan base/<p> for every p; return (rc, lines) where lines name each n != N and end with the SCANNED line.
    A .s whose function the corpus marks C (cfuncs[p], C0637: splat ignores #if) is skipped, never counted."""
    lines, total, want, m, rc = [], 0, 0, 0, 0
    for p in progs:
        root = os.path.join(base, p)
        if make and not os.path.isdir(root):
            subprocess.run(["make", "-s", f"{BUILD}/split/{p}.stamp"], check=False, stdout=subprocess.DEVNULL)
        n = scan(p, root, out, (cfuncs or {}).get(p, ())) if os.path.isdir(root) else 0
        if not os.path.isdir(root):
            lines.append(f"optscan: no {root}/")
            rc = 1
        if p not in expected:
            lines.append(f"optscan: {p} missing from {CORPUS} (run corpus.py --all)")
            rc = 1
        elif n != expected[p]:
            lines.append(f"optscan: {p} scanned {n} of {expected[p]}")
            rc = 1
        elif os.path.isdir(root):                     # a missing root is refused above, never counted in m
            if n == 0:
                lines.append(f"optscan: {p} fully C (0 asm functions)")
            m += 1
        total += n
        want += expected.get(p, 0)
    lines.append(f"SCANNED {total} of {want} functions in {m} of {len(progs)} programs")
    return rc, lines


# ---- self-test -----------------------------------------------------------------------------------------------------

def self_test():
    nop = 0
    o0 = [
        i_type(ADDIU, 29, 29, -24),           # addiu sp,sp,-24
        i_type(0x2B, 29, 30, 16),             # sw fp,16(sp)
        r_type(29, 0, 30, 0, F_ADDU),         # addu fp,sp,zero
        i_type(0x23, 30, 2, 0), nop,          # lw v0,0(fp); nop
        i_type(0x23, 30, 3, 4), nop,          # lw v1,4(fp); nop
        i_type(0x23, 28, 4, 0x10), nop,       # lw a0,%gp_rel(x)(gp); nop
        r_type(2, 3, 0, 0, F_DIV),            # div v0,v1
        i_type(0x05, 3, 0, 2), nop,           # bnez v1,+2; nop
        break_code(7),                        # break 7
        r_type(31, 0, 0, 0, 0x08), nop,       # jr ra; nop
    ]
    o2 = [
        i_type(0x23, 4, 2, 0),                # lw v0,0(a0)
        i_type(0x23, 4, 3, 4),                # lw v1,4(a0)
        r_type(4, 5, 6, 0, F_ADDU),           # addu a2,a0,a1 (no nop after the loads)
        r_type(2, 3, 0, 0, F_DIVU),           # divu v0,v1
        r_type(31, 0, 0, 0, 0x08),            # jr ra
        r_type(4, 0, 2, 0, F_ADDU),           # addu v0,a0,zero
    ]
    root = os.path.join(SELFTEST_DIR, "asm", "SELFTEST")
    os.makedirs(os.path.join(root, "nonmatchings", "planted"), exist_ok=True)
    vram = 0x80010000
    for name, words in (("planted_O0", o0), ("planted_O2", o2)):
        with open(os.path.join(root, "nonmatchings", "planted", f"{name}.s"), "w") as f:
            f.write(f"glabel {name}\n")
            for k, w in enumerate(words):
                v = vram + 4 * k
                f.write(f"  /* {v - 0x80010000:X} {v:08X} {w.to_bytes(4, 'little').hex().upper()} */  insn\n")
            f.write(f"endlabel {name}\n")
        vram += 4 * len(words) + 0x100
    funcs = parse_dir(root)
    got = {name: classify(words) for name, _, words in funcs.values()}
    ok = (len(got) == 2
          and got["planted_O0"]["cls"] == "O0" and got["planted_O0"]["gprel"] == 1
          and (got["planted_O0"]["expand"], got["planted_O0"]["bare"]) == (1, 0)
          and got["planted_O2"]["cls"] == "O2" and got["planted_O2"]["fp"] == 0
          and (got["planted_O2"]["expand"], got["planted_O2"]["bare"]) == (0, 1))
    droot = os.path.join(SELFTEST_DIR, "asm", "SELFDATA")
    os.makedirs(droot, exist_ok=True)
    with open(os.path.join(droot, "planted_data.s"), "w") as f:
        f.write('.section .text, "ax"\n\ndlabel D_80020000\n')
        for k, w in enumerate(o0 + o2 + [nop]):              # trailing word without jr $ra -> dropped
            v = 0x80020000 + 4 * k
            f.write(f"  /* {4 * k:X} {v:08X} {w.to_bytes(4, 'little').hex().upper()} */ .word 0x{w:08X}\n")
        f.write("enddlabel D_80020000\n")
    carved, dropped = carve_dir(droot)
    dgot = [(carved[v][0],classify(carved[v][2])["cls"]) for v in sorted(carved)] if len(carved) == 2 else []
    ok = ok and dropped == 1 and [c for _, c in dgot] == ["O0", "O2"] and dgot[0][0] == "D_80020000" \
        and parse_dir(droot) == {}
    for name in sorted(got):
        c = got[name]
        print(f"{name} {c['cls']} fp={c['fp']} nopld={c['a']}/{c['b']} gprel={c['gprel']} "
              f"div={c['expand']}/{c['bare']}")
    print(f"carved {len(carved)} functions dropped {dropped}w classes {' '.join(c for _, c in dgot)}")
    print("SELF-TEST OK" if ok else "SELF-TEST FAIL")
    # planted narrowing (G28): a scratch asm root of symlinks to every real asm/us/<p> but one must be refused naming it
    progs, expected = all_progs(), corpus_counts()
    control = False
    if expected is None:
        print(f"optscan: no {CORPUS} (run corpus.py --all)")
    else:
        hidden = next((p for p in progs if expected.get(p)), None)
        nroot = os.path.join(SELFTEST_DIR, "narrow")
        shutil.rmtree(nroot, ignore_errors=True)
        os.makedirs(nroot)
        for p in progs:
            if p != hidden and os.path.isdir(os.path.join(ASM, p)):
                os.symlink(os.path.abspath(os.path.join(ASM, p)), os.path.join(nroot, p))
        nrc, nlines = coverage(nroot, progs, expected, lambda s: None, make=False, cfuncs=corpus_c())
        print(f"narrowing: hid {hidden}; {nlines[-1]}")
        control = hidden is not None and nrc == 1 and f"optscan: {hidden} scanned 0 of {expected[hidden]}" in nlines \
            and sum(1 for l in nlines if " scanned " in l) == 1
    # planted coverage rules: fully-C accepted and counted; 0 of N>0, no root, absent from corpus each refused
    croot = os.path.join(SELFTEST_DIR, "cover")
    shutil.rmtree(croot, ignore_errors=True)
    for p in ("FULLC", "EMPTYN", "NOCORPUS"):
        os.makedirs(os.path.join(croot, p))
    cexp = {"FULLC": 0, "EMPTYN": 3, "NOROOT": 0}
    crun = {p: coverage(croot, [p], cexp, lambda s: None, make=False) for p in ("FULLC", "EMPTYN", "NOROOT", "NOCORPUS")}
    # planted corpus-C .s (C0637: splat writes a .s for an INCLUDE_ASM under a false #if): CSKIP has one corpus asm
    # function and one .s for a function the corpus marks C; the C one is skipped, never counted (1 of 1, rc 0)
    sroot = os.path.join(croot, "CSKIP", "nonmatchings", "cskip")
    os.makedirs(sroot)
    for name, v in (("cskip_asm", 0x80030000), ("cskip_c", 0x80030100)):
        with open(os.path.join(sroot, f"{name}.s"), "w") as f:
            f.write(f"glabel {name}\n")
            for k, w in enumerate(o2):
                f.write(f"  /* {k * 4:X} {v + 4 * k:08X} {w.to_bytes(4, 'little').hex().upper()} */  insn\n")
            f.write(f"endlabel {name}\n")
    crun["CSKIP"] = coverage(croot, ["CSKIP"], {"CSKIP": 1}, lambda s: None, make=False,
                             cfuncs={"CSKIP": {0x80030100}})
    for p, (crc, clines) in crun.items():
        print(f"cover {p}: rc {crc}; {clines[-1]}")
    cover = (crun["FULLC"][0] == 0 and "optscan: FULLC fully C (0 asm functions)" in crun["FULLC"][1]
             and crun["FULLC"][1][-1] == "SCANNED 0 of 0 functions in 1 of 1 programs"
             and crun["EMPTYN"][0] == 1 and "optscan: EMPTYN scanned 0 of 3" in crun["EMPTYN"][1]
             and crun["NOROOT"][0] == 1 and crun["NOCORPUS"][0] == 1
             and crun["CSKIP"][0] == 0 and crun["CSKIP"][1][-1] == "SCANNED 1 of 1 functions in 1 of 1 programs")
    ok = ok and control and cover
    print("OPTSCAN CONTROL OK" if ok else "OPTSCAN CONTROL FAIL")
    return 0 if ok else 1


def all_progs():
    return sorted(f[:-5] for f in os.listdir(CONFIG_V) if f.endswith(".yaml"))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    g = ap.add_mutually_exclusive_group(required=True)
    g.add_argument("--prog")
    g.add_argument("--all", action="store_true")
    g.add_argument("--self-test", action="store_true")
    args = ap.parse_args()
    if args.self_test:
        return self_test()
    progs = [args.prog] if args.prog else all_progs()
    expected = corpus_counts()
    if expected is None:
        print(f"optscan: no {CORPUS}; run `make extract build` and corpus.py --all first")
        return 1
    rc, lines = coverage(ASM, progs, expected, print, cfuncs=corpus_c())
    for line in lines:
        print(line)
    return rc

if __name__ == "__main__":
    sys.exit(main())
