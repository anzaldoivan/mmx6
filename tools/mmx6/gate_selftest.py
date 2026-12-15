#!/usr/bin/env python3
"""gate_selftest.py -- gate.py's self-test (moved out of gate.py, 3.4 T21).

  gate_selftest.py
    -> planted controls (C0054) in .run/gate-selftest/ (wave W0); then a role-tree pass (W1, `gate: role-tree pass on
       <tu> -> <role>`): case A's member with its unit a layout.role_tree plant, banked into its own role file reached
       through the plant (`role-tree control A ok`); cases F, I, M undo a bank by turning the body's chunk of its role
       file (layout.locate, from its `#include "common.h"` head) into its INCLUDE_ASM line; bodies at
       layout.new_body, INCLUDE_ASM lines layout.asm_line; tusync-header(-conflict): tusync_step on a planted tree
       whose header declares func (compatible: the .c prototype removed; conflicting: TUSYNC HEADER, nothing
       edited); /work restored byte-exact after; last line
       `GATE CONTROL OK` (rc 0), else `GATE CONTROL FAIL <case>` (rc 1). docs/ops/campaign.md ## Gate, ## Recovery.
Frozen inputs (3.4 T21.c5): the whole run (cases A-M, the role-tree pass) runs as `--in-tree` in a scratch tree
.run/gate-selftest/tree (propagate.make_tree: Makefile, mk, include, config, src, tools, asm, build/us copied with
mtimes, extracted linked, plus gate.EXTRA; removed after), where rock_04's carve files (config/us/carve.rock_04.{txt,mk}, rock_04.yaml,
symbols.rock_04.txt) and every src/ file its units reach (declsync.unit_files) are the tracked copies in
tools/mmx6/fixtures/gate/ (repo paths, taken at T21.c5's HEAD): a wave's edit of the live rock_04 record or C cannot
change cases I and M; config/c_units.txt in the tree loses the rock_04 TUs of live `opt` cuts the fixture record
lacks (pin_c_units, 3.4 T14.c8: the Makefile builds every c_units TU). rock_07 is pinned the same way to its pre-W324
record and F0994 unit (3.4 T14.c9: W324's F0994 includes the shared func_800ED808.c that case I plants INCLUDE_ASM).
A fixture that differs from the tree: each fixture program re-split, rebuilt, corpus.py --all, before the run
(`gate: control fixture-prep red` on a red step). The teardown guards inside guard the tree the run edits; the live
tree is never edited, checked after (src/, registry, journal, rock_04 carve files: `GATE CONTROL FAIL live-tree`).
Firewall G12: names, addresses, counts, labels and our own C only.
"""
import contextlib
import glob
import json
import os
import re
import shutil
import struct
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import bank  # noqa: E402
import cards  # noqa: E402
import carve  # noqa: E402
import declsync  # noqa: E402
import journal  # noqa: E402
import layout  # noqa: E402
import probe  # noqa: E402
import propagate  # noqa: E402
from gate import (EXTRA, ROOT, carve_files, cast_fix, file_sha, lock, run, sha1b, src_sums, tudecl_fix,  # noqa: E402
                  tusync_step, write)
from paths import BUILD, CONFIG_V, ASM  # noqa: E402

SELFTEST = ".run/gate-selftest"
TREE = SELFTEST + "/tree"  # the frozen run's scratch tree (live cwd; removed after)
FIXTURES = os.path.join(HERE, "fixtures", "gate")  # repo-path copies installed into TREE
TUDECL_F = ("rock_16", 0x800ECE84, 0x80097256)  # self-test case F: a banked body, `extern s16 <sym>` read signed
# (<sym> by vram, its name looked up: probe.sym_name)
# was ("rock_35", 0x800FE298, 0x800970AA) (T13.c4): W316 included src/shared/rock_05/func_800F0408.c, which declares
# `extern s16 D_800970AA;`, into rock_35's unit (C0554)
# was ("rock_35", 0x800FDD90, "D_800FE9A8") (T48): T36.c1 aliased propagated rock_05 members' D_800F4480 onto D_800FE9A8
# in rock_35's unit, so the planted TU `extern u16` collided with them and the plant rebuild went red
RODATA_I = ("rock_04", 0x800E9B30)  # self-test case I: a body banked via rodata, its carve and bank undone
# (T21.1: since T16.c2 I, M and F are chunks of role files, not src/shared files: the chunk, not a file, undone)
# was 0x800EA2A8 (T4.c2): later waves carved E9864..E98F4 around its row E9894; undoing a mid-run row splits the unit's
# .rodata (carve refuses non-contiguous; splat then drops jtbl_800E987C of asm func_800E9DFC), so I and M are the
# unit's first and last rodata rows (T21.c2)
RODATA_M = ("rock_04", 0x800ED3A4)  # case M: a second table in I's unit (T44.c1: merged carve, +4 pad), undone as I


def plant_s(saved, prog, tu, func, vram, end):
    words = bank.plant_words(prog, func, vram, end)
    _, seg_start, seg_vram = probe.yaml_layout(prog)
    off = seg_start + vram - seg_vram
    bank.put(saved, f"{ASM}/{prog}/nonmatchings/{tu}/{func}.s",
             ".set noat      /* allow manual use of $at */\n.set noreorder /* don't insert nops after branches */\n\n"
             f"nonmatching {func}, 0x{4 * len(words):X}\n\nglabel {func}\n"
             + "".join(f"    /* {off + 4 * k:X} {vram + 4 * k:08X} {struct.pack('<I', w).hex().upper()} */  .word 0x{w:08X}\n"
                       for k, w in enumerate(words)) + f"endlabel {func}\n")


