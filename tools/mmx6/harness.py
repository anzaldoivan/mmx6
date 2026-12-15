#!/usr/bin/env python3
"""harness.py -- the differential harness: one question answered by two existing instruments (container, stdlib only).

  harness.py --sampled   pairs P1 P2 P4 P5 P6 P7 P8
  harness.py --full      all eight pairs (adds P3: touch + rebuild)
      -> appends to build/us/harness/runs.log, and prints, one line per pair
         `<utc> P<n> <question> AGREE|DISAGREE|NOT-RUN <a> <b> of <N> <unit>`, then
         `HARNESS <d> disagreements in <p> pairs`; d counts DISAGREE and NOT-RUN (an instrument that raises or
         lacks its input); rc 0 iff d = 0.
  harness.py --self-test
      -> per pair one disagreement planted in memory into one instrument's result must be DISAGREE; a pair whose
         instrument raises must be NOT-RUN and counted; log .run/harness/selftest.log (never runs.log); ends
         `HARNESS CONTROL OK` (rc 0), else rc 1.
  harness.py --self-test --sampled|--full
      -> the self-test, then (only if it passed; else rc 1, no run) the run, in one process: P2's real gather (the
         compiles) happens once, the self-test's result reused by the run (in memory; P3 is never reused) (T19).

Pairs (A vs B; each side calls an existing instrument, never re-implements it, G33):
  P1 matched?    corpus.parse_c C definitions (all programs) vs corpus.fleet_c_names() (object FUNC symbols); (prog, name).
  P2 compiles?   per corpus `c` function: probe.compile_obj of its config/probes.txt `banked` src (else, for a gated
                 config/us/dedup_registry.txt member, a .run/harness/p2/ wrapper: bank.block of the shared body under the
                 row's defines, a `gated family define` row's likewise; a `gated exemplar` row's body as is (T5.c2); compiles in parallel, T5.c3;
                 a trailing `via tudecl|rodata` reason suffix is not a define, T40.21.1) under the Makefile
                 TRIPLE + probe.elf_function vs the words of build/us/<p>.elf at the corpus extent, under probe's
                 relocation mask (both trimmed by probe.trim).
  P3 fleet?      sha1 of every BINS output now vs after `touch` of src/main/120A0.c and one asm unit and
                 `make -s build`; NOT-RUN if either unit's .o was not rebuilt (mtime).
  P4 coverage?   optscan.parse_dir (carve_dir fallback, as optscan.scan) per-program count vs optscan.corpus_counts
                 (a .s for a corpus-C function skipped, as optscan.scan).
  P5 boundaries? build/us/corpus (bound2.load_inputs) vs build/us/bound2/<p>.jsonl through bound2.account with the ledger;
                 AGREE iff phantoms = truncations = 0.
  P6 programs?   config/us/*.yaml stems (corpus.programs) vs config/us/loadmap.txt `N = <k>` vs config/ghidra/*.jsonl stems.
  P7 stubs?      corpus c-empty rows + asm|include_asm rows whose optscan.parse_dir words are `jr $ra; nop` vs the
                 members of the census dup class of `jr $ra; nop` (build/us/census/classes.jsonl); (prog, vram) sets.
  P8 bankable?   build/us/draw/draw.jsonl (draw.py) vs U = difficulty functions walls.bankable says no or with a
                 config/us/dedup_registry.txt row (propagate.registry_rows); AGREE iff draw keys = difficulty keys, no U
                 member is draw|eligible, every L3 row is wall-unbankable.
Firewall G12: names, counts and hashes of build outputs only; never words or bytes.
"""
import argparse
import concurrent.futures
import datetime
import glob
import hashlib
import json
import os
import re
import struct
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import bank  # noqa: E402
import bound2  # noqa: E402
import census  # noqa: E402
import corpus  # noqa: E402
import layout  # noqa: E402
import optscan  # noqa: E402
import probe  # noqa: E402
import propagate  # noqa: E402
import walls  # noqa: E402
from paths import BUILD, CONFIG_V, ASM, MAIN_EXE  # noqa: E402  (the version axis, 3.3 T37)

