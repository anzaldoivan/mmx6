#!/usr/bin/env python3
"""cards_selftest.py -- cards.py's self-test (moved out of cards.py, 3.4 T21).

  cards_selftest.py  (container) planted cases in .run/cards-selftest/, last `CARDS CONTROL OK` (rc 0), else
                     `CARDS CONTROL FAIL` (rc 1).

Frozen inputs (tracked, synthetic, G12): tools/mmx6/fixtures/cards/symbols.P.txt (the planted symbols file of the
non-address-name case). The (f) X5 plant writes synthetic zero words, never retail words. The census, corpus, twins,
X5 leads, journal and arm files read are the live tree's. cards.py's module state (ASM, FUNCS, snapshot, score) is
patched through the module and restored.
"""
import contextlib
import io
import json
import os
import re
import shutil
import struct
import sys
import time
from collections import Counter

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import cards  # noqa: E402
import journal  # noqa: E402
import probe  # noqa: E402
from cards import (ARM, ARM_COLS, ID_RE, PRIORART, ROOT, SAMPLE, X5_LEADS, _X4CTX, Ctx, card_globs,  # noqa: E402
                   counter_path, decl_name, known_functions, outside, partners_of, probe_cap, probe_count,
                   probe_pack, probe_slot, pvs, read_arm, sibling_of, target_asm, top_decls, write_cards, x5_extract,
                   x5_names, x5_rename, x5_twin)
from paths import CONFIG_V, MAIN, prog_key  # noqa: E402

SELFTEST = ".run/cards-selftest"
FIXTURES = os.path.join(HERE, "fixtures", "cards")