def plant_unit(saved, unit_c, prog, members, wrap=None, tu=None):
    """Rewrite unit_c (a unit, or a role file of unit tu: pass tu) from its original text with each member's define block (line
    index i) -> INCLUDE_ASM (between wrap[func]'s (before, after) lines when given)."""
    if unit_c in saved and saved[unit_c] is not None:
        lines = saved[unit_c].decode().split("\n")
    else:
        lines = open(unit_c).read().split("\n")
    tu = tu or os.path.basename(unit_c)[:-2]
    for i, func in sorted(members, reverse=True):
        pre, post = (wrap or {}).get(func, ([], []))
        lines = lines[:i] + pre + [layout.asm_line(prog, tu, func)] + post + lines[i + 5:]
    bank.put(saved, unit_c, "\n".join(lines))


def body_of(prog, func):
    """func's body file (layout.locate) when it is a C definition, else ""."""
    at = layout.locate(prog, func, os.getcwd())
    return at[0] if at and not layout.ASM_RE.match(open(at[0]).read().split("\n")[at[1] - 1]) else ""


def body_span(prog, func):
    """(file, i, j): lines[i:j] of func's file (layout.locate) = its chunk, from the chunk's own `#include "common.h"`
    head (L-B: a role file keeps each moved body's header) to the definition's end; else None (self-test F, I, M)."""
    at, fb = layout.locate(prog, func, os.getcwd()), body_of(prog, func)
    if not fb:
        return None
    lines, i = open(fb).read().split("\n"), at[1] - 1
    k = i - 1
    while k >= 0 and lines[k] != '#include "common.h"' and not lines[k].startswith("}"):
        k -= 1
    return (fb, k, at[2]) if k >= 0 and lines[k] == '#include "common.h"' else None