RUNS = f"{BUILD}/harness/runs.log"
SELFLOG = ".run/harness/selftest.log"
FUNCS = f"{BUILD}/corpus/functions.jsonl"
CLASSES = f"{BUILD}/census/classes.jsonl"
DRAW = f"{BUILD}/draw/draw.jsonl"
DIFF = f"{BUILD}/reports/difficulty.json"
JR_NOP = [probe.JR_RA, 0]
P3_C = "src/main/120A0.c"
SAMPLED = [1, 2, 4, 5, 6, 7, 8]
FULL = [1, 2, 3, 4, 5, 6, 7, 8]


class NotRun(Exception):
    pass


def rows():
    if not os.path.isfile(FUNCS):
        raise NotRun(f"missing {FUNCS}")
    with open(FUNCS) as f:
        return [json.loads(x) for x in f if x.strip()]


_parsed = {}


def parsed(p):
    """optscan's own parser over asm/us/<p> (carve_dir fallback, as optscan.scan; corpus-C .s skipped, C0637)."""
    if p not in _parsed:
        root = f"{ASM}/{p}"
        if not os.path.isdir(root):
            raise NotRun(f"no {root}/")
        funcs = optscan.parse_dir(root)
        funcs = funcs if funcs else optscan.carve_dir(root)[0]
        skip = optscan.corpus_c().get(p, ())
        _parsed[p] = {v: f for v, f in funcs.items() if v not in skip}
    return _parsed[p]


# ---- pairs: gather(A, B, ctx) and compare -> (agree, a, b, N, unit) ----------------------------------------------------

def p1_gather():
    a = set()
    for p in corpus.programs():
        a |= {(p, n) for n in corpus.parse_c(p)[0]}
    return a, corpus.fleet_c_names(), len(rows())


def p1_compare(a, b, n):
    return a == b, len(a), len(b), n, "functions"


def makefile_triple():
    with open("Makefile") as f:
        m = re.search(r"^TRIPLE \?= (\S+)", f.read(), re.M)
    if not m:
        raise NotRun("no `TRIPLE ?=` in Makefile")
    return m.group(1)


def linked_words(elf, lo, hi):
    """Words [lo, hi) of the linked ELF32 LE at elf, from the PROGBITS section holding them."""
    with open(elf, "rb") as f:
        b = f.read()
    shoff, = struct.unpack_from("<I", b, 0x20)
    shentsize, shnum = struct.unpack_from("<HH", b, 0x2E)
    for i in range(shnum):
        s = struct.unpack_from("<10I", b, shoff + i * shentsize)
        if s[1] == 1 and s[3] <= lo and hi <= s[3] + s[5]:
            return list(struct.unpack_from(f"<{(hi - lo) // 4}I", b, s[4] + lo - s[3]))
    raise NotRun(f"{elf}: no section holds 0x{lo:08X}..0x{hi:08X}")