def self_test():
    # (f) re-binds cards.ASM and cards.FUNCS to SELFTEST for the planted lead; restored in its finally
    shutil.rmtree(SELFTEST, ignore_errors=True)
    os.makedirs(SELFTEST)
    ok, ctx = True, Ctx()

    def check(cond, msg):
        nonlocal ok
        if not cond:
            ok = False
            print(f"SELFTEST FAIL {msg}")

    # planted: a function named without its address is known from a symbols file's `type:func`, not its spelling
    os.makedirs(os.path.join(SELFTEST, CONFIG_V))
    shutil.copy(os.path.join(FIXTURES, "symbols.P.txt"), os.path.join(SELFTEST, CONFIG_V + "/symbols.P.txt"))  # frozen
    known = known_functions({"gamma_func"}, SELFTEST)
    got = card_globs("lui $a0, %hi(alpha_helper)\naddiu $a0, $a0, %lo(alpha_helper)\nlw $v0, %lo(beta_table)($at)\n"
                     "lw $v1, %gp_rel(gamma_func)($gp)\n", known)
    check(got == ["beta_table"], f"planted non-address names: globs {got}, want ['beta_table']")

    def run(wave, pv, jp, caps=""):
        tp = os.path.join(SELFTEST, f"{wave}.txt")
        with open(tp, "w") as f:
            f.write(pvs(*pv) + caps + "\n")
        said = []
        rc = write_cards(wave, tp, SELFTEST, jp, allow_banked=True, say=said.append)
        for s in said:
            print(f"  {s}")
        return rc, said

    # (a) a non-exemplar member of dup class 6d5cbe29 -> a banked twin (not itself) seeds it, shared body path.
    key = next((k for k in ctx.members if k.startswith("6d5cbe29")), None)
    check(key is not None, "dup class 6d5cbe29 absent from the census")
    mem = sorted(m for m in ctx.members.get(key, ()) if m not in ctx.exemplars)
    if mem:
        pv = mem[0]
        rc, said = run("W1", pv, os.path.join(SELFTEST, "empty.jsonl"))
        seed = re.match(r"CARD \S+ seed (\S+) ", said[0])
        check(rc == 0 and seed and seed.group(1) not in ("-", pvs(*pv)), f"(a) {pvs(*pv)} seed: {said[0]}")
        pack = os.path.join(SELFTEST, "W1", f"{pv[0]}_{ctx.funcs[pv]['name']}")
        md = open(os.path.join(pack, "card.md")).read() if os.path.isfile(os.path.join(pack, "card.md")) else ""
        check("body src/shared/entity/state_dispatch.c" in md and os.path.isfile(os.path.join(pack, "seed.c")),
              "(a) card names src/shared/entity/state_dispatch.c and writes seed.c")
        pj = os.path.join(pack, "pack.json")
        pk = json.load(open(pj)) if os.path.isfile(pj) else {}
        check("\ncaps -\n" in md and pk.get("probe", 0) is None and pk.get("attempts", 0) is None,
              "(a) no caps on the target line -> card.md `caps -`, pack.json probe/attempts null")
    else:
        check(False, "(a) no non-exemplar member")
    # (b)-(d) planted journal records for an asm target with asm on disk.
    tgt = next((p for p in sorted(ctx.funcs) if ctx.funcs[p]["state"] == "include_asm" and ctx.funcs[p]["lane"] ==
                "game" and target_asm(p[0], ctx.funcs[p]) is not None), None)
    check(tgt is not None, "no include_asm target with asm on disk")
    if tgt:
        row = ctx.funcs[tgt]
        for wave, ids, want in (("W2", "L05 and C0075", None), ("W3", "C9999", "C9999"), ("W4", "L99", "L99")):
            jp = os.path.join(SELFTEST, f"{wave}.jsonl")
            rec = dict(wave="W0", pv=pvs(*tgt), func=row["name"], words=row["words"], band=journal.band(row["words"]),
                       runs=1, verdict="fail", score=f"1/{row['words']}", label="regalloc", draft="-", lever="-",
                       notes=f"planted by cards_selftest.py: tried {ids}")
            check(journal.append(jp, json.dumps(rec), lambda s: None) == 0, f"{wave} journal plant refused")
            rc, said = run(wave, tgt, jp, " probe=18 attempts=2" if want is None else "")
            pack = os.path.join(SELFTEST, wave, f"{tgt[0]}_{row['name']}")
            if want is None:
                md = open(os.path.join(pack, "card.md")).read() if os.path.isdir(pack) else ""
                check(rc == 0 and rec["notes"] in md,
                      f"(b) {pvs(*tgt)} card carries the journal record: {said[0]}")
                pk = json.load(open(os.path.join(pack, "pack.json"))) if os.path.isdir(pack) else {}
                check("\ncaps probe 18 runs per attempt, attempts 2\n" in md and pk.get("probe") == 18
                      and pk.get("attempts") == 2, "(e) wave-line caps reach card.md and pack.json")
            else:
                check(said[0] == f"CARD REFUSED {pvs(*tgt)} {want}" and not os.path.exists(pack) and rc != 0,
                      f"({'c' if want[0] == 'C' else 'd'}) {pvs(*tgt)} {want} refused, no pack: {said[0]}")
        probe_plants(check, os.path.join(SELFTEST, "W2", f"{tgt[0]}_{row['name']}"), pvs(*tgt), row)
    outside_plant(check)
    # (f) an X5 twin: the card of a campaign/x4/x5-leads.tsv target carries `## X5 twin`; no lead row puts a G44 id on a card.
    check(len(ctx.x5) > 0, f"(f) {X5_LEADS} absent or empty")
    bad = [pvs(*k) for k, v in ctx.x5.items() if ID_RE.search("\n".join(x5_twin(v)))]
    check(not bad, f"(f) X5 twin lines with an L/C id token: {bad[:3]}")
    lead = next((p for p in sorted(ctx.x5) if p in ctx.funcs and target_asm(p[0], ctx.funcs[p]) is not None), None)
    real, planted = (cards.ASM, cards.FUNCS), None
    try:
        if lead is None and ctx.x5:
            # W323 banked every lead target C, so no lead's asm is on disk: the first lead reads include_asm for this
            # run, planted inside the self-test scratch (gate.py's self-test plant, 09c34d660, in cards' shape): a
            # SELFTEST copy of the corpus with its state flipped, its nonmatchings .s of synthetic zero words, as many
            # as the corpus extent (no retail word, G12; 3.4 T21: was bank.plant_words); ASM and FUNCS re-bound for the
            # run, both restored in the finally.
            first = next((p for p in sorted(ctx.x5) if p in ctx.funcs), None)
            check(first is not None, "(f) no X5 lead target in the corpus")
            if first is not None:
                row = ctx.funcs[first]
                with open(cards.FUNCS) as f:
                    lines = f.read().split("\n")
                i = next((k for k, x in enumerate(lines) if x.startswith("{") and json.loads(x)["prog"] == first[0]
                          and int(json.loads(x)["vram"], 16) == first[1]), None)
                if i is None:
                    check(False, f"(f) plant: no corpus row for {pvs(*first)}")
                else:
                    words = [0] * ((int(row["end"], 16) - first[1]) // 4)  # synthetic: plant_words' count, all zero
                    _, seg_start, seg_vram = probe.yaml_layout(first[0])
                    off = seg_start + first[1] - seg_vram
                    sp = os.path.join(SELFTEST, cards.ASM, first[0], "nonmatchings", row["tu"], row["name"] + ".s")
                    os.makedirs(os.path.dirname(sp), exist_ok=True)
                    with open(sp, "w") as f:
                        f.write(".set noat      /* allow manual use of $at */\n"
                                ".set noreorder /* don't insert nops after branches */\n\n"
                                f"nonmatching {row['name']}, 0x{4 * len(words):X}\n\nglabel {row['name']}\n"
                                + "".join(f"    /* {off + 4 * k:X} {first[1] + 4 * k:08X} "
                                          f"{struct.pack('<I', w).hex().upper()} */  .word 0x{w:08X}\n"
                                          for k, w in enumerate(words)) + f"endlabel {row['name']}\n")
                    lines[i] = re.sub(r'"state": "[^"]*"', '"state": "include_asm"', lines[i], count=1)
                    fp = os.path.join(SELFTEST, "functions.jsonl")
                    with open(fp, "w") as f:
                        f.write("\n".join(lines))
                    cards.ASM, cards.FUNCS, planted = os.path.join(SELFTEST, cards.ASM), fp, first
                    good = target_asm(first[0], dict(row, state="include_asm")) is not None
                    check(good, f"(f) planted {pvs(*first)} as include_asm, its .s not read")
                    lead = first if good else None
                    print(f"cards: control fixture-x5 {'ok' if good else 'WRONG'} "
                          f"(planted {pvs(*first)} as include_asm, {len(words)} words)")
        if lead is not None and planted is None:
            print(f"cards: control fixture-x5 ok (real lead {pvs(*lead)})")
        elif lead is None and planted is None:
            print("cards: control fixture-x5 WRONG (no X5 lead target with asm on disk)")
        check(lead is not None, "(f) no X5 lead target with asm on disk")
        if lead:
            rc, said = run("W5", lead, os.path.join(SELFTEST, "empty.jsonl"))
            pack = os.path.join(SELFTEST, "W5", f"{lead[0]}_{ctx.funcs[lead]['name']}")
            md = open(os.path.join(pack, "card.md")).read() if os.path.isdir(pack) else ""
            x5 = ctx.x5[lead]
            check(rc == 0 and said[0].endswith(f" x5 {x5['unit']}:{x5['vram']}") and
                  f"\n## X5 twin\nmmx5 {x5['unit']} {x5['name']} " in md and f"`refs/mmx5/{x5['path']}`" in md and
                  md.index("## X5 twin") < md.index("## Open twins"), f"(f) {pvs(*lead)} card carries its X5 twin: {said}")
    finally:
        cards.ASM, cards.FUNCS = real
    arm_plants(check, ctx)
    shutil.rmtree(SELFTEST, ignore_errors=True)
    print("CARDS CONTROL OK" if ok else "CARDS CONTROL FAIL")
    return 0 if ok else 1


def quiet(fn, *a, **kw):
    """(rc, stdout lines) of fn, its stdout captured (the self-test prints no probe output: G12)."""
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        rc = fn(*a, **kw)
    return rc, buf.getvalue().splitlines()


def slot_racer(path, q):
    q.put(probe_slot(path, 1, 1, lambda: (time.sleep(1), "planted")[1])[0])


def probe_plants(check, pack, pv, row):
    """(g) over-cap refused, nothing compiled; (h) one probe of a stub counts 1, writes both .s; (i) a slot race."""
    probes = os.path.join(SELFTEST, "probes")
    cap, counter = probe_cap(row["words"]), counter_path(pack, os.path.abspath(probes))
    check(os.path.isfile(os.path.join(pack, "pack.json")) and cap > 0, f"(g) no pack or cap 0 for {pv}")
    os.makedirs(probes, exist_ok=True)
    with open(counter, "w") as f:
        f.write("".join(f"2000-01-01T00:00:00Z a1 planted\n" for _ in range(cap)))
    with open(os.path.join(pack, "draft.c"), "w") as f:
        f.write(f"void {row['name']}(void) {{}}\n")
    calls, real = [], (cards.snapshot, cards.score)
    cards.snapshot = cards.score = lambda *a, **kw: calls.append(a) or sys.exit("cards self-test: compiled over the cap")
    try:
        rc, out = quiet(probe_pack, pack, 0, True, probes)
    finally:
        cards.snapshot, cards.score = real
    check(rc == 3 and out[-1:] == [f"PACK {pv} refused probe-cap a1 {cap}/{cap}"] and not calls,
          f"(g) over-cap probe: rc {rc} {out[-1:]} compiles {len(calls)}")
    os.remove(counter)
    rc, out = quiet(probe_pack, pack, 0, True, probes)
    with open(counter) as f:
        lines = f.read().splitlines()
    files = [os.path.join(pack, n) for n in ("probe.ours.s", "probe.diff.s")]
    check(rc == 0 and out[-2:-1] == [f"PROBE {pv} a1 1/{cap}"] and out[-1].startswith(f"PACK {pv} ") and
          len(lines) == 1 and all(os.path.isfile(x) and os.path.getsize(x) for x in files),
          f"(h) one stub probe: rc {rc}, {len(lines)} counter lines, last {out[-1:]}")
    rc, out = quiet(probe_count, pack, probes)
    check(out == [f"PROBES {pv} a1 1/{cap}"], f"(h) --probe-count: {out}")
    import multiprocessing
    race = os.path.join(SELFTEST, "probes", "race.log")
    q = multiprocessing.Queue()
    ps = [multiprocessing.Process(target=slot_racer, args=(race, q)) for _ in range(2)]
    for x in ps:
        x.start()
    for x in ps:
        x.join()
    got = [q.get(timeout=5) for _ in ps]
    with open(race) as f:
        n = len(f.read().splitlines())
    check(got.count("planted") == 1 and got.count(None) == 1 and n == 1, f"(i) slot race under cap 1: {got}, {n} lines")


def arm_plants(check, ctx):
    """(k) an X5 snippet: a known callee renamed, a planted unknown marked; (l) INCLUDE_ASM refused, a dedup member read
    through its shared body; (m) an mmx4 row through x4port.port(), its seeded pack = the fresh files + sibling.c;
    (n) a proto-only row gets no seeded pack; (o) the tracked arm file = the sample rows whose prior-art lead is C, each
    seeded sibling = sibling_of, or the arm file's own when the row left campaign/priorart.tsv (frozen)."""
    pv, twin = ("rock_18", 0x800ED760), "func_8001F314"
    names = x5_names(ctx, pv, twin)
    snip = ("extern void func_800223E4(void);\nextern void func_8009FFF0(void);\n\nvoid func_8001F314(void) {\n"
            "    func_800223E4();\n    func_8009FFF0();\n}\n")  # synthetic, not X5's text
    out, m, u = x5_rename(snip, names, {decl_name(d) for d in top_decls(snip)} | {twin})
    callee = names.get("func_800223E4")
    check(callee and callee != "func_800223E4" and f"    {callee}();" in out and "    func_8009FFF0/* X5 */();" in out
          and f"void {ctx.funcs[pv]['name']}(void)" in out and (m, u) == (2, 1), f"(k) X5 rename: {m} {u}\n{out}")
    files = {"src/slus/func_80099900.c": '#include "types.h"\n\nINCLUDE_ASM("nonmatchings/x", func_80099900);\n',
             "src/rockx5/func_800F0000_ovl02.c": '#include "types.h"\n\n#define DEDUP_NAME func_800F0000_ovl02\n'
             '#define DEDUP_CALLEE func_800F0100_ovl02\n\n#include "../shared/func_800F0000_ovl03.c"\n',
             "src/shared/func_800F0000_ovl03.c": '#include "types.h"\n\nextern void DEDUP_CALLEE(void);\n\n'
             'void DEDUP_NAME(void) {\n    DEDUP_CALLEE();\n}\n'}
    text, why = x5_extract(files.get, "slus", "0x80099900", "func_80099900")
    check(text is None and why.startswith("include-asm"), f"(l) INCLUDE_ASM X5 file not refused: {why}")
    text, why = x5_extract(files.get, "ovl02", "0x800F0000", "func_800F0000_ovl02")
    check(text is not None and "extern void func_800F0100_ovl02(void);" in text and
          "void func_800F0000_ovl02(void) {" in text and len(why) == 2, f"(l) dedup member: {why}")
    # (m)/(n): the x4 row's seeded pack through a planted x4port.port; the proto-only row is fresh only.
    import x4port
    x4, proto = (MAIN, 0x8001FB3C), ("rock_23", 0x800F25FC)
    want = partners_of(*x4)
    calls, real = [], (x4port.port, x4port.mmx4_ctx)
    x4port.mmx4_ctx = lambda: "planted"
    x4port.port = lambda c, p, row, key, src, xf, tamper=None: (calls.append((p, row["name"], key, src, xf)), (
        "/* planted port */\nvoid f(void) {}\n", "x4 port planted", []))[1]
    ap, tp = os.path.join(SELFTEST, "arm.tsv"), os.path.join(SELFTEST, "W6.txt")
    with open(ap, "w") as f:
        f.write("\t".join(ARM_COLS) + "\n" + "".join(f"holdout\t{x4[0]}\t0x{x4[1]:08X}\t-\t{a}\t{s}\n"
                                                      for a, s in (("fresh", "-"), ("seeded", sibling_of(*x4)))))
    with open(tp, "w") as f:
        f.write(pvs(*proto) + "\n")
    _X4CTX.clear()
    try:
        said = []
        rc = write_cards("W6", tp, SELFTEST, os.path.join(SELFTEST, "empty.jsonl"), True, said.append, ap)
    finally:
        x4port.port, x4port.mmx4_ctx = real
        _X4CTX.clear()
    for s in said:
        print(f"  {s}")
    base = os.path.join(SELFTEST, "W6", f"{x4[0]}_{ctx.funcs[x4]['name']}")
    ls = {d: sorted(os.listdir(d)) if os.path.isdir(d) else [] for d in (base, base + ".seeded")}
    rd = lambda d, n: open(os.path.join(d, n)).read() if os.path.isfile(os.path.join(d, n)) else ""  # noqa: E731
    pk = json.loads(rd(base + ".seeded", "pack.json") or "{}")
    check(rc == 0 and want and calls == [(x4[0], ctx.funcs[x4]["name"], want[0][2], want[0][0], want[0][1])] and
          pk.get("arm") == "seeded" and pk.get("sibling") == f"x4:{want[0][0]}:{want[0][1]}" and
          rd(base + ".seeded", "sibling.c").startswith("/* planted port */") and
          json.loads(rd(base, "pack.json") or "{}").get("arm") == "fresh", f"(m) x4 row through port(): {calls} {pk}")
    check(ls[base + ".seeded"] == sorted(ls[base] + ["sibling.c"]) and
          rd(base, "seed.c") == rd(base + ".seeded", "seed.c") and "## Sibling" not in rd(base, "card.md") and
          "\n## Sibling\nsibling.c: x4:" in rd(base + ".seeded", "card.md"), f"(m) seeded = fresh + sibling.c: {ls}")
    pp = os.path.join(SELFTEST, "W6", f"{proto[0]}_{ctx.funcs[proto]['name']}")
    check(sibling_of(*proto) is None and os.path.isdir(pp) and not os.path.exists(pp + ".seeded") and
          "arm" not in json.loads(rd(pp, "pack.json") or "{}"), "(n) proto-only row: fresh pack only")
    # (o) the tracked arm file; a sample row banked out of priorart.tsv keeps the arm file's recorded sibling (frozen)
    with open(PRIORART) as f:
        ledger = {(prog_key(x.split("\t")[0]), x.split("\t")[1]) for x in f if not x.startswith("#")}
    arm = [r for r in read_arm(ARM) if r[0] in ("pilot", "holdout")]  # the 3.1 sample; later waves append own splits
    frozen = {r[:4]: r[5] for r in arm if r[4] == "seeded"}
    want, n, k = [], Counter(), 0
    with open(SAMPLE) as f:
        for t in (x.rstrip("\n").split("\t") for x in f if not x.startswith("#")):
            if "c" in (t[8], t[9]):
                n[t[13]] += 1
                n["other"] += (t[10], t[11]) != ("-", "-")
                key = (t[13], t[1], int(t[2], 16), t[3])
                gone = (t[1], f"0x{key[2]:08X}") not in ledger
                k += gone
                for a in ("fresh", "seeded"):
                    want.append(key + (a, "-" if a == "fresh" else frozen.get(key) if gone else sibling_of(*key[1:3])))
    print(f"CARDS CONTROL (o) {k} rows frozen (left the ledger)")
    check(arm == want and n == Counter(pilot=2, holdout=7) and None not in [w[5] for w in want],
          f"(o) {ARM} differs from the sample's prior-art C rows: {n}")


def outside_plant(check):
    """(j) a planted mx-run log: probe-pack and depin allowed, probe.py / make / bash x.sh OUTSIDE."""
    log = os.path.join(SELFTEST, "mx-run.log")
    runs = ["python3 tools/mmx6/cards.py --probe-pack waves/W9/P_f", "python3 tools/mmx6/depin.py --help",
            "python3 tools/mmx6/probe.py --func f", "make build", "bash x.sh"]
    with open(log, "w") as f:
        f.write("".join(f"2026-01-01T00:00:0{i}Z mmx6-work {r}\n" for i, r in enumerate(runs)))
    rc, out = quiet(outside, log)
    flagged = [x.split(" ", 2)[2] for x in out[:-1] if x.startswith("OUTSIDE ")]
    check(rc == 0 and flagged == runs[2:] and out[-1] == "OUTSIDE 3 of 5 runs", f"(j) outside: {flagged} {out[-1:]}")


if __name__ == "__main__":
    os.chdir(ROOT)
    sys.exit(self_test())