def self_test():
    exe, ev, ename, etable, esrc = bank.exemplar()
    if not probe.plant_lookup("gate", TUDECL_F[0], TUDECL_F[2], "D"):
        return 1
    corpus_out = [f"{BUILD}/corpus/{n}.jsonl" for n in ("functions", "spans", "denominators")]
    real_j = "campaign/journal.jsonl"
    pre_src = {p: open(p, "rb").read() for p in glob.glob("src/**/*", recursive=True) if os.path.isfile(p)}
    pre_reg = open(bank.REGISTRY, "rb").read()
    pre_corpus = {p: open(p, "rb").read() for p in corpus_out}
    pre_j = open(real_j, "rb").read() if os.path.isfile(real_j) else None
    pre_cfg = {p: open(p, "rb").read() for p in carve_files(RODATA_I[0]) + carve_files(RODATA_M[0]) if p.startswith("config/") and os.path.isfile(p)}
    # asm/ as found (T35.c1): cases I and M re-split with their bodies INCLUDE_ASM, so splat writes their .s, and splat
    # never deletes a stale .s (the teardown re-split left them; th-optscan then scanned two extra functions, C0554)
    pre_asm = set(glob.glob(f"{ASM}/**/*.s", recursive=True))
    saved, fails, progs, pre_bin = {}, [], [], {}

    def fail(case):
        print(f"gate: control {case} failed")
        fails.append(case)

    try:
        cls = bank.dup_key(exe, ev)
        rows = {(r["prog"], int(r["vram"], 16)): r for r in map(json.loads, open(corpus_out[0]))}
        cu = {}
        for x in open(cards.C_UNITS):
            t = x.split()
            if len(t) >= 2:
                cu.setdefault(t[0], set()).add(t[1])
        mem = {}
        for m in sorted((m[0], int(m[1], 16)) for m in cls["members"]):
            r = rows.get(m)
            if r is None or m == (exe, ev) or not (m[0] == exe or m[0].startswith("rock_")):
                continue
            blk = bank.member_block(m[0], r["name"])
            if blk and r["tu"] in cu.get(m[0], ()):
                mem.setdefault(m[0], []).append((m[1], r, blk))
        ov = next((p for p in sorted(mem) if p.startswith("rock_")), None)
        fp, fv, fsv = TUDECL_F
        fsym = probe.sym_name(fp, fsv, "D")
        if len(mem.get(exe, [])) < 5 or ov is None or not mem.get(fp):
            raise RuntimeError(f"need 5 exe, 1 overlay, 1 {fp} c-unit members of the exemplar class with a define block")
        A, B, C, D, H = mem[exe][:5]
        G = mem[fp][0]
        Y = D  # case H: Y's define block (unplanted before the gate) precedes H's in their unit
        if Y[2][0] != H[2][0] or Y[2][1] > H[2][1]:
            raise RuntimeError("case H needs D's define block before H's in one unit")
        E = mem[ov][0]
        # cases J, K (tusync): overlay members whose unit gets a planted conflicting prototype of their own func (inert:
        # nothing calls it); K's unit also an indented copy of that prototype, which tusync (column-0 declarations only)
        # leaves: its edit makes the TU disagree and the unit stops compiling (typecheck refuses typedef/array plants)
        pool = [(p, m) for p in dict.fromkeys([ov, fp] + sorted(mem)) if p != exe for m in mem.get(p, [])
                if m not in (E, G)]
        J = pool[0] if pool else None
        busy = {E[2][0], G[2][0]} | ({J[1][2][0]} if J else set())
        K = next((x for x in pool if x[1][2][0] not in busy), None)
        if K is None:
            raise RuntimeError("cases J, K need two overlay members of the exemplar class in units apart from E's, G's")
        # case L (tusync, hash): J's plant; its draft reads the table at +1 (a relocated addend: the masked probe
        # matches) -> tusync's edit compiles, the bank attempt stops R5 hash red, restored; K's unit only when no other
        L = next((x for x in pool if x not in (J, K) and x[1][2][0] not in busy | {K[1][2][0]}), None) \
            or next((x for x in pool if x not in (J, K) and x[1][2][0] not in busy), None)
        if L is None:
            raise RuntimeError("case L needs a third overlay member of the exemplar class in a unit apart from E's, G's, J's")
        # case F (tudecl): a banked body whose `extern s16 <sym>` (read signed) meets a planted TU `extern u16 <sym>`
        fr = rows.get((fp, fv))
        # L-B: the body is a chunk of a role file (body_span); fu = that file
        fs = body_span(fp, fr["name"]) if fr else None
        fb = fu = fs[0] if fs else ""
        fl = open(fb).read().split("\n") if fb else []
        rest = "\n".join(fl[:fs[1]] + fl[fs[2]:]) if fs else ""
        if not fr or fr["state"] != "c" or not fs or f"extern s16 {fsym};" not in fl[fs[1]:fs[2]] or fsym in rest \
                or any(fsym in open(x).read() for x in declsync.unit_files(fp, [f"src/{fp}/{fr['tu']}.c"])
                       if x != fb):
            raise RuntimeError(f"case F needs {fp}:0x{fv:08X} banked as a chunk of {fb} with `extern s16 {fsym};`, "
                               f"no other mention of {fsym} in {fb} or its unit's other files")
        gwrap = {G[1]["name"]: (["#define arg0 1"], ["#undef arg0"])}  # case G: a TU macro eats the body's parameter
        # case I (rodata): a body banked via rodata; its carve undone (carve.uncarve_rodata) and its bank undone
        # case M (rodata, T44): RODATA_M, a second table merged after I's in one unit (+4 pad), undone the same way;
        # I re-gates first (pv order), M's carve then merges again with its pad
        rod = {}
        for case, (ip, iva) in (("I", RODATA_I), ("M", RODATA_M)):
            ir = rows.get((ip, iva))
            ib = (body_span(ip, ir["name"]) or ("",))[0] if ir else ""  # L-B: a chunk of a role file; iu = that file
            if not ir or ir["state"] != "c" or not ib:
                raise RuntimeError(f"case {case} needs {ip}:0x{iva:08X} banked as a chunk with a common.h head")
            rod[case] = (ip, iva, ir, ib, ib)
        ip, iva, ir, ib, iu = rod["I"]
        mp, mva, mr, mb, mu = rod["M"]
        progs = list(dict.fromkeys([exe, ov, fp, ip, mp, J[0], K[0], L[0]]))
        if K[1][2][0] in (fu, iu, mu) or L[1][2][0] in (fu, iu, mu) or J[1][2][0] in (iu, mu):
            raise RuntimeError("case K's or L's unit is F's, I's or M's, or J's is I's or M's")
        pre_bin = {p: bank.sha1(bank.bin_out(p)) for p in progs}
        for p in carve_files(ip) + carve_files(mp):
            saved.setdefault(p, open(p, "rb").read() if os.path.isfile(p) else None)
        carve.use_root(carve.ROOT)
        rtext, rec_im = {}, carve.read_record(carve.ROOT, ip)
        for case, (p, v, r, b, u) in rod.items():
            carve.uncarve_rodata(carve.ROOT, p, v)
            _, i, j = body_span(p, r["name"])  # located again: an earlier case's edit moved the lines
            ul = open(u).read().split("\n")
            rtext[case] = "\n".join(ul[i:j]) + "\n"
            bank.put(saved, u, "\n".join(ul[:i] + [layout.asm_line(p, r["tu"], r["name"])] + ul[j:]))
        # T9.c3 (C0592): a carved `jtbl` row of I's unit above the rows just uncarved (W322: 0x800E99EC, dispatcher
        # func_800ED808, C) leaves a hole in the unit's rodata, and the plant rebuild lost jtbl_800E98C0; it is uncarved
        # with them and its dispatcher planted INCLUDE_ASM as I's (no draft; the teardown restores both)
        rec0 = carve.read_record(carve.ROOT, ip)
        top = max(int(r[1], 16) for r in rec_im if r not in rec0)
        tail = [r for r in rec0 if r[0] == "jtbl" and r[2] == ir["tu"] and int(r[1], 16) > top]
        if tail:
            carve.regenerate(carve.ROOT, ip, [r for r in rec0 if r not in tail])
        for r in tail:
            dr = rows.get((ip, carve.jtbl_rows(ip)[int(r[1], 16)][1]))
            if dr and dr["state"] == "c":
                ds = body_span(ip, dr["name"])
                if not ds:
                    raise RuntimeError(f"case I/M fixture: {ip} {dr['name']} (table {r[1]}) not a chunk with a common.h head")
                ul = open(ds[0]).read().split("\n")
                bank.put(saved, ds[0], "\n".join(ul[:ds[1]] + [layout.asm_line(ip, dr["tu"], dr["name"])] + ul[ds[2]:]))
        left = [r for r in carve.read_record(carve.ROOT, ip) if r[0] in ("jtbl", "rodata") and r[-1] == ir["tu"]
                and int(r[1], 16) > top]
        print(f"gate: control fixture-IM {'ok' if not left else 'WRONG'} ({len(tail)} tail jtbl rows uncarved)")
        if left:
            raise RuntimeError(f"case I/M fixture: carved rows of {ip} {ir['tu']} above 0x{top:08X}: {left}")
        print("PROGRESS: stages 1/6", flush=True)
        for p in dict.fromkeys([ip, mp]):
            if bank.sh(["make", "-s", f"{BUILD}/split/{p}.stamp"], "gate-selftest"):
                raise RuntimeError(f"case I/M re-split of {p} red")
        # no plant_s: the uncarved table stays in the rodata piece and names the function's jlabels, which only splat's
        # own .s of the function (written by this re-split) defines
        # plant (C0054): define blocks -> INCLUDE_ASM of generated .s files; proven by the binaries' sha1
        groups = {exe: [A, B, C, D, H], ov: [E]}
        for prog, m in ((fp, G), J, K, L):
            groups.setdefault(prog, []).append(m)
        for prog, ms in groups.items():
            units = {}
            for v, r, (unit_c, i, _) in ms:
                plant_s(saved, prog, r["tu"], r["name"], v, int(r["end"], 16))
                units.setdefault((unit_c, r["tu"]), []).append((i, r["name"]))
            for (unit_c, tu), lst in units.items():  # L-B: unit_c is a role file of unit tu, not named after it
                plant_unit(saved, unit_c, prog, lst, gwrap, tu=tu)
        _, i, j = body_span(fp, fr["name"])
        ul = open(fu).read().split("\n")
        ftext = "\n".join(ul[i:j]) + "\n"
        plant_s(saved, fp, fr["tu"], fr["name"], fv, int(fr["end"], 16))
        bank.put(saved, fu, "\n".join(ul[:i] + [f"extern u16 {fsym};", layout.asm_line(fp, fr["tu"], fr["name"])]
                                       + ul[j:]))
        edef = next(d for d in declsync.definitions(open(esrc).read()) if d[0] == ename)
        pret = "u8" if declsync.norm(edef[1]) == "s32" else "s32"
        for (prog, (v, r, (unit_c, _, _))), extra in ((J, []), (K, [
                f"    {pret} {K[1][1]['name']}({edef[2]});"]), (L, [])):
            ul = open(unit_c).read().split("\n")
            i = ul.index(layout.asm_line(prog, r["tu"], r["name"]))
            bank.put(saved, unit_c, "\n".join(ul[:i] + [f"{pret} {r['name']}({edef[2]});"] + extra + ul[i:]))
        ktu = declsync.unit_files(K[0], [K[1][2][0]])
        ltu = declsync.unit_files(L[0], [L[1][2][0]])
        for p in progs:
            if bank.rebuild(p, "gate-selftest") or bank.sha1(bank.bin_out(p)) != pre_bin[p]:
                raise RuntimeError(f"plant rebuild of {p} red")
        print("PROGRESS: stages 2/6", flush=True)
        if bank.sh([sys.executable, "tools/mmx6/corpus.py", "--all"], "gate-selftest"):
            raise RuntimeError("corpus.py --all rc != 0 on the planted tree")
        rows = {(r["prog"], int(r["vram"], 16)): r for r in map(json.loads, open(corpus_out[0]))}
        if any(rows[(p, m[0])]["state"] != "include_asm" for p, m in ((exe, A), (exe, B), (exe, C), (exe, D), (exe, H),
                                                               (fp, G), (ov, E), (fp, (fv,)), (ip, (iva,)), (mp, (mva,)),
                                                               J, K, L)):
            raise RuntimeError("planted members not include_asm in the regenerated corpus")
        # D: its unit block back, its .s gone; the corpus still names it include_asm -> MISSING asm
        for unit_c in sorted({m[2][0] for m in (A, B, C, D, H)}):
            plant_unit(saved, unit_c, exe, [(m[2][1], m[1]["name"]) for m in (A, B, C, H) if m[2][0] == unit_c],
                       tu=next(m[1]["tu"] for m in (A, B, C, D, H) if m[2][0] == unit_c))
        os.remove(f"{ASM}/{exe}/nonmatchings/{D[1]['tu']}/{D[1]['name']}.s")
        if bank.rebuild(exe, "gate-selftest") or bank.sha1(bank.bin_out(exe)) != pre_bin[exe]:
            raise RuntimeError(f"D unplant rebuild of {exe} red")
        # packs
        shutil.rmtree(SELFTEST, ignore_errors=True)
        body = open(esrc).read()
        root, jp = os.path.join(SELFTEST, "waves"), os.path.join(SELFTEST, "journal.jsonl")
        cases = {}
        for case, prog, (v, r, (_, _, table)), name, mut in (
                ("A", exe, A, None, None), ("B", exe, B, "_w", None), ("C", exe, C, None, ("arg0[6]", "arg0[7]")),
                ("D", exe, D, None, None), ("E", ov, E, None, None), ("H", exe, H, None, None),
                ("G", fp, G, None, None), ("F", fp, (fv, fr, (None, None, None)), None, None),
                ("I", ip, (iva, ir, (None, None, None)), None, None), ("J", J[0], J[1], None, None),
                ("K", K[0], K[1], None, None), ("L", L[0], L[1], None, (f"{L[1][2][2]}[", f"({L[1][2][2]} + 1)[")),
                ("M", mp, (mva, mr, (None, None, None)), None, None)):
            func = r["name"]
            text = ftext if case == "F" else rtext[case] if case in rtext else \
                body.replace(ename, func + (name or "")).replace(etable, table)
            if case == "H":  # arity conflict: a 2-parameter prototype of Y, defined earlier in the unit with 1 -> cast drops it
                text = text.replace(f"void {func}(", f"void {Y[1]['name']}(s8* arg0, s32 arg1);\n\nvoid {func}(", 1)
            if mut:
                if mut[0] not in text:
                    raise RuntimeError(f"case {case}: no `{mut[0]}` in the body")
                text = text.replace(mut[0], mut[1], 1) if case == "C" else \
                    "\n".join(x.replace(mut[0], mut[1]) if not x.startswith("extern") else x for x in text.split("\n"))
            pack = os.path.join(root, "W0", f"{prog}_{func}")
            os.makedirs(pack)
            pv = f"{prog}:0x{v:08X}"
            with open(os.path.join(pack, "pack.json"), "w") as f:
                json.dump(dict(pv=pv, prog=prog, func=func, tu=r["tu"], words=r["words"]), f)
            write(os.path.join(pack, "draft.c"), text)
            cases[case] = (pv, r["words"])
        # lock: a second non-blocking acquire on a held program is refused
        fd = lock(exe)
        fd2 = lock(exe)
        if fd is None or fd2 is not None:
            fail("lock")
        for x in (fd, fd2):
            if x is not None:
                os.close(x)
        ksum = {p: file_sha(p) for p in ktu}
        lsum = {p: file_sha(p) for p in ltu}
        lines = []
        print("PROGRESS: stages 3/6", flush=True)
        rc, info = run("W0", root, jp, 3, True, lambda s: (print(s, flush=True), lines.append(s)))
        print("PROGRESS: stages 4/6", flush=True)
        words = sum(cases[k][1] for k in "ABEFHIJM")
        want = {"A": [f"BANKED {cases['A'][0]} {cases['A'][1]}"],
                "B": [f"RECOVERED {cases['B'][0]} R1 via define", f"BANKED {cases['B'][0]} {cases['B'][1]}"],
                "D": [f"GATE {cases['D'][0]} MISSING {ASM}/{exe}/nonmatchings/{D[1]['tu']}/{D[1]['name']}.s"],
                "E": [f"BANKED {cases['E'][0]} {cases['E'][1]}"],
                "F": [f"RECOVERED {cases['F'][0]} R2 via tudecl", f"BANKED {cases['F'][0]} {cases['F'][1]}"],
                "H": [f"BANKED {cases['H'][0]} {cases['H'][1]}"],
                "I": [f"RECOVERED {cases['I'][0]} R4 via rodata", f"BANKED {cases['I'][0]} {cases['I'][1]}"],
                "J": [f"LADDER {cases['J'][0]} tusync", f"RECOVERED {cases['J'][0]} R2 via tusync",
                      f"BANKED {cases['J'][0]} {cases['J'][1]}"],
                "K": [f"LADDER {cases['K'][0]} tusync"],
                "M": [f"RECOVERED {cases['M'][0]} R4 via rodata", f"BANKED {cases['M'][0]} {cases['M'][1]}"],
                "coverage": ["GATE W0 drafts 13 = banked 8 + failed 4 + no-verdict 1"],
                "wave": [f"WAVE W0 banked 8 ({words} instructions) of 13 drafts; recovered 6"]}
        for case, ls in want.items():
            if any(x not in lines for x in ls):
                fail(case)
        if not any(re.fullmatch(rf"RECOVERED {re.escape(cases['H'][0])} R[23] via cast", x) for x in lines):
            fail("H")
        # J: the tusync edit of its unit carried to the tree (apply-back); K: stopped R2, its TU files byte-exact
        if f"{declsync.norm(edef[1])} {J[1][1]['name']}({edef[2]});" not in open(J[1][2][0]).read().split("\n"):
            fail("J-apply")
        rc_k = {r["pv"]: r for r in journal.records(jp)}.get(cases["K"][0], {}) if os.path.isfile(jp) else {}
        if not any(x.startswith(f"STOPPED {cases['K'][0]} R2: ") for x in lines) or rc_k.get("label") != "R2" \
                or {p: file_sha(p) for p in ktu} != ksum or os.path.exists(layout.new_body(K[0], K[1][1]["name"])):
            fail("K")
        # L: its tusync attempt compiled and stopped R5 hash red (not a compile stop), then STOPPED R2, TU byte-exact
        lpv, lfn = cases["L"][0], L[1][1]["name"]
        li = lines.index(f"LADDER {lpv} tusync") if f"LADDER {lpv} tusync" in lines else len(lines)
        lr = next((x for x in lines[li:] if x.startswith(f"RECONCILE {lfn} ")
                   and not re.fullmatch(rf"RECONCILE {lfn} xkey \d+ accepted", x)), "")  # T2.c3: the verdict line
        rc_l = {r["pv"]: r for r in journal.records(jp)}.get(lpv, {}) if os.path.isfile(jp) else {}
        if not re.match(rf"RECONCILE {lfn} stopped R5: .*whole-binary hash red", lr) \
                or not any(x.startswith(f"STOPPED {lpv} R2: ") for x in lines[li:]) or rc_l.get("label") != "R2" \
                or {p: file_sha(p) for p in ltu} != lsum or os.path.exists(layout.new_body(L[0], lfn)):
            fail("L")
        # tusync with a header (T10.c3, planted tree under SELFTEST/hdr, bank.bank stubbed): a header reached from the
        # unit (u.c -> include/t.h -> mmx6/v.h) declares func compatibly -> r.c's stale prototype removed, none written,
        # the header untouched; a conflicting header -> `TUSYNC HEADER`, rc 1, nothing edited, no bank
        here, real_bank, banked, hroot = os.getcwd(), bank.bank, [], os.path.join(SELFTEST, "hdr")
        shutil.rmtree(hroot, ignore_errors=True)
        try:
            os.makedirs(hroot)
            os.chdir(hroot)
            bank.bank = lambda *a, **k: banked.append(a) or (0, "")
            hb, rsrc = "src/shared/P/func_T.c", "void func_T(s16);\nvoid g(void) {\n}\n"
            write("src/P/u.c", '#include "t.h"\n#include "r.c"\n')
            write("include/t.h", '#include "mmx6/v.h"\n')
            for case, vh in (("tusync-header", "void func_T(s32);\n"), ("tusync-header-conflict", "void func_T(s16 a);\n")):
                write(hb, "void func_T(s32 a) {\n}\n")
                write("src/P/r.c", rsrc)
                write("include/mmx6/v.h", vh)
                nb = len(banked)
                hrc, hout = tusync_step("P/func_T", "P", "func_T", "func_T", "u", hb, ["void func_T(s32 a) {\n}\n"],
                                        [], lambda s: None)
                r_now, v_now = open("src/P/r.c").read(), open("include/mmx6/v.h").read()
                ok = (hrc == 0 and len(banked) == nb + 1 and r_now == "void g(void) {\n}\n") if case == "tusync-header" \
                    else (hrc == 1 and hout == "TUSYNC HEADER include/mmx6/v.h:1 func_T" and len(banked) == nb
                          and r_now == rsrc and open(hb).read() == "void func_T(s32 a) {\n}\n")
                if not ok or v_now != vh:
                    fail(case)
        finally:
            bank.bank = real_bank
            os.chdir(here)
            shutil.rmtree(hroot, ignore_errors=True)
        # the call path of cast_fix on a planted text: an arity conflict on the draft's own call
        write(os.path.join(SELFTEST, "cast.c"), "M2C_UNK func_A();  /* extern */\nvoid f(void) { func_A(); }\n")
        if cast_fix(exe, os.path.join(SELFTEST, "cast.c"), "x/f.c:1: too few arguments to function `func_A'", "f") != \
                "M2C_UNK func_A();  /* extern */\nvoid f(void) { ((M2C_UNK (*)())func_A)(); }\n":
            fail("cast-call")
        # tudecl_fix on planted texts (T3.c3): a definition header as the TU spelling, a cast-dropped prototype
        # re-declared, the M2C_UNK prelude, the array view macro
        tb, to = os.path.join(SELFTEST, "b.c"), os.path.join(SELFTEST, "other.c")
        write(to, "#define M2C_UNK s32\nM2C_UNK func_C(void*);\nextern s8 D_Y;\nvoid func_B(s32 a) {\n}\n")
        tcall = "void f(void) { func_B(1); ((void (*)())func_C)(0); D_Y[1] = 0; }\n"
        tlog = "".join(f"{tb}:{i}: conflicting types for `{n}'\n{to}:{j}: previous declaration of `{n}'\n"
                       for i, j, n in ((1, 4, "func_B"), (2, 2, "func_C"), (2, 3, "D_Y")))
        tv = tudecl_fix(tb, "void func_B(s16 a);\nextern u8 D_Y[];\n" + tcall, tlog, "f",
                        "void func_B(s16 a);\nvoid func_C(s8* p);\nextern u8 D_Y[];\n" + tcall)
        tre = "#define M2C_UNK s32\nM2C_UNK func_C(void*);\n"
        if tv != ["void func_B(s32 a);\nextern s8 D_Y;\n" + tre + tcall,
                  "void func_B(s32 a);\n#define func_B ((void (*)(s16 a))func_B)\nextern s8 D_Y;\n"
                  "#define D_Y (*(u8 (*)[])&D_Y)\n" + tre + tcall + "#undef D_Y\n#undef func_B\n"]:
            fail("tudecl-call")
        recs ={r["pv"]: r for r in journal.records(jp)} if os.path.isfile(jp) else {}
        rc_c = recs.get(cases["C"][0], {})
        if not any(x.startswith(f"GATE {cases['C'][0]} fail ") for x in lines) or rc_c.get("verdict") != "fail" \
                or rc_c.get("label") in (None, "-", "none"):
            fail("C")
        gk = [mo.group(1) for x in lines
              for mo in [re.fullmatch(rf"STOPPED {re.escape(cases['G'][0])} R2: .*; error (.+)", x)] if mo]
        rc_g = recs.get(cases["G"][0], {})
        if len(gk) != 1 or gk[0] == "-" or rc_g.get("verdict") != "plumbing" or rc_g.get("label") != "R2" \
                or not rc_g.get("notes", "").endswith(f"; error {gk[0]}"):
            fail("G")
        if len(recs) != 13 or journal.check(jp, lambda s: None):
            fail("journal")
        iv = info["intervals"]
        s3 = sorted(iv.values())[:3]  # -j 3: the first three programs ran at once
        if len(iv) != len(progs) or max(a for a, _ in s3) >= min(b for _, b in s3):
            fail("overlap")
        if rc != 0:
            fail("rc")
    except (Exception, SystemExit) as e:
        print(f"gate: self-test {type(e).__name__}: {e}")
        fails.append("setup")
    finally:
        bank.restore(saved)
        for p in glob.glob("src/**/*", recursive=True):
            if os.path.isfile(p) and p not in pre_src:
                os.remove(p)
        for p, b in pre_src.items():
            if not os.path.isfile(p) or open(p, "rb").read() != b:
                with open(p, "wb") as f:
                    f.write(b)
        for d in sorted(glob.glob("src/**/", recursive=True), reverse=True):
            if not os.listdir(d):
                os.rmdir(d)
        with open(bank.REGISTRY, "wb") as f:
            f.write(pre_reg)
        for p, b in pre_corpus.items():
            with open(p, "wb") as f:
                f.write(b)
        for p in progs:
            if bank.sh(["make", "-s", f"{BUILD}/split/{p}.stamp"], "gate-selftest-teardown") \
                    or bank.rebuild(p, "gate-selftest-teardown"):
                fails.append(f"teardown-rebuild-{p}")
            for s in glob.glob(f"{ASM}/{p}/**/*.s", recursive=True):  # .s the self-test's re-splits created (T35.c1)
                if s not in pre_asm:
                    os.remove(s)
        bank.sh([sys.executable, "tools/mmx6/sig.py", "--rescan"], "gate-selftest-teardown")
    print("PROGRESS: stages 5/6", flush=True)
    # fail-closed: the tree is what it was
    if {p: sha1b(b) for p, b in pre_src.items()} != src_sums():
        fails.append("teardown-src")
    if open(bank.REGISTRY, "rb").read() != pre_reg:
        fails.append("teardown-registry")
    if any((open(p, "rb").read() if os.path.isfile(p) else None) != b for p, b in pre_cfg.items()):
        fails.append("teardown-config")
    if any(open(p, "rb").read() != b for p, b in pre_corpus.items()):
        fails.append("teardown-corpus")
    if (open(real_j, "rb").read() if os.path.isfile(real_j) else None) != pre_j:
        fails.append("teardown-journal")
    if any(not os.path.isfile(bank.bin_out(p)) or bank.sha1(bank.bin_out(p)) != h for p, h in pre_bin.items()):
        fails.append("teardown-binary")
    if glob.glob(os.path.join(cards.ISO, "gate-*")):
        fails.append("teardown-iso")
    fails += role_pass()
    print("PROGRESS: stages 6/6", flush=True)
    if fails:
        print(f"GATE CONTROL FAIL {','.join(fails)}")
        return 1
    print("GATE CONTROL OK")
    return 0