def p2_gather():
    triple = makefile_triple()
    src = {(t[1], t[0]): t[2] for t in (r.split() for r in probe.read_rows("config/probes.txt")) if t[-1] == "banked"}
    reg = {}  # (prog, vram) -> (shared body, defines) of gated registry members
    with open(bank.REGISTRY) as f:
        for t in (line.split() for line in f):
            if len(t) >= 6 and not t[0].startswith("#") and t[4] == "gated" and t[5] in ("define", "exemplar", "family"):
                if t[5] == "family":  # family_remap.py row: `gated family define A=B ...`
                    t = t[:5] + t[6:]
                if "via" in t[6:]:  # propagate.py's ` via tudecl|rodata` reason suffix (T40.21): not a define
                    t = t[:t.index("via", 6)]
                p, _, v = t[3].rpartition(":")
                reg[(p, int(v, 16))] = (t[2], [tuple(d.split("=", 1)) for d in t[6:]] if t[5] == "define" else [])
    inc = layout.includers()

    def unit_src(r, s):  # an L-B role file compiles only through its unit (2.4 T15.c3); units, src/shared as is
        units = inc.get(s, [])
        if not s.startswith(f"src/{r['prog']}/") or not units or any(f"src/{p}/{tu}.c" == s for p, tu in units):
            return s
        p, tu = next((u for u in units if u[0] == r["prog"]), units[0])
        return f"src/{p}/{tu}.c"

    out, todo = [], []
    cs = [r for r in rows() if r["state"] == "c"]
    for r in cs:
        key, pv = (r["prog"], r["name"]), (r["prog"], int(r["vram"], 16))
        if key in src:
            todo.append((r, src[key]))
        elif pv in reg and (not reg[pv][1] or unit_src(r, reg[pv][0]) != reg[pv][0]):  # a gated exemplar (the
            # gate's own bank): its body compiled as is; a define row whose body sits in a role file: its unit
            todo.append((r, reg[pv][0]))
        elif pv in reg:
            d = os.path.join(".run", "harness", "p2")
            os.makedirs(d, exist_ok=True)
            w = os.path.join(d, f"{r['prog']}.{r['name']}.c")
            with open(w, "w") as f:
                f.write("\n".join(bank.block(reg[pv][0], d, reg[pv][1])) + "\n")
            todo.append((r, w))
        else:
            raise NotRun(f"{r['prog']} {r['name']} has no banked row in config/probes.txt or gated registry row")
    todo = [(r, unit_src(r, s)) for r, s in todo]
    srcs = sorted({s for _, s in todo})  # one compile per source: rows of one unit never race on its build/us/ .o
    with concurrent.futures.ThreadPoolExecutor(os.cpu_count() or 1) as ex:
        objs = dict(zip(srcs, ex.map(lambda s: probe.compile_obj(s, triple), srcs)))
    for (r, s), obj in ((rs, objs[rs[1]]) for rs in todo):
        if obj is None:
            raise NotRun(f"{s} does not compile under {triple}")
        ours, masks = probe.elf_function(obj, r["name"])
        linked = probe.trim(linked_words(f"{BUILD}/{r['prog']}.elf", int(r["vram"], 16), int(r["end"], 16)))
        out.append((r["name"], ours, masks, linked))
    if not out:
        raise NotRun("no corpus `c` function")
    return out, len(cs)


def p2_compare(fs, n):
    good = 0
    for _, ours, masks, linked in fs:
        keep = [~masks.get(i, 0) & 0xFFFFFFFF for i in range(len(ours))]
        good += len(ours) == len(linked) and all((x & k) == (y & k) for x, y, k in zip(ours, linked, keep))
    return good == len(fs), good, len(fs), n, "c functions"


def bins_sha1():
    out = {}
    for p in corpus.programs():
        path = f"{BUILD}/rock/{p[5:]}.bin" if p.startswith("rock_") else f"{BUILD}/{MAIN_EXE}"
        if os.path.isfile(path):
            with open(path, "rb") as f:
                out[path] = hashlib.sha1(f.read()).hexdigest()
        else:
            out[path] = None
    return out


def p3_asm_unit():
    s = sorted(glob.glob(f"{ASM}/main/*.s"))
    if not s:
        raise NotRun(f"no {ASM}/main/*.s")
    return s[0]