def role_pass():
    """Second self-test pass (T5): case A again (the exemplar class's first exe member with a define block) with its
    unit a layout.role_tree plant: the block planted INCLUDE_ASM in its role file (L-B: one include level below the
    plant), the gate banks the draft there
    (bank R2 via find_asm) and applies the role file back; then everything restored. [failed checks]."""
    exe, ev, ename, etable, esrc = bank.exemplar()
    corpus_out = [f"{BUILD}/corpus/{n}.jsonl" for n in ("functions", "spans", "denominators")]
    pre_sums, pre_reg, pre_bin = src_sums(), open(bank.REGISTRY, "rb").read(), bank.sha1(bank.bin_out(exe))
    pre_corpus = {p: open(p, "rb").read() for p in corpus_out}
    fails, saved, stack, snap = [], {}, contextlib.ExitStack(), None
    try:
        cls = bank.dup_key(exe, ev)
        rows = {int(r["vram"], 16): r for r in map(json.loads, open(corpus_out[0])) if r["prog"] == exe}
        cu = {t[1] for t in map(str.split, open(cards.C_UNITS)) if len(t) >= 2 and t[0] == exe}
        v, r = next((v, rows[v]) for v in sorted(int(m[1], 16) for m in cls["members"] if m[0] == exe)
                    if v != ev and v in rows and rows[v]["tu"] in cu and bank.member_block(exe, rows[v]["name"]))
        func, tu = r["name"], r["tu"]
        pre = bank.member_block(exe, func)  # L-B: the block lives in a role file; the plant adds an include level above
        role = stack.enter_context(layout.role_tree(exe, tu, os.getcwd()))
        snap = {p: open(p, "rb").read() for p in glob.glob("src/**/*", recursive=True) if os.path.isfile(p)}
        blk = bank.member_block(exe, func)
        if not blk or blk != pre or blk[0] not in declsync.unit_files(exe, [role]):
            raise RuntimeError(f"role-tree: {func}'s block {pre} not found again through {role} ({blk})")
        print(f"gate: role-tree pass on {tu} -> {role}")
        plant_s(saved, exe, tu, func, v, int(r["end"], 16))
        plant_unit(saved, blk[0], exe, [(blk[1], func)], tu=tu)
        if bank.rebuild(exe, "gate-selftest-role") or bank.sha1(bank.bin_out(exe)) != pre_bin:
            raise RuntimeError(f"role-tree plant rebuild of {exe} red")
        if bank.sh([sys.executable, "tools/mmx6/corpus.py", "--all"], "gate-selftest-role"):
            raise RuntimeError("corpus.py --all rc != 0 on the role-tree plant")
        r = next(x for x in map(json.loads, open(corpus_out[0])) if x["prog"] == exe and int(x["vram"], 16) == v)
        if r["state"] != "include_asm":
            raise RuntimeError(f"role-tree planted {func} is {r['state']}")
        root, jp = os.path.join(SELFTEST, "role", "waves"), os.path.join(SELFTEST, "role", "journal.jsonl")
        shutil.rmtree(os.path.join(SELFTEST, "role"), ignore_errors=True)
        pack, pv = os.path.join(root, "W1", f"{exe}_{func}"), f"{exe}:0x{v:08X}"
        os.makedirs(pack)
        with open(os.path.join(pack, "pack.json"), "w") as f:
            json.dump(dict(pv=pv, prog=exe, func=func, tu=tu, words=r["words"]), f)
        write(os.path.join(pack, "draft.c"), open(esrc).read().replace(ename, func).replace(etable, blk[2]))
        lines = []
        rc, _ = run("W1", root, jp, 1, False, lambda x: (print(x, flush=True), lines.append(x)))
        inc = f'#include "{os.path.relpath(layout.new_body(exe, func), os.path.dirname(blk[0]))}"'
        ok = (rc == 0 and f"BANKED {pv} {r['words']}" in lines and inc in open(blk[0]).read().split("\n")
              and open(f"src/{exe}/{tu}.c").read() == f'#include "{os.path.relpath(role, f"src/{exe}")}"\n')
        print(f"role-tree control A {'ok' if ok else 'FAIL'}: banked into {blk[0]} through {role}")
        if not ok:
            fails.append("role-A")
    except (Exception, SystemExit) as e:
        print(f"gate: role-tree pass {type(e).__name__}: {e}")
        fails.append("role-setup")
    finally:
        bank.restore(saved)
        if snap is not None:  # src/ back to the role-tree state, then the plant itself undone
            for p in glob.glob("src/**/*", recursive=True):
                if os.path.isfile(p) and p not in snap:
                    os.remove(p)
            for p, b in snap.items():
                if not os.path.isfile(p) or open(p, "rb").read() != b:
                    with open(p, "wb") as f:
                        f.write(b)
        try:
            stack.close()
        except layout.Refuse as e:
            print(f"gate: {e}")
            fails.append("role-restore")
        for d in sorted(glob.glob("src/**/", recursive=True), reverse=True):
            if not os.listdir(d):
                os.rmdir(d)
        with open(bank.REGISTRY, "wb") as f:
            f.write(pre_reg)
        for p, b in pre_corpus.items():
            with open(p, "wb") as f:
                f.write(b)
        if bank.rebuild(exe, "gate-selftest-role-teardown"):
            fails.append(f"role-teardown-rebuild-{exe}")
        bank.sh([sys.executable, "tools/mmx6/sig.py", "--rescan"], "gate-selftest-role-teardown")
    if src_sums() != pre_sums or open(bank.REGISTRY, "rb").read() != pre_reg \
            or bank.sha1(bank.bin_out(exe)) != pre_bin:
        fails.append("role-teardown")
    return fails


def install(tree):
    """Copy each fixture (FIXTURES/<repo path>) over tree/<repo path> when its bytes differ; the paths copied."""
    moved = []
    for d, _, names in sorted(os.walk(FIXTURES)):
        for n in sorted(names):
            src = os.path.join(d, n)
            rel = os.path.relpath(src, FIXTURES)
            dst = os.path.join(tree, rel)
            if not os.path.isfile(dst) or open(dst, "rb").read() != open(src, "rb").read():
                os.makedirs(os.path.dirname(dst), exist_ok=True)
                shutil.copyfile(src, dst)
                moved.append(rel)
    return moved


def fixture_progs():
    """The programs whose carve record is a fixture (rock_04; rock_07 since 3.4 T14.c9)."""
    d = os.path.join(FIXTURES, CONFIG_V)
    return sorted(n[len("carve."):-len(".txt")] for n in os.listdir(d) if n.startswith("carve.") and n.endswith(".txt"))


def pin_c_units(tree):
    """Drop from tree's config/c_units.txt, per fixture program, the TUs of live `opt` cuts its fixture record lacks
    (W324: rock_04 ED3A4, EBAA0; rock_07 F10A8): the Makefile builds every c_units TU, and the fixture yaml has no
    segment for them; their unit files (<tu>.c, <vram>.c) leave the tree too (rock_07's fixture F0994 unit holds the
    F10A8 body). The (prog, tu) pairs dropped."""
    rec = lambda p: [w for w in (ln.split("#", 1)[0].split() for ln in open(p)) if w]
    opts = lambda p: {r[3]: r[2] for r in rec(p) if r[0] == "opt" and len(r) >= 4}
    cut = []
    for prog in fixture_progs():
        fix = opts(os.path.join(FIXTURES, CONFIG_V, f"carve.{prog}.txt"))
        live = opts(f"{CONFIG_V}/carve.{prog}.txt")
        for tu in sorted(set(live) - set(fix)):
            cut.append((prog, tu))
            for n in (tu, f"{int(live[tu], 16):08X}"):
                f = os.path.join(tree, "src", prog, n + ".c")
                if os.path.isfile(f):
                    os.remove(f)
    cu = os.path.join(tree, "config", "c_units.txt")
    lines = open(cu).read().split("\n")
    keep = [ln for ln in lines if tuple(ln.split()[:2]) not in cut]
    if len(keep) != len(lines):
        with open(cu, "w") as f:
            f.write("\n".join(keep))
    return cut