def p3_gather():
    units = [P3_C, p3_asm_unit()]
    objs = [f"{BUILD}/{u}.o" for u in units]
    before = bins_sha1()
    for o in objs:
        if not os.path.isfile(o):
            raise NotRun(f"missing {o}")
    mt = [os.stat(o).st_mtime_ns for o in objs]
    for u in units:
        os.utime(u)
    subprocess.run(["make", "-s", "build"], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    for o, t in zip(objs, mt):
        if not os.path.isfile(o) or os.stat(o).st_mtime_ns <= t:
            raise NotRun(f"{o} not rebuilt after touch")
    return before, bins_sha1()


def p3_compare(before, after):
    same = sum(1 for k, v in before.items() if v is not None and after.get(k) == v)
    return before == after and None not in before.values(), same, len(after), len(before), "binaries"


def p4_gather():
    want = optscan.corpus_counts()
    if want is None:
        raise NotRun(f"missing {FUNCS}")
    return {p: len(parsed(p)) for p in optscan.all_progs()}, want


def p4_compare(a, b):
    return a == b, sum(a.values()), sum(b.values()), sum(b.values()), "asm functions"


def p5_gather():
    dens, inv, spans, _ = bound2.load_inputs()
    b2 = {}
    for p in sorted(dens):
        path = f"{bound2.OUT}/{p}.jsonl"
        if not os.path.isfile(path):
            raise NotRun(f"missing {path}")
        with open(path) as f:
            b2[p] = {int(r["vram"], 16): (int(r["end"], 16) if r["end"] else None, r["basis"])
                     for r in (json.loads(x) for x in f if x.strip())}
    return sorted(dens), inv, spans, bound2.load_jtbl(), b2, bound2.load_ledger()


def p5_compare(names, inv, spans, jt, b2, ledger):
    r = bound2.account(names, inv, spans, jt, b2, ledger)
    return r["ph"] == r["tr"] == 0, f"phantoms={r['ph']}", f"truncations={r['tr']}", r["nfun"], "functions"


def p6_gather():
    with open(CONFIG_V + "/loadmap.txt") as f:
        m = re.search(r"^N = ([0-9]+)$", f.read(), re.M)
    if not m:
        raise NotRun("no `N = <k>` in config/us/loadmap.txt")
    ghidra = sorted(os.path.basename(x)[:-6] for x in glob.glob("config/ghidra/*.jsonl"))
    return corpus.programs(), int(m.group(1)), ghidra


def p6_compare(yaml, n, ghidra):
    return (len(yaml) == n == len(ghidra) and set(yaml) == set(ghidra)), len(yaml), f"{n}/{len(ghidra)}", n, "programs"


def p7_gather():
    rs = rows()
    a = {(r["prog"], r["vram"]) for r in rs if r["state"] == "c-empty"}
    for r in rs:
        if r["state"] in ("asm", "include_asm"):
            f = parsed(r["prog"]).get(int(r["vram"], 16))
            if f is not None and f[2] == JR_NOP:
                a.add((r["prog"], r["vram"]))
    if not os.path.isfile(CLASSES):
        raise NotRun(f"missing {CLASSES}")
    key = census.dup_key(JR_NOP, [0, 0])
    b = set()
    with open(CLASSES) as f:
        for x in f:
            c = json.loads(x) if x.strip() else None
            if c and c["kind"] == "dup" and c["key"] == key:
                b = {(p, v) for p, v in c["members"]}
    return a, b, len(rs)


def p7_compare(a, b, n):
    return a == b, len(a), len(b), n, "functions"


def p8_gather():
    for p in (DRAW, DIFF):
        if not os.path.isfile(p):
            raise NotRun(f"missing {p}")
    with open(DRAW) as f:
        draw = {(r["prog"], r["vram"]): r for r in (json.loads(x) for x in f if x.strip())}
    with open(DIFF) as f:
        keys = {(d["prog"], d["vram"]) for d in json.load(f)}
    reg = {tuple(t[3].rsplit(":", 1)) for _, t in propagate.registry_rows()}
    w = {k for k in keys if not walls.bankable(*k)[0]}
    return draw, keys, w | (keys & reg), w


def p8_compare(draw, keys, u, w):
    drawable = {k for k, r in draw.items() if r["verdict"] in ("draw", "eligible")}
    o = len(u & drawable)
    agree = set(draw) == keys and o == 0 and all(k in w for k, r in draw.items() if r["layer"] == "L3")
    return agree, f"drawable={len(drawable)}", f"unbankable={len(u)} overlap={o}", len(keys), "functions"


PAIRS = {
    1: ("matched?", p1_gather, p1_compare),
    2: ("compiles?", p2_gather, p2_compare),
    3: ("fleet?", p3_gather, p3_compare),
    4: ("coverage?", p4_gather, p4_compare),
    5: ("boundaries?", p5_gather, p5_compare),
    6: ("programs?", p6_gather, p6_compare),
    7: ("stubs?", p7_gather, p7_compare),
    8: ("bankable?", p8_gather, p8_compare),
}


def utc():
    return datetime.datetime.now(datetime.timezone.utc).strftime("%Y-%m-%dT%H:%M:%SZ")


def line(n, verdict, a="-", b="-", N="-", unit="-"):
    return f"{utc()} P{n} {PAIRS[n][0]} {verdict} {a} {b} of {N} {unit}"


def judge(n, gather, compare):
    """(line, disagreement?) of one pair; an instrument that raises or lacks input is NOT-RUN."""
    try:
        agree, a, b, N, unit = compare(*gather())
    except (Exception, SystemExit) as e:
        print(f"harness: P{n} NOT-RUN: {type(e).__name__}: {str(e).splitlines()[0] if str(e) else ''}")
        return line(n, "NOT-RUN"), True
    return line(n, "AGREE" if agree else "DISAGREE", a, b, N, unit), not agree


def emit(lines, path):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "a") as f:
        for x in lines:
            f.write(x + "\n")
            print(x if x.startswith("HARNESS ") else f"HARNESS {x}", flush=True)  # stdout: `HARNESS <utc> P<n> … of <N>`