def live_sums():
    """The live files the frozen run must leave alone."""
    ps = [bank.REGISTRY, "campaign/journal.jsonl"] + [p for p in carve_files(RODATA_I[0]) if p.startswith("config/")]
    return dict(src_sums(), **{p: (file_sha(p) if os.path.isfile(p) else None) for p in ps})


def frozen():
    """rc of self_test run in TREE with the fixtures installed (module doc)."""
    tree = os.path.abspath(TREE)
    before = live_sums()
    shutil.rmtree(tree, ignore_errors=True)
    try:
        propagate.make_tree(tree)
        for p in EXTRA:  # gate.snapshot copies them from cwd; make_tree has none (plateau reads docs/codegen-map)
            os.makedirs(os.path.join(tree, os.path.dirname(p)), exist_ok=True)
            subprocess.run(["cp", "-a", p, os.path.join(tree, os.path.dirname(p))], check=True)
        moved = install(tree)
        cut = pin_c_units(tree)
        moved += [f"config/c_units.txt {prog} {tu}" for prog, tu in cut]  # a dropped unit needs the --prep rebuild too
        print(f"gate: fixtures {len(moved)} files differ from the live tree"
              + (f"; c_units {' '.join(f'{p} {t}' for p, t in cut)} dropped" if cut else ""), flush=True)
        rc = subprocess.run([sys.executable, "tools/mmx6/gate_selftest.py", "--in-tree"] + (["--prep"] if moved else []),
                            cwd=tree).returncode
    finally:
        shutil.rmtree(tree, ignore_errors=True)
    if live_sums() != before:
        print("GATE CONTROL FAIL live-tree")
        return 1
    return rc


def in_tree(prep):
    """The run inside TREE (ROOT is the tree: this file is its copy); prep: each fixture program re-split, rebuilt,
    then corpus."""
    if os.sep + ".run" + os.sep not in ROOT + os.sep:
        print(f"gate: --in-tree refused outside a scratch tree ({ROOT})")
        return 2
    if prep and (any(bank.sh(["make", "-s", f"{BUILD}/split/{prog}.stamp"], "gate-selftest-prep")
                     or bank.rebuild(prog, "gate-selftest-prep") for prog in fixture_progs())
                 or bank.sh([sys.executable, "tools/mmx6/corpus.py", "--all"], "gate-selftest-prep")):
        print("gate: control fixture-prep red")
        print("GATE CONTROL FAIL fixture-prep")
        return 1
    return self_test()


if __name__ == "__main__":
    os.chdir(ROOT)
    sys.exit(in_tree("--prep" in sys.argv) if "--in-tree" in sys.argv else frozen())