P2_CACHE = {}  # 2 -> self_test's real p2_gather result, reused by run() in the same process (T19); never P3


def run(sel):
    lines, d = [], 0
    for n in sel:
        gather = (lambda: P2_CACHE[2]) if n in P2_CACHE else PAIRS[n][1]
        ln, bad = judge(n, gather, PAIRS[n][2])
        lines.append(ln)
        d += bad
    lines.append(f"HARNESS {d} disagreements in {len(sel)} pairs")
    emit(lines, RUNS)
    return 1 if d else 0


# ---- self-test: one planted disagreement per pair, in memory --------------------------------------------------------

def plant(n, g):
    """g = the pair's real gather result; returns it with one disagreement planted into one instrument's result."""
    if n == 1:
        return g[0] | {"harness_plant"}, g[1], g[2]
    if n == 2:
        fs, N = g
        name, ours, masks, linked = fs[0]
        return [(name, [ours[0] ^ 0x80000000] + ours[1:], masks, linked)] + fs[1:], N
    if n == 3:
        before, after = g
        k = sorted(after)[0]
        return before, dict(after, **{k: "0" * 40})
    if n == 4:
        a, b = g
        p = sorted(b)[0]
        return a, dict(b, **{p: b[p] + 1})
    if n == 5:
        names, inv, spans, jt, b2, ledger = g
        p = next(p for p in names if any(e - v >= 8 for v, e, _ in inv.get(p, [])))
        v, e, _ = next(f for f in sorted(inv[p]) if f[1] - f[0] >= 8)
        return names, dict(inv, **{p: inv[p] + [(v + 4, e, "harness_plant")]}), spans, jt, b2, ledger
    if n == 6:
        return g[0] + ["harness_plant"], g[1], g[2]
    if n == 7:
        a, b, N = g
        return a, b - {sorted(b)[0]}, N
    if n == 8:
        draw, keys, u, w = g
        return draw, keys, u | {sorted(k for k, r in draw.items() if r["verdict"] in ("draw", "eligible"))[0]}, w


def self_test():
    lines, fails = [], []

    def ok(cond, what):
        lines.append(f"HARNESS CONTROL {'ok' if cond else 'FAIL'} {what}")
        if not cond:
            fails.append(what)

    for n in FULL:
        q, gather, compare = PAIRS[n]
        if n == 3:  # no rebuild in the control: B = the current outputs' sha1, then one planted
            gather = lambda: (bins_sha1(), bins_sha1())  # noqa: E731
        try:
            g = gather()
            if n == 2:
                P2_CACHE[2] = g  # plant() builds new lists: the cached gather stays the real one
            real = compare(*g)[0]
        except (Exception, SystemExit) as e:
            ok(False, f"P{n} {q} gather raised {type(e).__name__}")
            continue
        ln, bad = judge(n, lambda: plant(n, g), compare)
        lines.append(ln)
        ok(bad and " DISAGREE " in ln, f"P{n} {q} planted disagreement -> DISAGREE (unplanted {'AGREE' if real else 'DISAGREE'})")

    def raises():
        raise NotRun("planted: instrument raised")

    ln, bad = judge(1, raises, p1_compare)
    lines.append(ln)
    ok(bad and " NOT-RUN " in ln, "NOT-RUN control counted as a disagreement")
    lines.append("HARNESS CONTROL OK" if not fails else f"HARNESS CONTROL FAIL {len(fails)}")
    emit(lines, SELFLOG)
    return 1 if fails else 0


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    g = ap.add_mutually_exclusive_group()
    g.add_argument("--sampled", action="store_true")
    g.add_argument("--full", action="store_true")
    ap.add_argument("--self-test", action="store_true")
    a = ap.parse_args()
    if not (a.sampled or a.full or a.self_test):
        ap.error("one of --sampled, --full, --self-test is required")
    os.chdir(os.path.join(HERE, "..", ".."))
    if a.self_test and self_test():
        return 1
    if not (a.sampled or a.full):
        return 0
    return run(FULL if a.full else SAMPLED)


if __name__ == "__main__":
    sys.exit(main())
