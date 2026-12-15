#!/usr/bin/env python3
"""symport.py -- port config/us/ to config/<v>/ by the version's word map (3.5b T3; adapted from mmx5's
tools/build/symport.py, whose docstring is the design).

usage: symport.py port|check|diff|fill --version <v> | compare --version <v> [--prog p] [--self-test] | identity
       | --self-test   (v: eu, jp)

Ported files: exactly what the Makefile reads through $(CONFIG_V): config/us/<prog>.yaml, symbols.<prog>.txt and
carve.<prog>.mk, plus identity.<prog>.txt (identity below; ported like symbols, read by the version link) (per-unit CFLAGS keyed by unit name: copied, path components `us` -> <v>). Everything else in
config/us/ stays US-only. T1's config/<v>/check.*.sha, cue.txt and medium.sha1 are never written, deleted or extra.

port: each US address moves by the offset of the config/oracle.<v>.map.tsv run that holds it, keyed by (program, US
vram) (overlays share vrams). A run of one word proves nothing (mmx5's JP 0x14 trap): runs under 2 words are dropped,
so an address only such a run covers goes to the gap rules or a manual row. Runs are clipped to their member (runs reach
into ROCK_X6.BIN sector padding, cookbook C0625). A run proves an address it holds with at least two of its words
from there on; its last word, or its exclusive end (inside no run), only when its offset carries on (the next run has
the same offset, or there is none): next to an offset change the version deleted or inserted words there (3.5b T3,
JP rock_09/20/24/38; mmx5's plain run-end rule ported deleted functions onto their successors). A gap between two
runs of one offset becomes a run of that offset when every word is equal, or is a US pointer that ports to the version
word, or is a lui and its first lo user (or a jal) whose US value ports to the version one, opcode and registers equal
(least fixpoint). A run's trailing zero words prove nothing unless a run of its offset follows (zero_tails, 3.5b
T4.c3). The bss row's vram never ports by a run (fill: header). A version yaml gets symbol_name_format
`<v>_$VRAM` (and _no_rom), so the version's splat never defines a US-spelled name (T4.c3). port, check and diff print
`symport: <v>: <g> gaps proven (<w> words), <k> left, <o> runs under 2 words dropped`. Names keep US identity (unit names stay); comments are kept
verbatim, plus one generated header line. What no run covers goes to config/<v>/<stem>.manual.txt (<stem>: the file
name less its suffix), one row per key `<key>\\t<US value>\\t<V value or ->\\t# <why>`; a filled value is used (it wins
over the run), nothing is guessed. A list row or symbol line with an unfilled key is left out; an unfilled scalar is
written `<key>: SYMPORT-MANUAL  # <manual file>`. A rewrite keeps every hand value and hand comment; a filled row no
longer needed is kept and printed `stale`, an unfilled one is dropped. A version-only row has US value `-`: symbols
`(func|D)_<v>_<ADDR8>\\t-\\t<vram>` (ADDR8 = that version vram) is appended under `// <v>-only symbols:`; yaml
`<seg>.only:<type>[:<name>]\\t-\\t<rom>` is placed in <seg>'s list. Last line of port, check and diff:
`symport: <v>: <s> symbols ported, <m> manual, <d> functions differ (<c> c, <a> asm)`
(s: symbol lines written to symbols.*.txt; m: manual rows needed; d: US functions no single map run covers, the
functions being the type:func symbols of config/us/symbols.<prog>.txt in their own program, extent `size:` else to
the next symbol or the subsegment end; c/asm by the type of the US subsegment that holds them).
check: re-ports in memory and compares with config/<v>/ (manual files and T1's files not compared). One refusal line
per differing, missing or extra file, exit 1; else `symport: <v>: config/<v>/ current`, exit 0; then the summary line.
diff: the functions no single run covers, by program (`  <prog>\\t<vram>\\t<name>\\t<c|asm>`), then the summary line.
fill: writes evidence values into the `-` cells of config/<v>/*.manual.txt, every other line kept; then run port. A
symbols vram row takes the one value all ported US reference sites into [its address, the next US symbol) give
(lui pair, gp-relative op, jal to code, aligned word; target value minus the site's offset), why `# <V> from <n>
reference sites (fill)`, unless another US symbol's run port is that value (a deleted function's table slot holds its
successor); a `no unit` row left takes the value its name has in the generated file of a program whose US
segment holds the address (all such agreeing; `# <V> of <name> in <progs> (fill: owner)`); a yaml list row the
same for its vram, written as that vram's version rom; gp_value, bss_size and the
bss start come from the ports of the US __start pairs and the header (asserted: the bss end is the version's
stage-slot base, EXPECT_BASE). Last line
`symport: <v>: fill: <f> rows filled, <u> left (<file> <f>/<u>, ...)`.
compare: per FUNC symbol of the built ELF (build/<v>/<prog>.elf; range st_size, else to the next function or the
section end), the built bytes against the retail file (extracted/<v>/iso/<exe>, rock/NN.bin) at the section's load
address. `symport: <v>: compare <p>: <n> functions, <i> identical, <d> differ (<l> on the diff list, <u> not)`, one
line per unlisted differing function `prog vram name <w> words class` (imm: same opcode and registers, immediate only;
addr: a relocated word or a j/jal target; code: anything else; the worst word wins), then `data: <k> words differ
outside functions`. On the diff list: a non-identical row (reloc-only, constant, code) of
docs/ops/multi-version/<v>.diff.tsv whose (program, version vram) is the function's (3.5b T4.c8). Last line
`compare: <v>: <n> differ, <k> explained, <u> unexplained`. Exit 1 when an unlisted function differs. Stops naming the build command when build/<v>/ is
missing. Then the symbol proof of each program (symbol_proof, 3.5b T5.c3 main, T6.c3 overlays): every symbol of
build/<v>/<prog>.elf against a primary (a `*_<v>_<ADDR8>` name's spelled address; by the name's US value oracle.<v>.functions.tsv, <v>.diff.tsv or
the fill's or the proven map port) or >= 2 retail reference sites; an overlay's names another program owns (main's,
another overlay's) against the owner's ELF (`as main`, `as overlay`); `symport: <v>: symbols <prog>: <n> checked,
primary .., sites .., sites over primary .., single-site .., unproven .., mismatch .., linker ..[, as main ..]`, one
line per symbol not plainly proven, then `symport: <v>: symbols: <n> programs, ..` the totals; exit 1 on a mismatch. compare --self-test: the control on the real build (one identical and one listed function, one word flipped
in memory each, per program that has one; each case must be caught in some program); last line
`symport: compare control OK`; then a map-proven function moved +0x14 must come out a mismatch, in main and in the
first overlay that has one (`symport: symbols control OK`).
identity (3.5b T3.c2): C names a US address (`func_<ADDR8>`, `D_<ADDR8>[_suffix]`, `jtbl_<ADDR8>`) while a version's
splat and the Makefile's PROVIDE name by the version address. Every such name a program's C units use (their
#include closure by layout.includers plus the include/ headers it reaches; comments, strings, NON_MATCHING drafts and
a name inside its own #define..#undef span left out, 3.5b T4.c5) with no row yet (in symbols.<prog>.txt or identity.<prog>.txt) gets `name = <its US
address>;` (func_: `// type:func`) for program main (main's range: exe start to the lowest overlay base) or its own
program, so port carries it to the version address with the US name. Rows split (3.5b T3.c3: US splat reads symbols
rows, and a D_/jtbl_ row inside a text subsegment or a second name at one vram changes the US asm): a plain
func_<ADDR8> at a US function start (`glabel` under asm/us/<prog>/ or an STT_FUNC of build/us/<prog>.elf no asm line covers, so
identity runs where the US build is: the container) inside the program's segment and unnamed there -> the `// symport identity` block of symbols.<prog>.txt;
every other row (D_, jtbl_, suffixed or second names, func_ off a start, outside the segment) ->
config/us/identity.<prog>.txt, which US splat never reads. One below the exe start or past RAM is version-independent
(skipped). Line `symport: identity: <n> rows added: <s> symbols ..., <i> identity (<kind> <k>, ...); ...`. port and check
print `symport: <v>: identity: <n> rows missing in config/us/`; check refuses (exit 1) when n > 0.
--self-test: invented fixtures in tools/mmx6/fixtures/symport/ (no game data): five plants (a hand edit of a generated
file, a wrong ported value, a symbol only a one-word run covers, a C name with no identity row, a D_ identity row at a
US function start, which must land in identity.<prog>.txt, never symbols) must be caught, then a clean control; last line
`symport: control OK`.

Not derived by the run rule (fixed by format, asserted): file offset 0 and the file end map to the version file's; an
overlay segment's vram is its member base. Overlay version vram = member base + (archive offset - member TOC start)
(tools/mmx6/rock.py read_toc). Member bases are read from the version exe at the ported sites of the US loadmap rule
(config/us/loadmap.txt `# site` lines: the word there is jal BinSeek, a1 at its delay slot evaluated back through
lui/ori/addiu/lw as tools/mmx6/loadmap.py eval_reg) and asserted against EXPECT_BASE (3.5b T2's measured shifts).
Inputs: config/ and extracted/ only; extracted files are checked against their check lists (sha1).
"""
import argparse
import bisect
import hashlib
import os
import re
import shutil
import struct
import sys
from collections import namedtuple
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import layout  # noqa: E402
import rock  # noqa: E402

FIXTURES = HERE / "fixtures" / "symport"
SRC = "us"
VERSIONS = ("eu", "jp")
MAIN = "main"
HDR = 0x800
BINSEEK = 0x80016858  # tools/mmx6/loadmap.py BINSEEK
A1 = 5
# Member bases by US base (3.5b T2 classify.py rebase, docs/ops/multi-version.md "Load addresses"): the stage slot
# (rock_02..32) loads +0x48 in EU, +0x1630 in JP; every rock_00/01/33..58 function measured +0 in both.
EXPECT_BASE = {"eu": {0x801EA000: 0x801EA000, 0x800FA000: 0x800FA000, 0x800E9860: 0x800E98A8},
               "jp": {0x801EA000: 0x801EA000, 0x800FA000: 0x800FA000, 0x800E9860: 0x800EAE90}}
SCAN_LO_OPS = {0x09, 0x0D, 0x20, 0x21, 0x23, 0x24, 0x25, 0x28, 0x29, 0x2B, 0x32, 0x3A}  # mmx5 symport (lui lo users)
GP_OPS = SCAN_LO_OPS - {0x0D}  # gp-relative loads, stores and addiu; ori off gp is no address
MANUAL = "SYMPORT-MANUAL"
HEX = r"0x[0-9A-Fa-f]+"
T1_FILE = re.compile(r"check\..+\.sha|cue\.txt|medium\.sha1")  # T1's config/<v>/ files: never ours
MASK = 0xFFFFFFFF


class Stop(Exception):
    pass


def h(v):
    return f"0x{v:X}"


def h8(v):
    return f"{v:08X}"


def rel(p):
    return str(Path(p).relative_to(ROOT))


def s16(v):
    return v - 0x10000 if v & 0x8000 else v


def phase_scratch(root):
    """The open phase's temp folder (as tools/run.sh: `# Phase <id>` line 1 of PHASE_PLAN.md), else .run (no plan)."""
    try:
        line = (root / "phase-ends/current/PHASE_PLAN.md").read_text().split("\n", 1)[0]
    except OSError:
        line = ""
    m = re.match(r"#\s*Phase\s+([A-Za-z0-9._-]+)", line)
    return root / ".run" if not m or m.group(1) in (".", "..") else root / ".run" / m.group(1)


# ---------------------------------------------------------------- the world: programs, runs, words

# One program's file on both sides. vram = vram0 + rom - hdr (rom: offset in the program's file); the program's file
# sits at us_off / v_off in its blob (main: the exe, 0; rock_NN: ROCK_X6.BIN, the member's TOC start).
Prog = namedtuple("Prog", "us_vram0 v_vram0 hdr us_off v_off us_size v_size blob")


class World:
    """runs: unit -> [(US vram, words, version rom at that vram)]; progs: unit -> Prog; words: version -> blob ->
    bytes. Runs under `min_words` words are dropped (a one-word run proves nothing)."""

    def __init__(self, runs, progs, words=None, *, tag, min_words=2):
        self.tag = tag  # the target version upper-cased, in every why written to config/<v>/
        self.progs = progs
        self.words = words or {}
        self.dropped = sum(1 for rs in runs.values() for r in rs if r[1] < min_words)
        self.runs = {u: sorted(r for r in rs if r[1] >= min_words) for u, rs in runs.items()}
        self.map_runs = {u: list(r) for u, r in self.runs.items()}  # the word map's runs; runs adds proven gaps
        self.trimmed = set()  # (unit, US vram): runs cut back to their last nonzero word (zero_tails)
        self.zero_tails(min_words)
        bases = [p.us_vram0 for u, p in progs.items() if u != MAIN]
        self.main_end = min(bases) if bases else 1 << 32  # main's bss ends where the lowest overlay slot starts

    def zero_tails(self, min_words):
        """A run's trailing zero words prove no offset (any shift of zeros matches) unless a run of the same offset
        follows: such a run ends one word past its last nonzero US word and its end no longer carries (3.5b T4.c3: main's last EU
        run 0x8006D5F0-0x8008EFB4 +0x4C ends in 335 zero words from 0x8008EA78; D_8008EAB0, D_8008EAFC, g_enemies are +0x48)."""
        for u, rs in self.runs.items():
            if u not in self.progs:
                continue
            out = []
            for i, r in enumerate(rs):
                n = r[1]
                if not (i + 1 < len(rs) and rs[i + 1][2] - rs[i + 1][0] == r[2] - r[0]):
                    while n and self.word(SRC, u, self.us_rom(u, r[0] + 4 * (n - 1))) == 0:
                        n -= 1
                    n += n < r[1]  # one zero word kept: the last nonzero word keeps its two words of evidence
                if n == r[1]:
                    out.append(r)
                elif n >= min_words:
                    out.append((r[0], n, r[2]))
                    self.trimmed.add((u, r[0]))
            self.runs[u] = out

    def us_rom(self, unit, va):
        p = self.progs[unit]
        return va - p.us_vram0 + p.hdr

    def v_rom(self, unit, vv):
        p = self.progs[unit]
        return vv - p.v_vram0 + p.hdr

    def in_us(self, unit, va):
        p = self.progs.get(unit)
        return p is not None and p.us_vram0 <= va <= p.us_vram0 + p.us_size - p.hdr

    def word(self, version, unit, rom):
        """The retail word of `unit`'s file at offset `rom` in `version`, or None."""
        p = self.progs[unit]
        b = self.words.get(version, {}).get(p.blob)
        size, off = (p.us_size, p.us_off) if version == SRC else (p.v_size, p.v_off)
        if b is None or not 0 <= rom <= size - 4:
            return None
        return struct.unpack_from("<I", b, off + rom)[0]

    def run_of(self, unit, v):
        """The run that proves (unit, v): it holds v with at least two of its words from v on, or v is its last word
        or exclusive end and its offset carries on (the next run has the same offset, or there is none); else None.
        A run's last word or end next to an offset change is one word or none of evidence: there the version
        deleted or inserted words (JP rock_09/38 deleted functions, rock_20/24 moved and inserted ones, 3.5b T3)."""
        rs = self.runs.get(unit, ())
        for i, r in enumerate(rs):
            if r[0] <= v < r[0] + 4 * r[1]:
                return r if r[0] + 4 * r[1] - v >= 8 or self.carries(unit, rs, i) else None
        for i, r in enumerate(rs):
            if v == r[0] + 4 * r[1]:
                return r if self.carries(unit, rs, i) else None
        return None

    def carries(self, unit, rs, i):
        if (unit, rs[i][0]) in self.trimmed:  # its zero tail was cut: nothing proves the offset past it
            return False
        return i + 1 == len(rs) or rs[i + 1][2] - rs[i + 1][0] == rs[i][2] - rs[i][0]

    def weak(self, unit, v):
        """v is a run's last word or exclusive end next to an offset change or a cut zero tail (run_of refuses it)."""
        return any(r[0] + 4 * r[1] - v in (0, 4) for r in self.runs.get(unit, ()))

    def _at(self, unit, r, v):
        vrom, p = r[2] + v - r[0], self.progs[unit]
        if not 0 <= vrom <= p.v_size:
            return f"{unit} {h8(v)}: port {h(vrom)} outside the {self.tag} file"
        return p.v_vram0 + vrom - p.hdr, vrom

    def port(self, unit, v):
        """US (unit, vram) -> (version vram, version rom) or a str why."""
        r = self.run_of(unit, v)
        if r is None:
            p = self.progs[unit]
            if p.hdr == 0 and v == p.us_vram0:  # an overlay's file offset 0 is its member base (by format)
                return p.v_vram0, 0
            return f"{unit} {h8(v)} in no run" + (" (a run's last word or end; its offset changes)"
                                                    if self.weak(unit, v) else "")
        return self._at(unit, r, v)

    def gap_port(self, unit, v):
        """US (unit, vram) in a gap between two runs of one offset -> (target vram, target rom) by that offset, or None.
        A candidate only: a gap or fill rule accepts it on byte evidence."""
        rs = self.runs.get(unit, ())
        lo = [r for r in rs if r[0] + 4 * r[1] <= v]
        hi = [r for r in rs if r[0] > v]
        if not lo or not hi or lo[-1][2] - lo[-1][0] != hi[0][2] - hi[0][0]:
            return None
        p = self._at(unit, lo[-1], v)
        return None if isinstance(p, str) else p

    def gap_words(self, v, unit, va, off):
        """(US word, target word) at (unit, va) and the gap offset, either None outside the files."""
        return self.word(SRC, unit, self.us_rom(unit, va)), self.word(v, unit, va + off)

    def ports_to(self, unit, uv, tv):
        """US address `uv` (exe range by main's runs, overlay range by `unit`'s own) ports to target address `tv`."""
        units = [u for u in dict.fromkeys((MAIN, unit)) if self.in_us(u, uv)]
        return any(not isinstance(p, str) and p[0] == tv for p in (self.port(u, uv) for u in units))

    def gap_word_proven(self, v, unit, va, off):
        """US word at (unit, va) against the target word at the gap offset: equal, or a US pointer that ports to it."""
        uw, tw = self.gap_words(v, unit, va, off)
        if uw is None or tw is None:
            return False
        return uw == tw or self.ports_to(unit, uw, tw)

    def gap_pairs_proven(self, v, unit, s, e, off):
        """US vrams in [s, e) proven by shape: a lui and its first lo user whose US value ports to the target pair's, or
        a jal whose US target ports to the target jal's; opcode and registers equal."""
        out = set()
        for a in range(s - 32, e, 4):
            uw, tw = self.gap_words(v, unit, a, off)
            if uw is None or tw is None or uw >> 16 != tw >> 16:
                continue
            if uw >> 26 == 0x03:
                hi = a & 0xF0000000
                if self.ports_to(unit, hi | (uw & 0x3FFFFFF) << 2, hi | (tw & 0x3FFFFFF) << 2):
                    out.add(a)
                continue
            if uw >> 26 != 0x0F:
                continue
            rt = (uw >> 16) & 31
            for j in range(1, 9):
                ul, tl = self.gap_words(v, unit, a + 4 * j, off)
                if ul is None or ul >> 26 not in SCAN_LO_OPS or (ul >> 21) & 31 != rt:
                    continue
                if tl is not None and ul >> 16 == tl >> 16 and \
                        self.ports_to(unit, pair_value(uw, ul), pair_value(tw, tl)):
                    out |= {a, a + 4 * j}
                break
        return out

    def prove_gaps(self, v):
        """Adds as a run each gap between two equal-offset map runs whose every word is proven, to a least fixpoint.
        -> (gaps proven, words proven, equal-offset gaps left)."""
        gaps = [(u, lo[0] + 4 * lo[1], hi[0], lo[2] - lo[0]) for u, rs in self.map_runs.items()
                for lo, hi in zip(rs, rs[1:]) if lo[2] - lo[0] == hi[2] - hi[0] and lo[0] + 4 * lo[1] < hi[0]]
        proven = set()
        while True:
            new = set()
            for g in gaps:
                if g in proven:
                    continue
                pairs = None
                for a in range(g[1], g[2], 4):
                    if self.gap_word_proven(v, g[0], a, g[3]):
                        continue
                    if pairs is None:
                        pairs = self.gap_pairs_proven(v, *g)
                    if a not in pairs:
                        break
                else:
                    new.add(g)
            if not new:
                break
            proven |= new
            for u, s, e, off in new:
                self.runs[u] = sorted(self.runs[u] + [(s, (e - s) // 4, s + off)])
        return len(proven), sum((e - s) // 4 for _, s, e, _ in proven), len(gaps) - len(proven)

    def loc(self, prog, rom):
        """US rom of `prog`'s file -> (unit, US vram), or a str why. File start/end are handled by port_rom."""
        p = self.progs[prog]
        if p.hdr <= rom < p.us_size:
            return prog, p.us_vram0 + rom - p.hdr
        return f"{prog} rom {h(rom)} outside the US file"

    def port_rom(self, prog, rom):
        """US rom of `prog`'s file -> version rom, or a str why."""
        p = self.progs[prog]
        if rom == 0:
            return 0
        if rom == p.us_size:
            return p.v_size
        lc = self.loc(prog, rom)
        if isinstance(lc, str):
            return lc
        q = self.port(*lc)
        return q if isinstance(q, str) else q[1]


def pair_value(lui, lo_word):
    """The address a lui and its lo user form: ori zero-extends, the others sign-extend."""
    lo = lo_word & 0xFFFF
    return ((lui & 0xFFFF) << 16 | lo) if lo_word >> 26 == 0x0D else ((lui & 0xFFFF) << 16) + s16(lo) & MASK


def read_runs(path):
    lines = Path(path).read_text().splitlines()
    cols = "# unit\tretail_vram\twords\tbuild_file\tbuild_address"
    if cols not in lines:
        raise Stop(f"{path}: no `{cols}` header (the word map contract changed)")
    runs = {}
    for ln in lines:
        if ln and not ln.startswith("#"):
            u, rv, n, _, ba = ln.split("\t")
            runs.setdefault(u, []).append((int(rv, 16), int(n), int(ba, 16)))
    for u, rs in runs.items():  # (unit, vram) keys: a duplicate or overlap within a unit stops
        rs.sort()
        for a, b in zip(rs, rs[1:]):
            if a[0] + 4 * a[1] > b[0]:
                raise Stop(f"{path}: {u} runs {h8(a[0])} and {h8(b[0])} overlap")
    return runs


def convert_runs(raw, progs, path):
    """Map runs (build_address: main a version vram, rock_NN a ROCK_X6.BIN offset) -> (US vram, words, version rom),
    clipped to the program's file on both sides (C0625: runs reach into the archive's sector padding)."""
    out = {}
    for u, rs in raw.items():
        p = progs.get(u)
        if p is None:
            raise Stop(f"{path}: unit {u} has no program (no loadmap base or no member)")
        for rv, n, ba in rs:
            vrom = ba - p.v_vram0 + p.hdr if u == MAIN else ba - p.v_off
            urom = rv - p.us_vram0 + p.hdr
            if urom < p.hdr or vrom < p.hdr:
                raise Stop(f"{path}: {u} run {h8(rv)} starts outside its program (US rom {h(urom)}, {h(vrom)})")
            out.setdefault(u, []).append((rv, max(0, min(n, (p.us_size - urom) // 4, (p.v_size - vrom) // 4)), vrom))
    return out


def tsv(path):
    rows = [r.split("\t") for r in Path(path).read_text().splitlines() if r and not r.startswith("#")]
    return [dict(zip(rows[0], r)) for r in rows[1:]]


def main_exes():
    """version -> the boot executable's disc name (config/versions.tsv serial joined to config/discs.tsv)."""
    serial = {r["version"]: r["serial"] for r in tsv(ROOT / "config" / "versions.tsv")}
    exe = {r["serial"]: r["executable"] for r in tsv(ROOT / "config" / "discs.tsv")}
    return {v: exe[s] for v, s in serial.items() if s in exe}


def check_dir(v):
    return ROOT / "config" if v == SRC else ROOT / "config" / v


def read_sha(path):
    if not path.is_file():
        raise Stop(f"{rel(path)} not found (the version's check list, 3.5b T1)")
    return path.read_text().split()[0]


def exe_header(b, name):
    if b[:8] != b"PS-X EXE":
        raise Stop(f"{name}: no PS-X EXE header")
    pc0, _gp0, t_addr, t_size = struct.unpack_from("<4I", b, 0x10)
    if len(b) != t_size + HDR:
        raise Stop(f"{name}: size {h(len(b))} is not t_size {h(t_size)} + header")
    return {"pc0": pc0, "t_addr": t_addr, "t_size": t_size}


def read_loadmap(path):
    """config/us/loadmap.txt -> ({member: US base}, [(site, US base, [members])]); every site's members share it."""
    bases, sites = {}, []
    for ln in path.read_text().splitlines():
        if m := re.match(r"# site (0x[0-9A-Fa-f]+) : base (0x[0-9A-Fa-f]+), members ([\d,]+)$", ln):
            sites.append((int(m.group(1), 16), int(m.group(2), 16), [int(x) for x in m.group(3).split(",")]))
        elif m := re.match(r"(\d+) (0x[0-9A-Fa-f]+) \w+ ", ln):
            bases[int(m.group(1))] = int(m.group(2), 16)
    if not sites:
        raise Stop(f"{rel(path)}: no `# site` lines (the loadmap contract changed)")
    for s, b, ms in sites:
        for m in ms:
            if bases.get(m) != b:
                raise Stop(f"{rel(path)}: member {m} base {h8(bases.get(m, 0))} is not site {h8(s)}'s {h8(b)}")
    return bases, sites


def exe_eval(word, start, reg):
    """Constant value of `reg` at `start` from lui/ori/addiu/lw chains (lw -> the exe word it loads), as
    tools/mmx6/loadmap.py eval_reg, read through `word(vram)`; None when not derivable."""
    if reg == 0:
        return 0
    for a in range(start, start - 0x80, -4):
        w = word(a)
        if w is None:
            return None
        op, rs, rt, rd, imm, fn = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31, w & 0xFFFF, w & 63
        if (op == 0 and fn in (0x21, 0x25) and rd == reg) or (op in (0x09, 0x0D, 0x0F, 0x23, 0x25) and rt == reg):
            break
    else:
        return None
    if op == 0x0F:
        return (imm << 16) & MASK
    b = exe_eval(word, a - 4, rs) if op in (0x09, 0x0D, 0x23) else None
    if b is None:
        return None
    if op == 0x0D:
        return b | imm
    if op == 0x09:
        return (b + s16(imm)) & MASK
    return word((b + s16(imm)) & MASK)


def derive_bases(wm, vword, sites, expect, binseek=BINSEEK):
    """-> {member: version base}. Each US loadmap site ports (a run, or the equal-offset gap around it: the jal and a1
    reads below check it); the version word there must be jal <BinSeek's port>; a1 at the delay slot is evaluated back
    through lui/ori/addiu/lw; the value must be `expect`[US base], else a loud stop."""
    T = wm.tag
    bs = wm.port(MAIN, binseek)
    if isinstance(bs, str):
        raise Stop(f"BinSeek {h8(binseek)}: {bs}")
    out = {}
    for site, us_base, members in sites:
        p = wm.port(MAIN, site)
        if isinstance(p, str):
            p = wm.gap_port(MAIN, site)
            if p is None:
                raise Stop(f"loadmap site {h8(site)}: in no run and no equal-offset gap")
        vs, wd = p[0], vword(p[0])
        if wd is None or wd >> 26 != 3 or ((vs + 4) & 0xF0000000) | ((wd & 0x3FFFFFF) << 2) != bs[0]:
            raise Stop(f"{T} exe at the ported site {h8(vs)} (US {h8(site)}) is no jal {h8(bs[0])} (BinSeek)")
        val = exe_eval(vword, vs + 4, A1)
        if val is None:
            raise Stop(f"{T} exe: a1 at the ported site {h8(vs)} (US {h8(site)}) is not a constant")
        if val != expect.get(us_base):
            raise Stop(f"site {h8(site)}: {T} member base {h8(val)} for US {h8(us_base)}, expected "
                       f"{h8(expect.get(us_base, 0))} (3.5b T2 measured shift): base mismatch")
        for m in members:
            out[m] = val
    return out


def build_world(v):
    """The real world for version `v` from config/ and extracted/: headers, TOCs, member bases (asserted), runs."""
    exe = main_exes()
    if v not in exe:
        raise Stop(f"version {v} has no row in config/versions.tsv joined to config/discs.tsv")
    data, hdrs, tocs = {}, {}, {}
    for ver in (SRC, v):
        x = ROOT / "extracted" / ver
        for f in (f"iso/{exe[ver]}", "iso/ROCK_X6.BIN"):
            if not (x / f).is_file():
                raise Stop(f"{rel(x / f)} not found: run `make extract VERSION={ver}` on the host (cookbook C0624)")
        data[ver] = {"main": (x / "iso" / exe[ver]).read_bytes(), "rock": (x / "iso" / "ROCK_X6.BIN").read_bytes()}
        hdrs[ver] = exe_header(data[ver]["main"], exe[ver])
        try:
            tocs[ver] = rock.read_toc(data[ver]["rock"])
        except ValueError as e:
            raise Stop(f"extracted/{ver}/iso/ROCK_X6.BIN: {e}") from None
        chk = check_dir(ver)
        if hashlib.sha1(data[ver]["main"]).hexdigest() != read_sha(chk / f"check.{exe[ver]}.sha"):
            raise Stop(f"extracted/{ver}/iso/{exe[ver]}: sha1 differs from {rel(chk)}/check.{exe[ver]}.sha")
        for m in tocs[ver]:
            p = chk / f"check.rock_{m.index:02d}.sha"
            s = m.sector * rock.SECTOR
            if p.is_file() and hashlib.sha1(data[ver]["rock"][s:s + m.size]).hexdigest() != read_sha(p):
                raise Stop(f"extracted/{ver}/iso/ROCK_X6.BIN member {m.index}: sha1 differs from {rel(p)}")
    T = v.upper()
    us_bases, sites = read_loadmap(ROOT / "config" / SRC / "loadmap.txt")
    mpath = ROOT / "config" / f"oracle.{v}.map.tsv"
    raw = read_runs(mpath)
    hu, hv = hdrs[SRC], hdrs[v]
    main = Prog(hu["t_addr"], hv["t_addr"], HDR, 0, 0, len(data[SRC]["main"]), len(data[v]["main"]), "main")
    wm = World(convert_runs({MAIN: raw.get(MAIN, [])}, {MAIN: main}, rel(mpath)), {MAIN: main}, data, tag=T)

    def vword(a):
        o = a - hv["t_addr"] + HDR
        return struct.unpack_from("<I", data[v]["main"], o)[0] if HDR <= o <= len(data[v]["main"]) - 4 else None

    vb = derive_bases(wm, vword, sites, EXPECT_BASE[v])
    progs = {MAIN: main}
    for mu, mv in zip(tocs[SRC], tocs[v]):
        if mu.index in us_bases and mu.index in vb:
            progs[f"rock_{mu.index:02d}"] = Prog(us_bases[mu.index], vb[mu.index], 0, mu.sector * rock.SECTOR,
                                                 mv.sector * rock.SECTOR, mu.size, mv.size, "rock")
    world = World(convert_runs(raw, progs, rel(mpath)), progs, data, tag=T)
    world.hdr, world.exe = hdrs, exe
    world.sha = {}
    for u in progs:
        p = check_dir(v) / f"check.{exe[v] if u == MAIN else u}.sha"
        if p.is_file():
            world.sha[u] = read_sha(p)
    world.gaps = world.prove_gaps(v)
    return world


# ---------------------------------------------------------------- manual files


class Manual:
    """A manual file: rows key -> [us, value|None, why, comments-before]; `need` records the keys this port needs."""

    def __init__(self, path, rel_, tag, only_key):
        self.path, self.rel, self.tag = path, rel_, tag
        self.old, self.tail, self.needed, self.only = {}, [], {}, {}
        if path.is_file():
            pend = []
            for ln in path.read_text().splitlines():
                if ln.startswith("# symport:"):
                    continue
                if not ln.strip() or ln.startswith("#"):
                    pend.append(ln)
                    continue
                f = ln.split("\t", 3)
                if len(f) < 3:
                    raise Stop(f"{rel_}: row `{ln}` needs <key> <US value> <{tag} value or -> [# why]")
                val = None if f[2].strip() == "-" else f[2].strip()
                if val is not None:
                    try:
                        int(val, 16)
                    except ValueError:
                        raise Stop(f"{rel_}: {f[0]}: {tag} value `{val}` is not hex") from None
                if f[1].strip() == "-":  # a version-only row: no US value, a filled value of this version alone
                    if not only_key or not re.fullmatch(only_key, f[0]) or val is None:
                        raise Stop(f"{rel_}: row `{ln}`: US value `-` needs a filled {tag} value and a version-only "
                                   f"key (symbols: (func|D)_<v>_<ADDR8>, yaml: <seg>.only:<type>[:<name>])")
                    self.only[f[0]] = (int(val, 16), ln)
                self.old[f[0]] = [f[1], val, f[3] if len(f) > 3 else "", pend]
                pend = []
            self.tail = pend

    def need(self, key, us, why):
        """-> the filled target value (int) or None."""
        if key not in self.needed:
            self.needed[key] = (us, "# " + why)
        o = self.old.get(key)
        return int(o[1], 16) if o and o[1] is not None else None

    def text(self, target):
        rows, stale = [], []
        for k, (us, why) in self.needed.items():
            o = self.old.get(k)
            rows += (o[3] if o else [])
            rows.append(f"{k}\t{us}\t{o[1] if o and o[1] else '-'}\t{o[2] if o and o[1] and o[2] else why}")
        for k, o in self.old.items():
            if k in self.only:
                rows += o[3] + [self.only[k][1]]
                continue
            if k in self.needed:
                continue
            rows += o[3]
            if o[1] is not None:
                rows.append(f"{k}\t{o[0]}\t{o[1]}\t{o[2]}")
                stale.append(k)
        rows += self.tail
        if not self.needed and not stale and not any(r.strip() for r in rows):
            return None, stale
        head = [f"# symport: {self.rel} -- manual rows for {target}, kept by tools/mmx6/symport.py port.",
                f"# symport: One row per key: <key> TAB <US value> TAB <{self.tag} value or -> TAB # <why>.",
                f"# symport: Fill {'an' if self.tag[0] in 'AEIOU' else 'a'} {self.tag} value only from evidence. "
                "Then run symport.py port again."]
        return "\n".join(head + rows) + "\n", stale


# ---------------------------------------------------------------- porters (one per ported file kind)


class Ctx:
    def __init__(self, world, man, rel_manual, v, header):
        self.w, self.m, self.rel_manual, self.v, self.header = world, man, rel_manual, v, header
        self.symbols = 0

    def vram(self, unit, va, key, why_ctx=""):
        """-> version vram or None (manual, unfilled)."""
        if unit is None:
            return self.m.need(key, h(va), f"{why_ctx}no unit".lstrip())
        o = self.m.old.get(key)
        if o and o[1] is not None:  # a filled row wins over the run
            return self.m.need(key, h(va), why_ctx + "filled row over the run")
        p = self.w.port(unit, va)
        if not isinstance(p, str):
            return p[0]
        return self.m.need(key, h(va), why_ctx + p)

    def rom(self, prog, rom, key):
        o = self.m.old.get(key)
        if o and o[1] is not None:  # a filled row wins over the run, as in vram()
            return self.m.need(key, h(rom), "filled row over the run")
        p = self.w.port_rom(prog, rom)
        if not isinstance(p, str):
            return p
        return self.m.need(key, h(rom), p)


def split_hash(ln):
    if ln.lstrip().startswith("#"):
        return "", ln
    m = re.search(r"\s+#", ln)
    return (ln[:m.start()], ln[m.start():]) if m else (ln, "")


def sub_hex(code, old, new):
    return code.replace(old, h(new), 1)


def swap_path(val, v, exe_us=None, exe_v=None):
    """A path with its `us` components -> <v> (and the US exe's disc name -> the version's)."""
    return "/".join(v if q == SRC else exe_v if exe_us and q == exe_us else q for q in val.split("/"))


def port_yaml(ctx, text, prog):
    w, T = ctx.w, ctx.v.upper()
    p = w.progs[prog]
    out, seg, sub = [ctx.header("#")], None, {}  # sub: segment -> [(out index, ported start)] of its list rows
    rel_m = ctx.rel_manual
    for ln in text.splitlines():
        code, com = split_hash(ln)
        if not code.strip():
            out.append(ln)
            continue
        if m := re.match(r"^  - name: (\w+)\s*$", code):
            seg = m.group(1)
            out.append(ln)
            continue
        if code == "options:":  # the version's auto names never spell a US name (3.5b T4.c3, cookbook C0630);
            # no $SEG: splat names a symbol outside every segment by its bare vram when the format has one
            out += [ln, f"  symbol_name_format: {ctx.v}_$VRAM", f"  symbol_name_format_no_rom: {ctx.v}_$VRAM"]
            continue
        if re.match(r"^sha1: [0-9a-f]{40}$", code):
            if prog not in w.sha:
                raise Stop(f"{prog}: no {T} check list (config/{ctx.v}/check.*.sha)")
            out.append(f"sha1: {w.sha[prog]}{com}")
            continue
        if re.match(r"^(  \w+_path:|    -) [\w./-]+$", code) and "/" in code:
            lead, val = code.rsplit(" ", 1)
            out.append(f"{lead} {swap_path(val, ctx.v, w.exe[SRC], w.exe[ctx.v])}{com}")
            continue
        if m := re.match(rf"^(  gp_value: )({HEX})$", code):  # the exe gp, in every program's yaml
            ev = ctx.vram(MAIN, int(m.group(2), 16), "options.gp_value")
            out.append(f"{m.group(1)}{h(ev)}{com}" if ev is not None else f"  gp_value: {MANUAL}  # {rel_m}")
            continue
        if m := re.match(rf"^(    start: )({HEX})$", code):
            ev = ctx.rom(prog, int(m.group(2), 16), f"{seg}.start")
            if ev is not None:
                sub.setdefault(seg, []).append((None, ev))  # the segment start: an only row may sit at it (3.5b T5.c1)
            out.append(f"{m.group(1)}{h(ev)}{com}" if ev is not None else f"    start: {MANUAL}  # {rel_m}")
            continue
        if m := re.match(rf"^(    vram: )({HEX})$", code):
            us = int(m.group(2), 16)
            if prog == MAIN:
                ev = ctx.vram(MAIN, us, f"{seg}.vram")
            else:  # an overlay's vram is its member base (derived from the version exe and asserted): by format
                if us != p.us_vram0:
                    raise Stop(f"{prog} yaml: segment vram {h8(us)} is not the US member base {h8(p.us_vram0)}")
                ev, q = p.v_vram0, w.port(prog, us)
                if not isinstance(q, str) and q[0] != ev:
                    raise Stop(f"{prog}: a run ports the base {h8(us)} to {h8(q[0])}, not the member base {h8(ev)}")
            out.append(f"{m.group(1)}{h(ev)}{com}" if ev is not None else f"    vram: {MANUAL}  # {rel_m}")
            continue
        if m := re.match(rf"^(    bss_size: )({HEX})$", code):
            ev = ctx.m.need(f"{seg}.bss_size", m.group(2), f"bss size: the {T} bss end is in no run (fill: __start)")
            out.append(f"{m.group(1)}{h(ev)}{com}" if ev is not None else f"    bss_size: {MANUAL}  # {rel_m}")
            continue
        if m := re.match(rf"^(  |      )- \[({HEX})(\]|,.*\])$", code):  # list row, the header row or the end marker
            us = int(m.group(2), 16)
            top = m.group(1) == "  "
            key = ("end" if m.group(3) == "]" else "header") if top else f"{seg}.row:{m.group(2)}"
            ev = ctx.rom(prog, us, key)
            if ev is not None and not top:
                sub.setdefault(seg, []).append((len(out), ev))
            if ev is not None:
                out.append(sub_hex(code, m.group(2), ev) + com)
            continue
        if m := re.match(rf"^      - \{{ ?start: ({HEX}), .*\}}$", code):  # dict row (a bss row)
            us = int(m.group(1), 16)
            ev = ctx.rom(prog, us, f"{seg}.row:{m.group(1)}")
            ok, new = ev is not None, code
            if ok:
                new = code.replace(f"start: {m.group(1)}", f"start: {h(ev)}", 1)
            if ok and (vm := re.search(rf"\bvram: ({HEX})", code)):
                k = f"{seg}.vram:{vm.group(1)}"
                evv = ctx.m.need(k, vm.group(1), "bss start: the image end, never by a run (fill: header)") \
                    if re.search(r"\btype: bss\b", code) else ctx.vram(prog, int(vm.group(1), 16), k)
                ok = evv is not None
                new = new.replace(f"vram: {vm.group(1)}", f"vram: {h(evv)}", 1) if ok else new
            if ok:
                sub.setdefault(seg, []).append((len(out), ev))
                out.append(new + com)
            continue
        if re.search(HEX, code):
            raise Stop(f"{prog} yaml: unhandled address field `{code.strip()}`")
        out.append(ln)
    return place_only_rows(ctx, out, sub)


def place_only_rows(ctx, out, sub):
    """Insert the manual file's `<seg>.only:<type>[:<name>]` rows before the first generated row of <seg> past them
    (between two generated rows, or at the segment start)."""
    at = {}
    for key, (rom_, _) in ctx.m.only.items():
        seg, _, spec = key.partition(".only:")
        seg0 = [r[1] for r in sub.get(seg, ()) if r[0] is None]  # JP main's version-only .rodata opens the segment
        starts = [r for r in sub.get(seg, ()) if r[0] is not None]
        nxt = next((r for r in starts if r[1] > rom_), None)
        if nxt is None or not any(r[1] < rom_ for r in starts) and rom_ not in seg0 or any(r[1] == rom_ for r in starts):
            raise Stop(f"{ctx.rel_manual}: {key} rom {h(rom_)} is not strictly between two generated rows of {seg}")
        at.setdefault(nxt[0], []).append((rom_, f"      - [{', '.join([h(rom_)] + spec.split(':'))}]"))
    return [r for i, ln in enumerate(out) for r in [x for _, x in sorted(at.get(i, []))] + [ln]]


def sym_unit(world, prog, va):
    """The unit whose runs port a symbol of symbols.<prog>.txt: main's own; an overlay's at or above its base;
    below the lowest overlay slot, main's (exe and bss); else none."""
    if prog == MAIN:
        return MAIN
    if va >= world.progs[prog].us_vram0:
        return prog
    return MAIN if va < world.main_end else None


def port_symbols(ctx, text, prog):
    out = [ctx.header("//")]
    for ln in text.splitlines():
        m = re.match(rf"^(\w+) = ({HEX});(.*)$", ln)
        if not m:
            if re.search(HEX, ln.split("//")[0]):
                raise Stop(f"symbols {prog}: unhandled line `{ln}`")
            out.append(ln)
            continue
        name, us, rest = m.group(1), int(m.group(2), 16), m.group(3)
        ev = ctx.vram(sym_unit(ctx.w, prog, us), us, name)
        if ev is None:
            continue
        out.append(f"{name} = {h(ev)};{rest}")
        ctx.symbols += 1
    return out + only_symbols(ctx, text, prog)


def only_symbols(ctx, text, prog):
    """The manual file's version-only rows (US `-`) as a block of symbols this version alone defines."""
    if not ctx.m.only:
        return []
    us_names = set(re.findall(r"^(\w+) = ", text, re.M))
    rows = []
    for name, (vram, _) in ctx.m.only.items():
        if int(name[-8:], 16) != vram:
            raise Stop(f"{ctx.rel_manual}: version-only symbol {name} is not at the address it spells ({h8(vram)})")
        if name in us_names:
            raise Stop(f"{ctx.rel_manual}: version-only symbol {name} is also defined in {SRC}")
        p = ctx.w.progs[prog]
        if not p.hdr <= ctx.w.v_rom(prog, vram) < p.v_size:
            raise Stop(f"{ctx.rel_manual}: version-only symbol {name} lies outside the {ctx.v.upper()} {prog} file")
        rows.append((vram, name))
    ctx.symbols += len(rows)
    return [f"// {ctx.v}-only symbols: {ctx.rel_manual}"] + [
        f"{n} = {h(v)};" + (" // type:func" if n.startswith("func_") else "") for v, n in sorted(rows)]


def port_carve(ctx, text, prog):
    """Per-unit CFLAGS keyed by unit name (US identity): copied, `us` path components -> <v> outside comments."""
    out = [ctx.header("#")]
    for ln in text.splitlines():
        if ln.startswith("#"):
            out.append(ln)
            continue
        if re.search(HEX, ln):
            raise Stop(f"carve {prog}: unhandled address in `{ln}`")
        out.append(" ".join(swap_path(t, ctx.v) if "/" in t else t for t in ln.split(" ")))
    return out


PORTERS = ((re.compile(r"(\w+)\.yaml"), port_yaml, "yaml"),
           (re.compile(r"symbols\.(\w+)\.txt"), port_symbols, "symbols"),
           (re.compile(r"identity\.(\w+)\.txt"), port_symbols, "identity"),
           (re.compile(r"carve\.(\w+)\.mk"), port_carve, "carve"))


def porter(rel_):
    for rx, fn, kind in PORTERS:
        if m := rx.fullmatch(rel_):
            return fn, m.group(1), kind
    return None


def manual_name(rel_):  # symbols.main.txt -> symbols.main.manual.txt, main.yaml -> main.manual.txt
    return rel_.rsplit(".", 1)[0] + ".manual.txt"


def port_all(world, v, us_dir, v_dir, shown_us, shown_v, asm_names=None):
    """-> ({rel: text} generated, {rel: text|None} manual, stale [(rel, key)], symbols, manual rows).
    asm_names: {(prog, name)} C includes as asm (route_asm_names); None reads src/."""
    rels = sorted(p.name for p in us_dir.iterdir() if p.is_file() and porter(p.name))
    gen, mans, stale, syms, nman = {}, {}, [], 0, 0
    only_key = {"symbols": rf"(func|D)_{v}_[0-9A-F]{{8}}", "yaml": r"\w+\.only:[.\w]+(:\w+)?", "carve": None,
                "identity": None}
    for r in rels:
        fn, prog, kind = porter(r)
        if prog not in world.progs:
            raise Stop(f"{shown_us}/{r}: program {prog} has no loadmap base or ROCK_X6.BIN member")
        mrel = manual_name(r)
        man = Manual(v_dir / mrel, f"{shown_v}/{mrel}", v.upper(), only_key[kind])

        def header(c, r=r, mrel=mrel):
            return (f"{c} {shown_v}/{r} -- generated by tools/mmx6/symport.py port --version {v} from {shown_us}/{r}. "
                    f"Do not edit. Put {v.upper()} values in {shown_v}/{mrel}.")

        ctx = Ctx(world, man, f"{shown_v}/{mrel}", v, header)
        gen[r] = "\n".join(fn(ctx, (us_dir / r).read_text(), prog)) + "\n"
        mans[mrel], st = man.text(f"{shown_v}/{r}")
        stale += [(mrel, k) for k in st]
        syms += ctx.symbols
        nman += len(man.needed)
    route_asm_names(gen, c_asm_names(ROOT) if asm_names is None else asm_names)
    return gen, mans, stale, syms, nman


INCLUDED = re.compile(r'^[ \t]*INCLUDE_(?:ASM|RODATA)\("(\w+)/nonmatchings/[^"]*",[ \t]*((?:func|D)_[0-9A-F]{8})\)', re.M)
ASM_NAME_HEAD = ("// symport asm names (3.5b T4.c2): identity rows a C file INCLUDE_ASMs/INCLUDE_RODATAs; this "
                 "version's splat must write <name>.s, so its symbols name it.")


def c_asm_names(root):
    """{(prog, name)}: the plain func_/D_ names src/ INCLUDE_ASMs or INCLUDE_RODATAs under "<prog>/nonmatchings/"."""
    return {(m.group(1), m.group(2)) for p in sorted((root / "src").rglob("*.c"))
            for m in INCLUDED.finditer(p.read_text(errors="replace"))}


def route_asm_names(gen, names):
    """An identity.<prog>.txt row whose name C includes as asm (names) moves to symbols.<prog>.txt: identity is
    link-only, so the version's splat would auto-name the object `<v>_<its address>` and write no <name>.s for the
    INCLUDE_ASM (T4.c2 moved rows; since T4.c3's symbol_name_format unmoved rows too)."""
    for r in sorted(x for x in gen if x.startswith("identity.")):
        prog, s = r[len("identity."):-len(".txt")], "symbols." + r[len("identity."):]
        keep, move = [], []
        for ln in gen[r].splitlines():
            m = re.match(rf"^((?:func|D)_([0-9A-F]{{8}})) = ({HEX});", ln)
            moved = m and (prog, m.group(1)) in names
            (move if moved else keep).append(ln)
        if move:
            if s not in gen:
                raise Stop(f"{r}: asm names {move[0].split()[0]}... have no {s} to move to")
            gen[r] = "\n".join(keep) + "\n"
            gen[s] += ASM_NAME_HEAD + "\n" + "\n".join(move) + "\n"


# ---------------------------------------------------------------- US functions and the diff list


def us_rows(text):
    """A US yaml's subsegment rows -> sorted [(rom, type)], the end marker as type `end`."""
    rows = []
    for ln in text.splitlines():
        code = split_hash(ln)[0]
        if m := re.match(rf"^      - \[({HEX}), ([.\w]+)", code):
            rows.append((int(m.group(1), 16), m.group(2)))
        elif m := re.match(rf"^      - \{{ ?start: ({HEX}), type: (\w+)", code):
            rows.append((int(m.group(1), 16), m.group(2)))
        elif m := re.match(rf"^  - \[({HEX})\]$", code):
            rows.append((int(m.group(1), 16), "end"))
    return sorted(rows)


def us_functions(world, us_dir):
    """-> [(prog, US vram, words, name, c|asm)]: type:func symbols of config/us/symbols.<prog>.txt in their own program;
    extent `size:`, else to the next symbol, capped by the subsegment and the program end."""
    out = []
    for prog in sorted(world.progs):
        yp, sp = us_dir / f"{prog}.yaml", us_dir / f"symbols.{prog}.txt"
        if not yp.is_file() or not sp.is_file():
            continue
        p = world.progs[prog]
        end = p.us_vram0 + p.us_size - p.hdr
        rows = [(p.us_vram0 + r - p.hdr, t) for r, t in us_rows(yp.read_text())]
        syms = [(int(a, 16), n, rest) for n, a, rest in re.findall(rf"^(\w+) = ({HEX});(.*)$", sp.read_text(), re.M)]
        syms = sorted(s for s in syms if sym_unit(world, prog, s[0]) == prog and s[0] < end)
        addrs = sorted({s[0] for s in syms})
        for va, name, rest in syms:
            if "type:func" not in rest:
                continue
            k = bisect.bisect_right([r[0] for r in rows], va) - 1
            typ = rows[k][1] if k >= 0 else "-"
            stop = min([end] + [r[0] for r in rows if r[0] > va])
            if sm := re.search(rf"\bsize:({HEX})", rest):
                e = va + int(sm.group(1), 16)
            else:
                e = min([stop] + [a for a in addrs if a > va])
            out.append((prog, va, max(1, (e - va) // 4), name, "c" if typ == "c" else "asm"))
    return out


def differ(world, funcs):
    """The US functions no single map run covers: [(prog, vram, name, c|asm)]."""
    out = []
    for u, va, n, name, cls in funcs:
        if not any(rv <= va and va + 4 * n <= rv + 4 * w for rv, w, _ in world.map_runs.get(u, ())):
            out.append((u, va, name, cls))
    return sorted(out, key=lambda x: (x[0] != MAIN, x[0], x[1], x[2]))


# ---------------------------------------------------------------- identity rows (3.5b T3.c2)

ADDR_NAME = re.compile(r"\b((?:func|D|jtbl)_([0-9A-F]{8})(?:_[A-Za-z0-9_]*)?)\b")
C_NOISE = re.compile(r"/\*.*?\*/|//[^\n]*|\"(?:\\.|[^\"\\\n])*\"|'(?:\\.|[^'\\\n])*'", re.S)
MACRO_DEF = re.compile(r"^[ \t]*#[ \t]*define[ \t]+(\w+)(.*)$")
MACRO_UNDEF = re.compile(r"^[ \t]*#[ \t]*undef[ \t]+(\w+)")
C_INCLUDE = re.compile(r'^[ \t]*#[ \t]*include[ \t]+"([^"]+)"', re.M)
INCLUDE_MARK = re.compile(r"^[ \t]*#include <<(.+?)>>")  # c_names' marked #include line
RAM_END = 0x80200000
IDENTITY_HEAD = ("// symport identity (3.5b T3): address-spelled names the C units use, each at the US address it "
                 "spells, so a version's port gives C and splat one name. Written by tools/mmx6/symport.py identity.")
IDENTITY_FILE_HEAD = ("// {f} -- symport identity (3.5b T3.c3): the C units' address-spelled names US splat must not see "
                      "(D_, jtbl_, suffixed or second names, func_ off a US function start, rows outside the segment), "
                      "each at the US address it spells. US splat never reads this file; port carries it to "
                      "config/<v>/ and the version link reads it there (T4). Written by tools/mmx6/symport.py identity.")
PLAIN_FUNC = re.compile(r"func_([0-9A-F]{8})")
GLABEL = re.compile(r"^[ \t]*glabel[ \t]+(func_[0-9A-F]{8})\b", re.M)
ASM_VRAM = re.compile(r"/\* [0-9A-F]+ ([0-9A-F]{8}) ")  # splat's line comment: /* rom vram [word] */


def c_names(lines):
    """-> [(kind, x)] a C file's events in order: ("use", {(name, addr)}) the address-spelled names of a line,
    ("def", name) / ("undef", name) a macro coming in or out of force, ("inc", target) an `#include "target"`.
    Comments, strings, NON_MATCHING drafts left out. A #define's body is a use before its name is in force:
    `#define D_X (*(s32 *)&D_X)` uses D_X (3.5b T4.c5; c_used walks the events)."""
    keep, i = [], 0
    while i < len(lines):
        if layout.IFDEF_NM.match(lines[i]):
            els, end = layout._guard_span(lines, i)
            if end is not None:
                keep += lines[els + 1:end] if els is not None else []
                i = end + 1
                continue
        keep.append(lines[i])
        i += 1
    text = C_INCLUDE.sub(r"#include <<\1>>", "\n".join(keep))  # its quoted path is no string to blank
    text = C_NOISE.sub(lambda m: re.sub(r"[^\n]", " ", m.group()), text)  # keeps the line breaks
    out = []
    for ln in re.sub(r"\\[ \t]*\n", " ", text).split("\n"):  # a continued #define is one line
        d, u, inc = MACRO_DEF.match(ln), MACRO_UNDEF.match(ln), INCLUDE_MARK.match(ln)
        if u:
            out.append(("undef", u.group(1)))
        elif inc:
            out.append(("inc", inc.group(1)))
        else:
            names = {(n, int(a, 16)) for n, a in ADDR_NAME.findall(d.group(2) if d else ln)}
            out += [("use", names)] if names else []
            out += [("def", d.group(1))] if d else []
    return out


def main_range(us_dir):
    """US main's range from config/us/loadmap.txt: the exe text start up to the lowest overlay base (bss end)."""
    path = us_dir / "loadmap.txt"
    bases, _ = read_loadmap(path)
    m = re.search(r"^exe (0x[0-9A-Fa-f]+) ", path.read_text(), re.M)
    if not m or not bases:
        raise Stop(f"{rel(path)}: no `exe` row or no member bases (the loadmap contract changed)")
    return int(m.group(1), 16), min(bases.values())


def seg_range(us_dir, prog):
    """[vram, vram end) of `prog`'s splat segment in its US yaml (start..end marker, plus bss_size), or None."""
    p = us_dir / f"{prog}.yaml"
    if not p.is_file():
        return None
    return seg_range_text(p.read_text(), rel(p))


def seg_range_text(y, shown):
    """seg_range of a yaml's text (`shown` names it in a refusal)."""
    va, st = re.search(rf"^    vram: ({HEX})", y, re.M), re.search(rf"^    start: ({HEX})", y, re.M)
    end, bss = re.findall(rf"^  - \[({HEX})\]$", y, re.M), re.search(rf"^    bss_size: ({HEX})", y, re.M)
    if not va or not st or not end:
        raise Stop(f"{shown}: no segment vram, start or end marker (the yaml contract changed)")
    v0 = int(va.group(1), 16)
    return v0, v0 + int(end[-1], 16) - int(st.group(1), 16) + (int(bss.group(1), 16) if bss else 0)


def c_used(root):
    """-> {prog: {(name, addr)}} the address-spelled names each program's C units use. Each unit of config/c_units.txt
    is walked as cpp reads it: its #includes in place (src/ files and the include/ headers), a name not counted while
    a macro of that name is in force (#define to #undef, across includes: a shared body included under
    `#define D_X D_Y` uses D_Y, not D_X; 3.5b T4.c5)."""
    tree = layout.Tree(str(root))
    events, used = {}, {}

    def resolve(r, t):
        for c in ((t,) if t.startswith("src/") else ()) + (layout.norm(r, t), os.path.normpath("include/" + t)):
            if tree.exists(c):
                return c
        return None

    def walk(r, active, out, seen, stack):
        key = (r, frozenset(active))
        if key in seen or r in stack:
            return
        seen.add(key)
        if r not in events:
            events[r] = c_names(tree.lines(r))
        for kind, x in events[r]:
            if kind == "use":
                out |= {na for na in x if na[0] not in active}
            elif kind == "def":
                active.add(x)
            elif kind == "undef":
                active.discard(x)
            elif (c := resolve(r, x)) is not None:
                walk(c, active, out, seen, stack | {r})

    for p, tu in tree.units():
        walk(tree.unit_rel(p, tu), set(), used.setdefault(p, set()), set(), frozenset())
    return used


def identity_rows(root, us_dir, lo, hi):
    """-> ({symbols file: {name: addr}} rows missing, {symbols file: [(name, addr, other)]} aliased, skipped).
    Names come from each program's C units (their #include closure, layout.includers, plus the include/ headers it
    reaches), never from the address alone. [lo, hi): main's range -> symbols.main.txt; else the program's own file.
    Outside [lo, RAM_END) an address is version-independent (the Makefile spells it from the name): skipped. One row
    per address: a suffixed name only when no other name wants it (splat refuses two names at one vram)."""
    used = c_used(root)
    have = {}
    for f in sorted(us_dir.glob("symbols.*.txt")):
        rows = re.findall(rf"^(\w+) = ({HEX});", f.read_text(), re.M)
        idf = us_dir / ("identity." + f.name[len("symbols."):])
        ids = re.findall(rf"^(\w+) = ({HEX});", idf.read_text(), re.M) if idf.is_file() else []
        have[f.name] = ({n for n, _ in rows + ids}, {int(a, 16): n for n, a in rows})
    missing, aliased, skipped = {}, {}, 0
    for p in sorted(used):
        for name, a in sorted(used[p]):
            if not lo <= a < RAM_END:
                skipped += 1
                continue
            f = f"symbols.{MAIN if a < hi else p}.txt"
            names, addrs = have.get(f, (set(), {}))
            if name in names or name in missing.get(f, {}):
                continue
            if a in addrs and (name, a, addrs[a]) not in aliased.get(f, []):
                aliased.setdefault(f, []).append((name, a, addrs[a]))
            missing.setdefault(f, {})[name] = a
    return missing, aliased, skipped


def us_starts(root, prog):
    """The US vrams a function starts at in `prog`: its `glabel func_<ADDR8>` lines under asm/us/<prog>/ (INCLUDE_ASM'd)
    and the US build's STT_FUNC symbols func_<ADDR8> at <ADDR8> in build/us/<prog>.elf (C-defined: splat writes no asm)."""
    d, elf = Path(root) / "asm" / SRC / prog, Path(root) / "build" / SRC / f"{prog}.elf"
    if not d.is_dir() or not elf.is_file():
        raise Stop(f"{rel(d)}/ or {rel(elf)} not found: identity reads the US split's and build's function starts; run "
                   f"it where the US build is (the container: bash tools/docker/mx.sh run make, then "
                   f"bash tools/docker/mx.sh run python3 tools/mmx6/symport.py identity)")
    texts = [p.read_text(errors="replace") for p in sorted(d.rglob("*.s"))]
    out = {int(n[5:], 16) for t in texts for n in GLABEL.findall(t)}
    seen = {int(a, 16) for t in texts for a in ASM_VRAM.findall(t)}  # an ELF start splat writes as other asm: not one
    return out | {va for s in read_elf(elf) for va, _, names in s[5] if f"func_{va:08X}" in names and va not in seen}


def route_identity(us_dir, f, rows, starts):
    """One file's missing rows -> ({name: addr} for symbols.<prog>.txt, {name: addr} for identity.<prog>.txt).
    symbols (US splat reads it): a plain func_<ADDR8> at a US function start inside the file's own segment, its address
    unnamed there; every other row: identity (splat never reads it)."""
    prog = f[len("symbols."):-len(".txt")]
    seg = seg_range(us_dir, prog)
    named = {int(a, 16) for a in re.findall(rf"^\w+ = ({HEX});", (us_dir / f).read_text(), re.M)}
    sym, ident = {}, {}
    for n, a in rows.items():
        m = PLAIN_FUNC.fullmatch(n)
        if m and int(m.group(1), 16) == a and seg and seg[0] <= a < seg[1] and a not in named and a in starts(prog):
            sym[n] = a
        else:
            ident[n] = a
    return sym, ident


def identity_lines(rows):
    return [f"{n} = {h(a)};" + (" // type:func" if n.startswith("func_") else "")
            for n, a in sorted(rows.items(), key=lambda x: (x[1], x[0]))]


def write_identity(us_dir, missing, starts):
    """Routes each file's missing rows (route_identity): symbols rows appended to the symbols file's identity block (one
    header), the rest merged into identity.<prog>.txt (its header, then rows); rows sorted by address, then name.
    -> {symbols file: (symbols rows, identity rows)}."""
    done = {}
    for f, rows in sorted(missing.items()):
        p = us_dir / f
        if not p.is_file():
            raise Stop(f"{rel(p)} not found: a program's splat yaml names its symbols file")
        sym, ident = done[f] = route_identity(us_dir, f, rows, starts)
        if sym:
            head, _, block = p.read_text().partition(IDENTITY_HEAD + "\n")
            allr = {n: int(a, 16) for n, a in re.findall(rf"^(\w+) = ({HEX});", block, re.M)} | sym
            p.write_text(head.rstrip("\n") + "\n" + IDENTITY_HEAD + "\n" + "\n".join(identity_lines(allr)) + "\n")
        if ident:
            q = us_dir / ("identity." + f[len("symbols."):])
            old = re.findall(rf"^(\w+) = ({HEX});", q.read_text(), re.M) if q.is_file() else []
            allr = {n: int(a, 16) for n, a in old} | ident
            q.write_text(IDENTITY_FILE_HEAD.format(f=f"config/{SRC}/{q.name}") + "\n"
                         + "\n".join(identity_lines(allr)) + "\n")
    return done


def report_identity(v, missing, refuse):
    n = sum(len(r) for r in missing.values())
    print(f"symport: {v}: identity: {n} rows missing in config/{SRC}/")
    if refuse and n:
        print(f"symport: {v}: refused: {n} C names have no identity row in config/{SRC}/ (run tools/mmx6/symport.py "
              f"identity, then port)")
        return 1
    return 0


def us_identity(refuse, v):
    us_dir = ROOT / "config" / SRC
    return report_identity(v, identity_rows(ROOT, us_dir, *main_range(us_dir))[0], refuse)


def cmd_identity():
    us_dir = ROOT / "config" / SRC
    missing, aliased, skipped = identity_rows(ROOT, us_dir, *main_range(us_dir))
    cache = {}

    def starts(p):
        if p not in cache:
            cache[p] = us_starts(ROOT, p)
        return cache[p]

    done = write_identity(us_dir, missing, starts)
    kinds = {}
    for _, (_, ident) in done.items():
        for n in ident:
            k = "func" if PLAIN_FUNC.fullmatch(n) else n.split("_")[0] + (
                "" if re.fullmatch(r"[A-Za-z]+_[0-9A-F]{8}", n) else "_suffixed")
            kinds[k] = kinds.get(k, 0) + 1
    ns, ni = sum(len(s) for s, _ in done.values()), sum(len(i) for _, i in done.values())
    per = ", ".join(f"{f[len('symbols.'):-len('.txt')]} {len(s)}/{len(i)}" for f, (s, i) in sorted(done.items()))
    print(f"symport: identity: {ns + ni} rows added: {ns} symbols (US function starts), {ni} identity "
          f"({', '.join(f'{k} {c}' for k, c in sorted(kinds.items())) or 'none'}); per program symbols/identity: "
          f"{per or 'none'}; {sum(len(a) for a in aliased.values())} of them alias a named address; "
          f"{skipped} outside RAM from the exe start (version-independent: skipped)")
    return 0


# ---------------------------------------------------------------- commands


def setup(v):
    if v not in VERSIONS:
        raise Stop(f"--version {v}: one of {', '.join(VERSIONS)} ({SRC} is the source)")
    world = build_world(v)
    g, w, k = world.gaps
    print(f"symport: {v}: {g} gaps proven ({w} words), {k} left, {world.dropped} runs under 2 words dropped")
    return world, ROOT / "config" / SRC, ROOT / "config" / v


def write_out(v_dir, gen, mans):
    v_dir.mkdir(parents=True, exist_ok=True)
    for r, t in sorted(gen.items()):
        (v_dir / r).write_text(t)
    for r, t in sorted(mans.items()):
        if t is None:
            (v_dir / r).unlink(missing_ok=True)
        else:
            (v_dir / r).write_text(t)


def compare(v_dir, gen):
    bad = []
    for r, t in sorted(gen.items()):
        p = v_dir / r
        if not p.is_file():
            bad.append((r, "missing"))
        elif p.read_text() != t:
            bad.append((r, "differs"))
    have = sorted(p.name for p in v_dir.iterdir() if p.is_file()) if v_dir.is_dir() else []
    bad += [(r, "extra") for r in have if r not in gen and not r.endswith(".manual.txt") and not T1_FILE.fullmatch(r)]
    return bad


def summary(v, syms, nman, d):
    c = sum(1 for x in d if x[3] == "c")
    print(f"symport: {v}: {syms} symbols ported, {nman} manual, {len(d)} functions differ ({c} c, {len(d) - c} asm)")


def cmd_port(v):
    world, us_dir, v_dir = setup(v)
    gen, mans, stale, syms, nman = port_all(world, v, us_dir, v_dir, rel(us_dir), rel(v_dir))
    write_out(v_dir, gen, mans)
    for extra in [r for r, why in compare(v_dir, gen) if why == "extra"]:
        print(f"symport: {v}: extra file {rel(v_dir)}/{extra} (no {rel(us_dir)}/ source): remove it by hand")
    for m, k in stale:
        print(f"symport: {v}: stale {rel(v_dir)}/{m} {k} (filled, no longer needed: kept)")
    us_identity(False, v)
    summary(v, syms, nman, differ(world, us_functions(world, us_dir)))
    return 0


def report_check(v, shown, bad):
    if not bad:
        print(f"symport: {v}: {shown}/ current")
        return 0
    for r, why in bad:
        fix = ("no config/us/ source: remove it" if why == "extra" else
               f"generated: put {v.upper()} values in its *.manual.txt, then run tools/mmx6/symport.py port "
               f"--version {v}")
        print(f"symport: {v}: refused: {shown}/{r} {why} ({fix})")
    return 1


def cmd_check(v):
    world, us_dir, v_dir = setup(v)
    gen, _, _, syms, nman = port_all(world, v, us_dir, v_dir, rel(us_dir), rel(v_dir))
    rc = report_check(v, rel(v_dir), compare(v_dir, gen))
    rc = max(rc, us_identity(True, v))
    summary(v, syms, nman, differ(world, us_functions(world, us_dir)))
    return rc


def cmd_diff(v):
    world, us_dir, v_dir = setup(v)
    _, _, _, syms, nman = port_all(world, v, us_dir, v_dir, rel(us_dir), rel(v_dir))
    d = differ(world, us_functions(world, us_dir))
    units = {}
    for u, va, name, cls in d:
        units.setdefault(u, []).append((va, name, cls))
    for u, fs in units.items():
        print(f"symport: {v}: {u}: {len(fs)} ({sum(1 for f in fs if f[2] == 'c')} c, "
              f"{sum(1 for f in fs if f[2] != 'c')} asm)")
        for va, name, cls in fs:
            print(f"  {u}\t{h8(va)}\t{name}\t{cls}")
    summary(v, syms, nman, d)
    return 0


# ---------------------------------------------------------------- fill


def lo_user(w, version, unit, rom):
    """j of the first lo user of a lui's rt in the 8 words after `rom`, or None."""
    rt = (w.word(version, unit, rom) >> 16) & 31
    for j in range(1, 9):
        u = w.word(version, unit, rom + 4 * j)
        if u is not None and u >> 26 in SCAN_LO_OPS and (u >> 21) & 31 == rt:
            return j
    return None


def dest_reg(wd):
    """The register an instruction writes (R-type rd, jal ra, I-type rt), or None."""
    op = wd >> 26
    return (wd >> 11) & 31 if op == 0 else 31 if op == 0x03 else \
        (wd >> 16) & 31 if 0x08 <= op <= 0x0F or 0x20 <= op <= 0x26 else None


def pair_j(ws, k):
    """j of the first lo user of the lui ws[k]'s rt in the 8 words after it, none once rt is written first or past a
    jump's delay slot (a call clobbers it)."""
    rt, end = (ws[k] >> 16) & 31, 9
    for j in range(1, 9):
        if k + j >= len(ws) or j >= end:
            return None
        u = ws[k + j]
        if u >> 26 in SCAN_LO_OPS and (u >> 21) & 31 == rt:
            return j
        if dest_reg(u) == rt:
            return None
        if u >> 26 in (0x02, 0x03) or (u >> 26 == 0 and u & 0x3F in (0x08, 0x09)):
            end = j + 2
    return None


def ref_sites(w, us_gp):
    """Every US reference site, sorted: (value, unit, kind, vram, j). pair: a lui (not gp's) and its lo user j words
    on (pair_j); gp: a gp-relative load, store or addiu (not addiu gp, gp); jal: its target (3.5b T3: a function only
    calls reach; its target inside a US program file); word: an aligned word in 80000000..801FFFFF."""
    out = []
    for unit, p in sorted(w.progs.items()):
        b = w.words.get(SRC, {}).get(p.blob)
        if b is None:
            continue
        n = (p.us_size - p.hdr) // 4
        ws = struct.unpack_from(f"<{n}I", b, p.us_off + p.hdr)
        for k, wd in enumerate(ws):
            va = p.us_vram0 + 4 * k
            if wd >> 26 == 0x0F and (wd >> 16) & 31 != 28:
                if (j := pair_j(ws, k)) is not None:
                    out.append((pair_value(wd, ws[k + j]), unit, "pair", va, j))
            elif wd >> 26 in GP_OPS and (wd >> 21) & 31 == 28 and wd >> 16 != 0x279C and us_gp is not None:
                out.append(((us_gp + s16(wd & 0xFFFF)) & MASK, unit, "gp", va, 0))
            elif wd >> 26 == 0x03:  # a jal targets code: a data word decoding as one into bss is no reference
                if w.in_us(MAIN, tg := ((va + 4) & 0xF0000000) | (wd & 0x3FFFFFF) << 2) or w.in_us(unit, tg):
                    out.append((tg, unit, "jal", va, 0))
            elif 0x80000000 <= wd < 0x80200000:
                out.append((wd, unit, "word", va, 0))
    return sorted(out)


def site_target(w, v, tgp, site):
    """The target value at the port of a US reference site, read in the same shape (opcode and registers), or None."""
    _, unit, kind, va, j = site
    p = w.port(unit, va)
    if isinstance(p, str):
        return None
    us_rom = w.us_rom(unit, va)
    uw, tw = w.word(SRC, unit, us_rom), w.word(v, unit, p[1])
    if tw is None or kind == "word":
        return tw
    if kind == "jal":
        return ((p[0] + 4) & 0xF0000000) | (tw & 0x3FFFFFF) << 2 if tw >> 26 == 0x03 else None
    if tw >> 16 != uw >> 16:
        return None
    if kind == "gp":  # an unchanged word is no evidence: data words that decode as gp ops repeat unmoved
        return None if tgp is None or tw == uw else (tgp + s16(tw & 0xFFFF)) & MASK
    q = w.port(unit, va + 4 * j)
    ul, tl = w.word(SRC, unit, us_rom + 4 * j), w.word(v, unit, p[1] + 4 * j)
    if isinstance(q, str) or q[1] != p[1] + 4 * j or tl is None or tl >> 16 != ul >> 16:
        return None
    return pair_value(tw, tl)


def start_values(w, v, us_bss_end, expect):
    """From the ports of the US __start's lui pairs (the 64 words from pc0): {gp: (target gp, target vram of the lui,
    US gp), bss: (target start, target end, target vram of the lui)}; the bss start is the target t_addr + t_size; the
    bss end must be `expect`[US bss end] (the version's stage-slot base)."""
    hu, ht, out = w.hdr[SRC], w.hdr[v], {}
    for a in range(hu["pc0"], hu["pc0"] + 4 * 64, 4):
        rom = w.us_rom(MAIN, a)
        wd = w.word(SRC, MAIN, rom)
        if wd is None or wd >> 26 != 0x0F or (j := lo_user(w, SRC, MAIN, rom)) is None:
            continue
        lo = w.word(SRC, MAIN, rom + 4 * j)
        kind = "gp" if (wd >> 16) & 31 == 28 and (lo >> 16) & 31 == 28 else \
            "bss" if pair_value(wd, lo) == us_bss_end else None
        if kind is None or kind in out:
            continue
        t = site_target(w, v, None, (0, MAIN, "pair", a, j))
        if t is not None:
            tv = w.port(MAIN, a)[0]
            out[kind] = (t, tv, pair_value(wd, lo)) if kind == "gp" else (ht["t_addr"] + ht["t_size"], t, tv)
    if "bss" in out and expect.get(us_bss_end) != out["bss"][1]:
        raise Stop(f"{v.upper()} __start bss end {h8(out['bss'][1])} at {h8(out['bss'][2])} is not the {v.upper()} "
                   f"overlay base {h8(expect.get(us_bss_end) or 0)} (EXPECT_BASE)")
    return out


def fill_values(w, v, rows, anchors, sites, start):
    """rows: [(file, key, US value, why)] unfilled. anchors: unit -> sorted US addresses (symbols and rows), each the
    end of the one before. -> ({(file, key): (value, why)}, {(file, key): why left}). A vram row takes the value every
    ported reference site into [US address, next anchor) agrees on: target value minus (US value - US address)."""
    T = v.upper()
    vals = [s[0] for s in sites]
    hu = w.hdr[SRC]
    got, left = {}, {}
    for f, key, us, why in rows:
        m = re.search(r"\b(main|rock_\d\d) ([0-9A-F]{8}) in no run", why)
        if key == "options.gp_value" and "gp" in start:
            g = start["gp"]
            got[(f, key)] = (g[0], f"# {T} gp: lui/addiu gp at {T} {h8(g[1])}, the port of the US __start pair (fill)")
        elif key == "main.bss_size" and "bss" in start:
            s, e, a = start["bss"]
            got[(f, key)] = (e - s, f"# {T} bss {h8(s)}..{h8(e)}: __start clear end at {T} {h8(a)}, "
                                    "start = t_addr + t_size (fill)")
        elif key == f"main.vram:{h(hu['t_addr'] + hu['t_size'])}" and "bss" in start:
            got[(f, key)] = (start["bss"][0], f"# {T} header t_addr + t_size: bss starts at the image end (fill)")
        elif m and not key.endswith(".vram") and (int(m.group(2), 16) == int(us, 16) or ".row:" in key
                                                  and w.us_rom(m.group(1), int(m.group(2), 16)) == int(us, 16)):
            unit, a = m.group(1), int(m.group(2), 16)
            p = w.progs[unit]
            row = int(us, 16) != a  # a yaml list row: the vram is proven, the row takes its version rom
            an = anchors.get(unit, [])
            nxt = next((x for x in an if x > a), (w.main_end if a < w.main_end else 1 << 32) if unit == MAIN
                       else p.us_vram0 + p.us_size - p.hdr)
            i, cand, n = bisect.bisect_left(vals, a), set(), 0
            while i < len(sites) and sites[i][0] < nxt:
                s = sites[i]
                i += 1
                if unit != MAIN and s[1] != unit:
                    continue
                t = site_target(w, v, start.get("gp", (None,))[0], s)
                if t is not None:
                    cand.add((t - (s[0] - a)) & MASK)
                    n += 1
            taken = [x for x in an if x != a and not isinstance(q := w.port(unit, x), str) and q[0] in cand]
            if len(cand) == 1 and taken:  # two US symbols never share a version address (a deleted function's
                # pointer-table slot holds its successor in the version)
                left[(f, key)] = f"{n} sites give {h8(min(cand))}, the run port of US {h8(taken[0])}"
            elif len(cand) == 1 and row:
                ev = cand.pop()
                if p.hdr <= w.v_rom(unit, ev) < p.v_size:
                    got[(f, key)] = (w.v_rom(unit, ev), f"# {T} rom of {T} {h8(ev)} from {n} reference sites (fill)")
                else:
                    left[(f, key)] = f"{n} sites give {h8(ev)}, outside the {T} file"
            elif len(cand) == 1:
                got[(f, key)] = (cand.pop(), f"# {T} from {n} reference sites (fill)")
            else:
                left[(f, key)] = f"{n} ported sites disagree" if cand else "no ported reference site"
        else:
            left[(f, key)] = "no fill evidence kind"
    return got, left


def fill_text(f, text, got):
    """Writes each filled value of file `f` into its `-` cell with the evidence why; every other line is kept."""
    out = []
    for ln in text.splitlines():
        c = ln.split("\t", 3)
        if not ln.startswith("#") and len(c) >= 3 and c[2].strip() == "-" and (f, c[0]) in got:
            val, why = got[(f, c[0])]
            ln = "\t".join([c[0], c[1], h(val), why])
        out.append(ln)
    return "\n".join(out) + "\n"


def unfilled_rows(f, text):
    return [(f, c[0], c[1], c[3] if len(c) > 3 else "") for ln in text.splitlines() if not ln.startswith("#")
            and len(c := ln.split("\t", 3)) >= 3 and c[2].strip() == "-" and c[1].strip() != "-"]


def us_anchors(w, us_dir, rows):
    an = {}
    for prog in w.progs:
        sp = us_dir / f"symbols.{prog}.txt"
        if not sp.is_file():
            continue
        for _name, val in re.findall(rf"^(\w+) = ({HEX});", sp.read_text(), re.M):
            if unit := sym_unit(w, prog, int(val, 16)):
                an.setdefault(unit, set()).add(int(val, 16))
    for _, _, _, why in rows:
        if m := re.search(r"\b(main|rock_\d\d) ([0-9A-F]{8}) in no run", why):
            an.setdefault(m.group(1), set()).add(int(m.group(2), 16))
    return {u: sorted(s) for u, s in an.items()}


def fill_all(w, v, texts, us_dir, expect):
    """texts: {manual file: text} -> ({file: new text}, got, {(file, key): why left})."""
    rows = [r for f, t in sorted(texts.items()) for r in unfilled_rows(f, t)]
    bss = next((int(r[2], 16) for r in rows if r[1] == "main.bss_size"), None)
    hu = w.hdr[SRC]
    start = start_values(w, v, None if bss is None else hu["t_addr"] + hu["t_size"] + bss, expect)
    sites = ref_sites(w, start["gp"][2] if "gp" in start else None)
    got, left = fill_values(w, v, rows, us_anchors(w, us_dir, rows), sites, start)
    return {f: fill_text(f, t, got) for f, t in texts.items()}, got, left


def fill_owned(v, v_dir, us_dir, texts, got, left):
    """A `no unit` row left (an address in no program of the row's file: another overlay's) takes the value the same
    name and US address has in config/<v>/symbols|identity.<owner>.txt, owner a program whose US segment holds the
    address, when every such owner agrees (3.5b T4.c3: func_800E9FDC of rock_46..57 from rock_12). Mutates got/left."""
    owned = {}
    for p in sorted(v_dir.glob("*.txt")):
        m = re.fullmatch(r"(symbols|identity)\.(main|rock_\d\d)\.txt", p.name)
        us = us_dir / p.name
        if not m or not us.is_file():
            continue
        usv = dict(re.findall(rf"^(\w+) = ({HEX});", us.read_text(), re.M))
        seg = seg_range(us_dir, m.group(2))
        for name, val in re.findall(rf"^(\w+) = ({HEX});", p.read_text(), re.M):
            if name in usv and seg and seg[0] <= int(usv[name], 16) < seg[1]:
                owned.setdefault((name, int(usv[name], 16)), set()).add((int(val, 16), m.group(2)))
    for f, key, us, why in [r for f, t in sorted(texts.items()) for r in unfilled_rows(f, t)]:
        if (f, key) not in left or not why.endswith("no unit"):
            continue
        o = owned.get((key, int(us, 16)), set())
        if len({x for x, _ in o}) == 1:
            val = next(iter(o))[0]
            got[(f, key)] = (val, f"# {v.upper()} of {key} in {', '.join(sorted(q for _, q in o))} (fill: owner)")
            del left[(f, key)]
    return {f: fill_text(f, t, got) for f, t in texts.items()}


def cmd_fill(v):
    world, us_dir, v_dir = setup(v)
    texts = {p.name: p.read_text() for p in sorted(v_dir.glob("*.manual.txt"))}
    new, got, left = fill_all(world, v, texts, us_dir, EXPECT_BASE[v])
    new = fill_owned(v, v_dir, us_dir, texts, got, left)
    for f, t in new.items():
        if t != texts[f]:
            (v_dir / f).write_text(t)
    per = [f"{f.removesuffix('.manual.txt')} {sum(1 for k in got if k[0] == f)}/{sum(1 for k in left if k[0] == f)}"
           for f in sorted(texts) if any(k[0] == f for k in list(got) + list(left))]
    print(f"symport: {v}: fill: {len(got)} rows filled, {len(left)} left ({', '.join(per) or 'none'})")
    return 0


# ---------------------------------------------------------------- compare (needs a version build, 3.5b T4)


def read_elf(path):
    """An ELF32 LE: [[unit, vaddr, file offset of the load, bytes, {vaddr: reloc type}, [(vaddr, size, names)]]]."""
    b = path.read_bytes()
    if b[:4] != b"\x7fELF" or b[4] != 1 or b[5] != 1:
        raise Stop(f"{rel(path)}: not an ELF32 little-endian file")
    phoff, shoff = struct.unpack_from("<II", b, 0x1C)
    phnum, shentsize, shnum, shstrndx = struct.unpack_from("<HHHH", b, 0x2C)
    shs = [struct.unpack_from("<10I", b, shoff + i * shentsize) for i in range(shnum)]
    phs = [struct.unpack_from("<8I", b, phoff + i * 32) for i in range(phnum)]
    stro = shs[shstrndx][4]

    def nm(tab, o):
        return b[tab + o:b.index(b"\0", tab + o)].decode()

    secs = {}
    for i, (n, typ, flags, addr, off, size, *_r) in enumerate(shs):
        if typ != 1 or not flags & 2 or not size:  # PROGBITS, ALLOC
            continue
        lma = [p[3] + off - p[1] for p in phs if p[0] == 1 and p[1] <= off < p[1] + p[4]]
        if not lma:
            raise Stop(f"{rel(path)}: section {nm(stro, n)} in no LOAD segment")
        secs[i] = [nm(stro, n).lstrip("."), addr, lma[0], b[off:off + size], {}, []]
    for typ_want in (9, 2):  # REL, then SYMTAB
        for n, typ, _f, _a, off, size, link, info, _al, ent in shs:
            if typ == 9 == typ_want and info in secs:
                for o in range(off, off + size, 8):
                    ro, ri = struct.unpack_from("<II", b, o)
                    secs[info][4][ro] = ri & 0xFF
            elif typ == 2 == typ_want:
                stab = shs[link][4]
                fn = {}
                for o in range(off, off + size, ent):
                    sn, val, sz, inf, _o, ndx = struct.unpack_from("<IIIBBH", b, o)
                    if inf & 0xF == 2 and ndx in secs:  # STT_FUNC
                        f = fn.setdefault((ndx, val), [0, []])
                        f[0] = max(f[0], sz)
                        f[1].append((inf >> 4 != 1, nm(stab, sn)))  # globals first
                for (ndx, val), (sz, names) in fn.items():
                    secs[ndx][5].append((val, sz, [x for _, x in sorted(names)]))
    for s in secs.values():
        s[5].sort()
    return list(secs.values())


def word_class(old, new, relocated):
    if relocated or (old >> 26 in (2, 3) and old >> 26 == new >> 26):
        return "addr"
    if old >> 16 == new >> 16 and old >> 26 not in (0, 0x10, 0x11, 0x12):  # SPECIAL, COPn: low half is not an immediate
        return "imm"
    return "code"


RANK = {"imm": 0, "addr": 1, "code": 2}


def diff_list(v):
    """docs/ops/multi-version/<v>.diff.tsv -> {(program, version vram): US vram} of its non-identical rows (reloc-only,
    constant, code): the functions whose retail bytes differ from US, so a US-C build may differ there (3.5b T4.c8)."""
    path = ROOT / "docs" / "ops" / "multi-version" / f"{v}.diff.tsv"
    if not path.is_file():
        raise Stop(f"{rel(path)} not found: write it with python3 docs/ops/multi-version/classify.py")
    out = {}
    for ln in path.read_text().splitlines():
        r = ln.split("\t")
        if ln.startswith("#") or len(r) < 5 or r[4] == "identical" or not r[2].startswith("0x"):
            continue
        out[(r[0], int(r[2], 16))] = int(r[1], 16) if r[1].startswith("0x") else None  # JP version-only rows: US `-`
    return out


def compare_built(secs, retail, listed):
    """-> (functions, identical, [(unit, vram, names, words, class, listed)], [[unit, vram, words, file offset]]).
    listed: {(program, version vram)}, the diff list's non-identical rows."""
    n = same = 0
    bad, data, dwords, fwords = [], [], {}, set()
    for unit, base, lma, body, relocs, fns in secs:
        inside = bytearray(len(body))
        for k, (va, sz, names) in enumerate(fns):
            end = va + sz if sz else (fns[k + 1][0] if k + 1 < len(fns) else base + len(body))
            if k + 1 < len(fns):
                end = min(end, fns[k + 1][0])
            end = min(end, base + len(body))
            a, z = va - base, end - base
            inside[a:z] = b"\1" * (z - a)
            n += 1
            ws, cls = 0, "imm"
            for o in range(a & ~3, z, 4):
                b1 = body[o:o + 4]  # the section's last word may be partial: compare the bytes it has (T4.c8)
                w1 = int.from_bytes(b1.ljust(4, b"\0"), "little")
                r = retail[lma + o:lma + o + len(b1)]
                w0 = int.from_bytes(r.ljust(4, b"\0"), "little") if len(r) == len(b1) else None
                if w0 != w1:
                    ws += 1
                    c = "code" if w0 is None else word_class(w0, w1, base + o in relocs)
                    cls = max(cls, c, key=RANK.get)
            if ws:
                bad.append((unit, va, names, ws, cls, (unit, va) in listed))
            else:
                same += 1
        for c in range(0, len(body), 4096):  # differing bytes outside functions, as file words
            if body[c:c + 4096] == retail[lma + c:lma + c + 4096]:
                continue
            for i in range(c, min(c + 4096, len(body))):
                f = lma + i
                if inside[i]:
                    fwords.add(f & ~3)
                elif i >= len(retail) - lma or body[i] != retail[f]:
                    dwords.setdefault(f & ~3, (unit, base + i - (f & 3)))
    for f in sorted(set(dwords) - fwords):  # ranges of consecutive file words: [unit, vram, words, file offset]
        if data and data[-1][3] + 4 * data[-1][2] == f:
            data[-1][2] += 1
        else:
            data.append([*dwords[f], 1, f])
    return n, same, bad, data


def compare_paths(world, v, prog):
    bdir = ROOT / "build" / v
    if not bdir.is_dir():
        raise Stop(f"build/{v}/ not found: build the version first (make VERSION={v})")
    elf = bdir / f"{prog}.elf"
    if not elf.is_file():
        raise Stop(f"{rel(elf)} not found: build it (make VERSION={v} {rel(elf)})")
    x = ROOT / "extracted" / v
    return elf, (x / "iso" / world.exe[v] if prog == MAIN else x / "rock" / f"{prog[5:]}.bin")


def report_compare(v, a, res):
    n, same, bad, data = res
    lst = sum(1 for x in bad if x[5])
    print(f"symport: {v}: compare {a}: {n} functions, {same} identical, {len(bad)} differ "
          f"({lst} on the diff list, {len(bad) - lst} not)")
    for unit, va, names, ws, cls, on in bad:
        if not on:
            print(f"  {unit}\t{h8(va)}\t{names[0]}\t{ws} words\t{cls}")
    k = sum(r[2] for r in data)
    print(f"symport: {v}: compare {a}: data: {k} words differ outside functions"
          + (" (first: " + ", ".join(f"{u} {h8(x)}+{w}" for u, x, w, _f in data[:8]) + ")" if data else ""))
    return len(bad), lst


def cmd_compare(v, prog=None, control=False):
    if v not in VERSIONS:
        raise Stop(f"--version {v}: one of {', '.join(VERSIONS)}")
    if not (ROOT / "build" / v).is_dir():  # before the world: the build is the missing input
        raise Stop(f"build/{v}/ not found: build the version first (make VERSION={v})")
    world, us_dir, _ = setup(v)
    listed = set(diff_list(v))  # (program, version vram) of the diff list's non-identical rows (T4.c8; was differ()'s names)
    progs = [prog] if prog else sorted(p.stem for p in us_dir.glob("*.yaml") if p.stem in world.progs)
    rc = nd = nk = 0
    caught = set()
    for a in progs:
        if a not in world.progs:
            raise Stop(f"--prog {a}: no such program")
        elf, ret = compare_paths(world, v, a)
        secs, retail = read_elf(elf), ret.read_bytes()
        for s in secs:
            s[0] = a  # functions are keyed by program, as the diff list
        if control:
            r, c = compare_control(v, a, secs, retail, listed)
            rc, caught = rc | r, caught | c
            continue
        d, k = report_compare(v, a, compare_built(secs, retail, listed))
        nd, nk = nd + d, nk + k
    if control:
        for on in {False, True} - caught:
            print(f"symport: compare control: no {'listed' if on else 'unlisted'} case caught in any program")
            rc = 1
        print(f"symport: compare control {'OK' if not rc else 'FAILED'}")
        rc |= cmd_symbols(world, v, us_dir, progs, control=True)
        return rc
    print(f"compare: {v}: {nd} differ, {nk} explained, {nd - nk} unexplained")
    sb = cmd_symbols(world, v, us_dir, progs)
    return 1 if nd > nk or sb else 0


def compare_control(v, a, secs, retail, listed):
    """One identical function and one listed one, each with one built word flipped in memory, must be reported."""
    n, same, bad, _ = compare_built(secs, retail, listed)
    bad_at = {(x[0], x[1]) for x in bad}
    pick = {}
    for s in secs:
        for va, sz, names in s[5]:
            if sz >= 8 and (s[0], va) not in bad_at:
                on = (s[0], va) in listed
                pick.setdefault(on, (s, va, names))
    ok, caught = True, set()
    for on in (False, True):
        if on not in pick:  # a program whose every function is (or none is) on the diff list (T4.c8); the run needs each case once
            print(f"symport: compare control {a}: no identical {'listed' if on else 'unlisted'} function of 8 bytes "
                  f"or more (case not checked here)")
            continue
        s, va, names = pick[on]
        o = va - s[1]
        keep = s[3]
        body = bytearray(keep)
        body[o:o + 4] = (int.from_bytes(body[o:o + 4], "little") ^ 0x04000000).to_bytes(4, "little")  # opcode bit
        s[3] = bytes(body)
        n2, same2, bad2, _ = compare_built(secs, retail, listed)
        s[3] = keep
        hit = [x for x in bad2 if (x[0], x[1]) == (s[0], va)]
        good = n2 == n and same2 == same - 1 and len(hit) == 1 and hit[0][5] == on and hit[0][3] == 1
        print(("caught: " if good else "FAIL: ") + f"{a} {s[0]} {h8(va)} {names[0]} flipped "
              f"({'listed' if on else 'unlisted'}): {hit[0][4] if hit else 'not reported'}")
        ok = ok and good
        if good:
            caught.add(on)
    return (0 if ok else 1), caught


def elf_symbols(path):
    """Every named symbol of an ELF32 LE that a name could be ported for: [(name, value)]. FILE symbols, section
    symbols, local absolute ones (assembler equates) and `.`/`L` labels are left out (3.5b T5.c3)."""
    b = path.read_bytes()
    shoff = struct.unpack_from("<I", b, 0x20)[0]
    shentsize, shnum = struct.unpack_from("<HH", b, 0x2E)
    shs = [struct.unpack_from("<10I", b, shoff + i * shentsize) for i in range(shnum)]
    out = []
    for _n, typ, _f, _a, off, size, link, _i, _al, ent in shs:
        if typ != 2:
            continue
        stab = shs[link][4]
        for o in range(off, off + size, ent):
            sn, val, _sz, inf, _o, ndx = struct.unpack_from("<IIIBBH", b, o)
            name = b[stab + sn:b.index(b"\0", stab + sn)].decode()
            if not name or name[0] in ".L" or inf & 0xF in (3, 4) or ndx == 0 or (inf >> 4 == 0 and ndx == 0xFFF1):
                continue
            out.append((name, val))
    return out


def retail_sites(secs, retail, gp):
    """{value: count} of the reference shapes in the retail bytes under the ELF's sections: lui and its lo user
    (pair_j), gp-relative ops (gp given), jal targets, aligned words in 80000000..801FFFFF (as ref_sites, read
    directly in the version's own file)."""
    cnt = {}
    for _u, base, lma, body, _r, _f in secs:
        n = min(len(body), len(retail) - lma) // 4
        ws = struct.unpack_from(f"<{n}I", retail, lma)
        for k, wd in enumerate(ws):
            va = base + 4 * k
            vals = []
            if wd >> 26 == 0x0F and (wd >> 16) & 31 not in (0, 28):
                rt, end = (wd >> 16) & 31, 65  # every lo user of the lui's rt in the 64 words after it (a hoisted
                for j in range(1, 65):         # lui serves several), until rt is written or past a jump's delay slot
                    if k + j >= len(ws) or j >= end:
                        break
                    u = ws[k + j]
                    if u >> 26 in SCAN_LO_OPS and (u >> 21) & 31 == rt:
                        vals.append(pair_value(wd, u))
                    if dest_reg(u) == rt:
                        break
                    if u >> 26 in (0x02, 0x03) or (u >> 26 == 0 and u & 0x3F in (0x08, 0x09)):
                        end = j + 2
            elif wd >> 26 in GP_OPS and (wd >> 21) & 31 == 28 and wd >> 16 != 0x279C and gp is not None:
                vals.append((gp + s16(wd & 0xFFFF)) & MASK)
            elif wd >> 26 == 0x03:
                vals.append(((va + 4) & 0xF0000000) | (wd & 0x3FFFFFF) << 2)
            if 0x80000000 <= wd < 0x80200000:
                vals.append(wd)
            for x in vals:
                cnt[x] = cnt.get(x, 0) + 1
    return cnt


class Proof:
    """compare's symbol proof state for version v (3.5b T5.c3 main; T6.c3 every overlay): the oracle's and the diff
    list's rows keyed by unit, and per program (lazily) its built ELF's symbols, sections, retail bytes and reference
    sites, its US values (config/us/symbols|identity.<prog>.txt) and the fill's ports of US values in no run."""

    def __init__(self, world, v, us_dir):
        self.w, self.v, self.us_dir = world, v, us_dir
        self.ofn, self.dif, self.progs, self.us, self.fill = {}, {}, {}, {}, None
        for ln in (ROOT / "config" / f"oracle.{v}.functions.tsv").read_text().splitlines():
            r = ln.split("\t")  # unit vram name words state build_file build_address (main: vram; rock_NN: archive)
            if not ln.startswith("#") and len(r) > 6 and r[0] in world.progs and r[6].startswith("0x"):
                p, ba = world.progs[r[0]], int(r[6], 16)
                self.ofn.setdefault((r[0], r[2]), ba if r[0] == MAIN else p.v_vram0 + ba - p.v_off - p.hdr)
        for ln in (ROOT / "docs" / "ops" / "multi-version" / f"{v}.diff.tsv").read_text().splitlines():
            r = ln.split("\t")
            if (not ln.startswith("#") and len(r) >= 5 and r[0] in world.progs and r[1].startswith("0x")
                    and r[2].startswith("0x")):
                self.dif.setdefault((r[0], int(r[1], 16)), int(r[2], 16))

    def prog(self, a):
        """-> (symbols [(name, value)], sections, retail bytes, sites) of program a's built ELF."""
        if a not in self.progs:
            elf, ret = compare_paths(self.w, self.v, a)
            secs, syms, retail = read_elf(elf), elf_symbols(elf), ret.read_bytes()
            self.progs[a] = (syms, secs, retail, retail_sites(secs, retail, dict(syms).get("_gp")))
        return self.progs[a]

    def usv(self, a):
        """-> ({name: US value} of config/us/symbols|identity.<a>.txt, [US segment start, end) or None)."""
        if a not in self.us:
            usv = {}
            for f in (f"symbols.{a}.txt", f"identity.{a}.txt"):
                p = self.us_dir / f
                if p.is_file():
                    usv.update({n: int(x, 16) for n, x in re.findall(rf"^(\w+) = ({HEX});", p.read_text(), re.M)})
            self.us[a] = (usv, seg_range(self.us_dir, a))
        return self.us[a]

    def ported(self, unit, name, u):
        """US value u of `unit` in no proven run: the fill's ported reference sites (fill_values; every site into
        [US value, next anchor) agrees) -> (value, sites) or None. One row at a time: its range ends at the next US
        symbol, not at another unported row (the row's own anchor changes neither)."""
        if self.fill is None:
            start = start_values(self.w, self.v, None, EXPECT_BASE[self.v])
            self.fill = (start, ref_sites(self.w, start["gp"][2] if "gp" in start else None),
                         us_anchors(self.w, self.us_dir, []))
        start, rs, an = self.fill
        got, _left = fill_values(self.w, self.v, [("proof", name, h8(u), f"# {unit} {u:08X} in no run")], an, rs, start)
        return next(((val, int(re.search(r"from (\d+) reference sites", why).group(1))) for val, why in got.values()),
                    None)


def symbol_proof(pf, a, plant=None):
    """Every symbol of the built ELF of program a against independent evidence (3.5b T5.c3 main, T6.c3 every overlay).
    Primary: a version-only name (`<kind>_<v>_<ADDR8>`) its spelled address; else, by the name's US value
    (config/us/symbols|identity.<a>.txt), config/oracle.<v>.functions.tsv (by unit and name),
    docs/ops/multi-version/<v>.diff.tsv (by unit and US vram), the fill's port, or the proven map port (world.port).
    Sites: how many reference shapes in the retail file encode the value (retail_sites). A symbol is proven when the
    primary agrees or >= 2 sites encode its value; a mismatch when a primary disagrees and no site encodes the value;
    single-site: 1 site encodes it and none the primary's; unproven: neither. An overlay's ELF also carries names
    another program owns (main's, or another overlay's at a US address of that overlay's segment): one the owner's
    ELF defines at the same value is the owner's (`as main`/`as overlay`, proven by the owner's own proof), at another
    value a mismatch; one no owner defines is proven by its owner unit's evidence. plant: (name, delta) moves one
    symbol before the check (the control). -> (mismatches, lines)."""
    w, v = pf.w, pf.v
    syms, _secs, _retail, own_sites = pf.prog(a)
    names = dict(syms)
    if plant:
        names[plant[0]] = (names[plant[0]] + plant[1]) & MASK
    usv, seg = pf.usv(a)
    spelled = re.compile(rf"(?:func|D|jtbl|jpt|sym)_{v}_([0-9A-F]{{8}})")
    linker = re.compile(r"(?:header|main|main_bss|rock_\d\d|rock_\d\d_bss)_[A-Za-z_]+|gcc2_compiled\.|__gnu_compiled_c"
                        r"|__romPos|_MACRO_INC_GUARD")
    tally = {"primary": 0, "sites": 0, "sites over primary": 0, "single-site": 0, "unproven": 0, "mismatch": 0}
    lines = []
    for name in sorted(names):
        val = names[name]
        m = spelled.fullmatch(name)
        sites = own_sites
        if m:
            prim, kind = int(m.group(1), 16), "spelled"
        elif name.endswith(".NON_MATCHING") and name[:-13] in names:  # INCLUDE_ASM's alias of the function
            prim, kind = names[name[:-13]], "alias"
        elif linker.fullmatch(name):
            tally["linker"] = tally.get("linker", 0) + 1  # splat's segment bounds (config/<v>/<prog>.yaml), gcc unit
            continue                                      # markers, the link's own: no address a name was ported to
        else:
            u = usv.get(name)
            unit = a
            if a != MAIN and not (u is not None and seg and seg[0] <= u < seg[1]):  # a name another program owns
                if u is None or u < w.main_end:
                    owners = [MAIN] if u is not None or name in dict(pf.prog(MAIN)[0]) else []
                else:  # overlays share slots: every overlay whose US segment holds u and whose ELF defines the name
                    owners = [b for b in sorted(w.progs) if b not in (MAIN, a) and (s := pf.usv(b)[1])
                              and s[0] <= u < s[1] and name in dict(pf.prog(b)[0])]
                hits = [(b, d[name]) for b in owners if name in (d := dict(pf.prog(b)[0]))]
                same = next((b for b, x in hits if x == val), None)
                if same:  # the owner's ELF defines it at this value: proven by the owner's own proof
                    k = "as main" if same == MAIN else "as overlay"
                    tally[k] = tally.get(k, 0) + 1
                    continue
                if hits:
                    prim, kind, sites = hits[0][1], f"{hits[0][0]} ELF", pf.prog(hits[0][0])[3]
                    unit = None
                elif owners:
                    unit, sites = owners[0], pf.prog(owners[0])[3]
                    if u is None:
                        u = pf.usv(MAIN)[0].get(name)
            if unit is not None:
                if u is None:
                    prim, kind = None, "no US value"
                else:
                    q = w.port(unit, u)
                    pt = pf.ported(unit, name, u) if (unit, name) not in pf.ofn and (unit, u) not in pf.dif \
                        and isinstance(q, str) else None
                    prim, kind = (pf.ofn[(unit, name)], "oracle") if (unit, name) in pf.ofn else \
                        (pf.dif[(unit, u)], "diff") if (unit, u) in pf.dif else \
                        (pt[0], f"ported {pt[1]} sites") if pt and pt[1] >= 2 else \
                        (None, "none") if isinstance(q, str) else (q[0], "map")
                    if unit != a:
                        kind = f"{unit} {kind}"
        n = sites.get(val, 0)
        if prim == val:
            c = "primary"
        elif n >= 2:
            c = "sites" if prim is None else "sites over primary"
        elif prim is not None and n == 0:
            c = "mismatch"
        elif n == 1 and (prim is None or sites.get(prim, 0) == 0):
            c = "single-site"
        elif prim is not None:
            c = "mismatch"
        else:
            c = "unproven"
        tally[c] += 1
        if c not in ("primary", "sites"):
            lines.append(f"  {c}\t{name}\t{h8(val)}\t{kind} {h8(prim) if prim is not None else '-'}\t{n} sites")
    print(f"symport: {v}: symbols {a}: {len(names)} checked, " + ", ".join(f"{k} {x}" for k, x in tally.items()))
    return tally["mismatch"], lines, tally


def cmd_symbols(world, v, us_dir, progs, control=False):
    """compare's symbol proof of each program (prints its tally and every non-plain line, then the total); control: a
    proven function moved by 0x14 must come out a mismatch, in main and in the first overlay that has one (T6.c3)."""
    pf = Proof(world, v, us_dir)
    if not control:
        bad, tot = 0, {}
        for a in progs:
            b, lines, tally = symbol_proof(pf, a)
            for ln in lines:
                print(ln)
            bad += b
            for k, x in tally.items():
                tot[k] = tot.get(k, 0) + x
        print(f"symport: {v}: symbols: {len(progs)} programs, " + ", ".join(f"{k} {x}" for k, x in tot.items()))
        return 1 if bad else 0
    rc = 0
    for a in [MAIN] if MAIN in progs else []:
        rc |= symbols_control(pf, a)
    over = [a for a in progs if a != MAIN]
    for a in over:
        if (r := symbols_control(pf, a, quiet=True)) is not None:
            rc |= r
            break
    else:
        if over:
            print("symport: symbols control: no map-proven overlay function to plant")
            rc = 1
    print(f"symport: symbols control {'OK' if not rc else 'FAILED'}")
    return rc


def symbols_control(pf, a, quiet=False):
    """One map-proven function of program a moved by 0x14 must come out a mismatch (one more than unplanted) -> rc, or
    None when a has no such function and quiet."""
    names = dict(pf.prog(a)[0])
    usv, seg = pf.usv(a)
    pick = next((n for n in sorted(names) if re.fullmatch(r"func_8[0-9A-F]{7}", n)
                 and (a == MAIN or seg and seg[0] <= int(n[5:], 16) < seg[1])
                 and not isinstance(q := pf.w.port(a, int(n[5:], 16)), str) and q[0] == names[n]), None)
    if pick is None:
        if quiet:
            return None
        print(f"symport: symbols control: no map-proven function of {a} to plant")
        return 1
    bad, lines, _t = symbol_proof(pf, a)
    if not quiet:
        for ln in lines:
            print(ln)
    bad2, lines2, _t = symbol_proof(pf, a, plant=(pick, 0x14))
    hit = [ln for ln in lines2 if f"\t{pick}\t" in ln and ln.startswith("  mismatch")]
    ok = bad2 == bad + 1 and len(hit) == 1
    print(("caught: " if ok else "FAIL: ") + f"symbols {a} {pick} moved +0x14: "
          f"{hit[0].strip() if hit else 'not reported'}")
    return 0 if ok else 1


# ---------------------------------------------------------------- self-test (invented fixtures, no game data)

FX_PROGS = {MAIN: Prog(0x80010000, 0x80010000, HDR, 0, 0, 0x2000, 0x2000, "main"),
            "rock_01": Prog(0x801EA000, 0x801EA048, 0, 0x1000, 0x1800, 0x400, 0x3F8, "rock")}
FX_FILES = ("main.yaml", "symbols.main.txt", "carve.main.mk", "rock_01.yaml", "symbols.rock_01.txt",
            "identity.main.txt")


def fx_world(v, map_text=None, min_words=2):
    """The fixture world: fixtures/symport/map.tsv over FX_PROGS (rock_01: US base 801EA000 at archive 0x1000, the
    version's 801EA048 at 0x1800), every word 1 (equal everywhere as zeros were, and no zero tail, T4.c3)."""
    path = FIXTURES / "map.tsv"
    if map_text is not None:
        path = phase_scratch(ROOT) / "symport-selftest" / "map.tsv"
        path.write_text(map_text)
    words = {ver: {"main": b"\1\0\0\0" * 0x800, "rock": b"\1\0\0\0" * 0x700} for ver in (SRC, v)}
    w = World(convert_runs(read_runs(path), FX_PROGS, "map.tsv"), FX_PROGS, words, tag=v.upper(), min_words=min_words)
    w.exe = {SRC: "FIXTURE.EXE", v: "FIXTURE.EXE"}
    w.sha = {MAIN: "1" * 40, "rock_01": "2" * 40}
    return w


def selftest():
    ok = True

    def expect(cond, label, kind="ok"):
        nonlocal ok
        print((f"{kind}: " if cond else "FAIL: ") + label)
        ok = ok and cond

    out = phase_scratch(ROOT) / "symport-selftest"
    shutil.rmtree(out, ignore_errors=True)
    out.mkdir(parents=True)
    for v in VERSIONS:
        selftest_version(v, out, lambda c, label, kind="ok", v=v: expect(c, f"{v}: {label}", kind))
    if ok:
        shutil.rmtree(out)
        print("symport: control OK")
        return 0
    print(f"symport: control FAILED (scratch kept: {rel(out)})")
    return 1


def fx_port(v, us_dir, v_dir, world=None):
    w = world or fx_world(v)
    return port_all(w, v, us_dir, v_dir, SRC, v, set())


def syms_of(gen, f="symbols.main.txt"):
    return dict(re.findall(rf"^(\w+) = ({HEX});", gen[f], re.M))


def selftest_version(v, out, expect):
    us_dir, v_dir = out / v / SRC, out / v / v
    us_dir.mkdir(parents=True)
    v_dir.mkdir(parents=True)
    for f in FX_FILES:
        shutil.copy(FIXTURES / f, us_dir / f)
    planted = {f: (FIXTURES / f"only.{f}").read_text().replace("<v>", v) for f in ("symbols.main.manual.txt",
                                                                                  "main.manual.txt")}
    (v_dir / "symbols.main.manual.txt").write_text((FIXTURES / "symbols.main.manual.txt").read_text()
                                                   + planted["symbols.main.manual.txt"])
    (v_dir / "main.manual.txt").write_text(planted["main.manual.txt"])
    gen, mans, stale, syms, nman = fx_port(v, us_dir, v_dir)
    write_out(v_dir, gen, mans)
    (v_dir / "check.main.sha").write_text("x\n")  # T1's files are never extra
    (v_dir / "medium.sha1").write_text("x\n")
    base = report_check(v, v, compare(v_dir, fx_port(v, us_dir, v_dir)[0]))
    expect(base == 0, "check green on the fresh port (baseline for the plants)")

    # plant 1: a hand edit in a generated file
    p = v_dir / "symbols.main.txt"
    keep = p.read_text()
    p.write_text(keep.replace("0x80010240", "0x80010244"))
    expect(report_check(v, v, compare(v_dir, fx_port(v, us_dir, v_dir)[0])) == 1,
           "plant 1: check refuses a hand edit of a generated file (rc 1)", "caught")
    p.write_text(keep)

    # plant 2: a wrong ported value (run 2's build address off by 4) and a wrong member base
    bad = (FIXTURES / "map.tsv").read_text().replace("0x80010200\t64\tFIXTURE.EXE\t0x80010240",
                                                     "0x80010200\t64\tFIXTURE.EXE\t0x80010244")
    g2 = fx_port(v, us_dir, v_dir, fx_world(v, bad))[0]
    expect(bad != (FIXTURES / "map.tsv").read_text() and syms_of(g2).get("func_80010200") != "0x80010240"
           and syms_of(g2).get("func_80010200") == "0x80010244",
           "plant 2: a wrong run offset gives a wrong ported value the golden 0x80010240 refuses", "caught")
    expect(compare(v_dir, g2) != [], "plant 2: check refuses the tree the wrong value would write", "caught")
    try:
        selftest_bases(v, wrong=True)
        expect(False, "plant 2: a member base off its expected shift stops", "caught")
    except Stop as e:
        expect("base mismatch" in str(e), f"plant 2: a member base off its expected shift stops ({e})", "caught")

    expect(syms_of(gen, "identity.main.txt") == {"D_80010220": "0x80010260"},
           "identity.main.txt ports by the same run rules (D_80010220 -> run 2's +0x40)")

    # plant 3: D_80010400 only a one-word run (+0x80) covers
    sym = syms_of(gen)
    man = mans["symbols.main.manual.txt"] or ""
    expect("D_80010400" not in sym and "D_80010400\t0x80010400\t-\t# main 80010400 in no run" in man,
           "plant 3: a symbol only a one-word run covers is not ported by it (manual row)", "caught")
    t_us, t_v = out / v / "teeth-us", out / v / "teeth-v"  # symbols only: the one-word run also ends run 2's carry
    t_us.mkdir()
    t_v.mkdir()
    shutil.copy(FIXTURES / "symbols.main.txt", t_us / "symbols.main.txt")
    g1 = fx_port(v, t_us, t_v, fx_world(v, min_words=1))[0]
    expect(syms_of(g1).get("D_80010400") == "0x80010480",
           "plant 3 teeth: with one-word runs allowed it would port to 0x80010480", "caught")

    # clean control
    expect(sym.get("D_800100F8") == "0x800100F8", "symbol two words below run 1's end ports by run 1 (+0)")
    expect("D_800100FC" not in sym and "D_80010100" not in sym
           and "D_800100FC\t0x800100FC\t-\t# main 800100FC in no run (a run's last word or end; its offset "
           "changes)" in man
           and "D_80010100\t0x80010100\t-\t# main 80010100 in no run (a run's last word or end;" in man,
           "run 1's last word and exclusive end are refused: the offset changes after run 1")
    expect(sym.get("func_80010200") == "0x80010240", "symbol above the boundary ports by run 2 (+0x40)")
    expect("D_80010180" not in sym and "D_80010180\t0x80010180\t-\t# main 80010180 in no run" in man,
           "a gap symbol is left out and lands in the manual file with -")
    expect(sym.get("D_80010190") == "0x800101D0", "a filled manual value is used")
    expect("# hand note: kept" in man, "a hand comment in the manual file is kept")
    expect(("symbols.main.manual.txt", "D_8001FFF0") in stale and "D_8001FFF0\t" in man, "a filled stale row is kept")
    expect("D_8001FFF4" not in man, "an unfilled stale row is dropped")
    vo = f"func_{v}_80010250"
    expect(f"// {v}-only symbols: {v}/symbols.main.manual.txt\n{vo} = 0x80010250; // type:func\n"
           in gen["symbols.main.txt"], "a version-only symbol row is appended")
    expect(syms == 9, f"symbols ported: 3 main + 1 version-only + 4 rock_01 + 1 identity ({syms})")
    expect(planted["symbols.main.manual.txt"] in man and not any(k == vo for _, k in stale),
           "a version-only symbol row stays verbatim in the manual file, never stale")
    y = gen["main.yaml"]
    expect(f"      - [0xA40, asm, 10200]\n      - [0xA50, asm, {vo}]\n      - [0xB40, data, 10300]\n" in y,
           "a version-only yaml row sits before the first greater generated row")
    expect("  gp_value: 0x80010080\n" in y and "  target_path: extracted/" + v + "/iso/FIXTURE.EXE\n" in y
           and f"    - config/{v}/symbols.main.txt\n" in y and "sha1: " + "1" * 40 + "\n" in y,
           "gp_value by run; paths us -> v; sha1 from the version check list")
    expect(f"    bss_size: {MANUAL}  # {v}/main.manual.txt\n" in y and "type: bss" not in y,
           "an unfilled scalar is SYMPORT-MANUAL; an unfilled list row is left out")
    expect(y.startswith(f"# {v}/main.yaml -- generated by tools/mmx6/symport.py port --version {v}")
           and "# invented: kept verbatim 0x80010000\n" in y, "generated header line; comments kept verbatim")
    r = gen["rock_01.yaml"]
    rs = syms_of(gen, "symbols.rock_01.txt")
    expect("    vram: 0x801EA048\n" in r and "      - [0x40, c, 1EA040]\n" in r and "  - [0x3F8]\n" in r,
           "overlay: vram = member base, rows by archive offset - TOC start, end = the version member size")
    expect(rs.get("D_801EA010") == "0x801EA058" and rs.get("D_80010080") == "0x80010080",
           "overlay symbols by the member's runs; an exe symbol an overlay names by main's")
    expect(rs.get("D_801EA100") == "0x801EA148", "the exclusive end of the last run ports by it (no offset change)")
    expect(gen["carve.main.mk"].endswith("$(B)/src/main/10100.c.o: CFLAGS_10100 := -O2 -G0 -Iinclude/" + v + "\n"),
           "carve rules copied by unit name, us path components -> v")
    expect(nman == 9, f"manual rows needed: 6 symbols, main.bss_size, main.vram:0x80011800, main.row:0x900 ({nman})")
    d = differ(fx_world(v), us_functions(fx_world(v), us_dir))
    expect([(x[0], x[2], x[3]) for x in d] == [(MAIN, "func_80010140", "c")],
           f"diff: the one US function no single run covers, in a c unit ({d})")
    gen2, mans2, _, _, _ = fx_port(v, us_dir, v_dir)
    expect(gen2 == gen and mans2 == mans, "a second port is identical")
    expect(report_check(v, v, compare(v_dir, gen2)) == 0, "check green on the fresh port, T1 files not extra")
    (v_dir / "extra.txt").write_text("x\n")
    expect(report_check(v, v, compare(v_dir, gen2)) == 1, "check refuses an extra file")
    (v_dir / "extra.txt").unlink()
    mp = v_dir / "symbols.main.manual.txt"
    mp.write_text(mp.read_text() + "# another hand note\n")
    expect(report_check(v, v, compare(v_dir, fx_port(v, us_dir, v_dir)[0])) == 0, "check accepts a manual-file edit")
    expect(selftest_bases(v) == {1: 0x801EA048}, "member base from the ported site: jal BinSeek, lui/ori a1")
    selftest_gaps(v, expect)
    selftest_fill(v, expect)
    selftest_identity(v, out, us_dir, expect)


def selftest_identity(v, out, us_dir, expect):
    """plant 4: a fixture C unit names D_80010210 (no row) besides rowed and ignorable names: check refuses."""
    t, i_us = out / v / "ctree", out / v / "ident-us"
    shutil.copytree(us_dir, i_us)
    (t / "config").mkdir(parents=True)
    (t / "src" / MAIN).mkdir(parents=True)
    (t / "config" / "c_units.txt").write_text("main 10100\n")
    (t / "src" / MAIN / "10100.c").write_text(
        '#include "common.h"\nextern s32 D_800100F8; /* D_80010444 */\n#define func_80010600 func_80010200\n'
        "s32 D_80010210; // a C-defined name with no row\nvoid func_80010200(void) { func_80010600(); }\n"
        "void func_80010280(void);\n"
        "s32 *p = (s32 *)&D_1F800000;\n"
        "extern s32 D_80010230; s32 g(void) { return D_80010230; }\n"  # T4.c5: a plain use before its #define span
        "#define D_80010230 D_800100F8\ns32 h(void) { return D_80010230; }\n#undef D_80010230\n"
        '#define D_80010234 D_800100F8\n#include "inc.c"\n#undef D_80010234\n')  # under the macro: no row
    (t / "src" / MAIN / "inc.c").write_text("s32 k(void) { return D_80010234; }\n")
    miss, _, _ = identity_rows(t, i_us, 0x80010000, 0x801EA000)
    expect(miss == {"symbols.main.txt": {"D_80010210": 0x80010210, "func_80010280": 0x80010280,
                                         "D_80010230": 0x80010230}},
           f"identity: the C names lacking a row (comments, #defines, scratchpad left out) ({miss})")
    expect(report_identity(v, miss, True) == 1, "plant 4: check refuses a C name with no identity row (rc 1)", "caught")
    write_identity(i_us, miss, lambda p: {0x80010210, 0x80010280})  # both US function starts (D_80010210 planted)
    again = identity_rows(t, i_us, 0x80010000, 0x801EA000)[0]
    sym, ident = (i_us / "symbols.main.txt").read_text(), (i_us / "identity.main.txt").read_text()
    expect(report_identity(v, again, True) == 0 and "D_80010210 = 0x80010210;\n" in ident,
           "identity writes the rows; check then passes")
    expect("D_80010210" not in sym, "plant 5: a D_ identity row lands in identity.main.txt, never in symbols "
           "(even at a US function start)", "caught")
    expect("func_80010280 = 0x80010280; // type:func\n" in sym and "func_80010280" not in ident,
           "a plain func_ row at a US function start lands in symbols.main.txt")


def selftest_bases(v, wrong=False):
    """A version exe whose ported site 80010010 is jal 80010020 (BinSeek here) with lui/ori a1 801EA048 before it."""
    exe = bytearray(HDR + 0x100)
    struct.pack_into("<I", exe, HDR + 0x08, 0x3C05801E)  # lui a1, 0x801E
    struct.pack_into("<2I", exe, HDR + 0x10, 0x0C004008, 0x34A5A048)  # jal 80010020; ori a1, a1, 0xA048
    main = Prog(0x80010000, 0x80010000, HDR, 0, 0, len(exe), len(exe), "main")
    wm = World({MAIN: [(0x80010000, 0x40, HDR)]}, {MAIN: main}, tag=v.upper())

    def vword(a):
        o = a - 0x80010000 + HDR
        return struct.unpack_from("<I", exe, o)[0] if HDR <= o <= len(exe) - 4 else None

    exp = {0x801EA000: 0x801EA000 if wrong else 0x801EA048}
    return derive_bases(wm, vword, [(0x80010010, 0x801EA000, [1])], exp, binseek=0x80010020)


def gap_world(v, us, tg, runs):
    main = Prog(0x80010000, 0x80010000, HDR, 0, 0, len(us), len(tg), "main")
    return World({MAIN: [(rv, n, ba - 0x80010000 + HDR) for rv, n, ba in runs]}, {MAIN: main},
                 {SRC: {"main": bytes(us)}, v: {"main": bytes(tg)}}, tag=v.upper())


def selftest_gaps(v, expect):
    """Four main runs at +0x10; gap 80010040..50 holds a pointer that ports (proven), gap 80010090..A0 a word that
    differs (refused), gap 800100E0..F0 a lui/addiu pair and a jal whose US values port (proven by shape)."""
    us, tg = bytearray(HDR + 0x200), bytearray(HDR + 0x200)
    struct.pack_into("<I", us, HDR + 0x44, 0x80010008)
    struct.pack_into("<I", tg, HDR + 0x54, 0x80010018)
    struct.pack_into("<I", us, HDR + 0x94, 0x1234)
    struct.pack_into("<I", tg, HDR + 0xA4, 0x1235)
    struct.pack_into("<3I", us, HDR + 0xE0, 0x3C048001, 0x24840008, 0x0C004004)  # lui/addiu a0 80010008, jal 80010010
    struct.pack_into("<3I", tg, HDR + 0xF0, 0x3C048001, 0x24840018, 0x0C004008)  # their ports, +0x10
    runs = [(0x80010000, 16, 0x80010010), (0x80010050, 16, 0x80010060), (0x800100A0, 16, 0x800100B0),
            (0x800100F0, 4, 0x80010100)]
    world = gap_world(v, us, tg, runs)
    keep = {u: list(r) for u, r in world.map_runs.items()}
    got = world.prove_gaps(v)
    expect(got == (2, 8, 1), f"gap proof counts (2 proven, 8 words, 1 left): {got}")
    expect(world.port(MAIN, 0x80010044) == (0x80010054, HDR + 0x54), "a gap whose pointer word ports becomes a run")
    expect(isinstance(world.port(MAIN, 0x80010094), str), "a gap with a differing word stays in no run")
    expect(not isinstance(world.port(MAIN, 0x800100E4), str), "a gap of a ported lui/addiu pair and jal becomes a run")
    expect(world.map_runs == keep, "the map runs are kept apart from proven gaps")


def selftest_fill(v, expect):
    """One main run at +0 over a planted __start and its references; the target moves gp +0x14, the bss end to the
    expected stage base, objects +0x20 (pair), gp (+0x20) and +0x30 (data word); D_80010600 has a pair (+0x20) and a
    word (+0x30): disagree."""
    end = EXPECT_BASE[v][0x800E9860]
    us, tg = bytearray(HDR + 0x200), bytearray(HDR + 0x210)
    code = [0x3C1C8001, 0x279C0180, 0x3C03800F, 0x24639860, 0x3C048001, 0x8C840404, 0x8F820010, 0x3C058001, 0x8CA50600]
    struct.pack_into("<9I", us, HDR, *code)
    code[1], code[5], code[6], code[8] = 0x279C0194, 0x8C840424, 0x8F82001C, 0x8CA50620
    code[2], code[3] = 0x3C030000 | (end + 0x8000) >> 16, 0x24630000 | end & 0xFFFF
    struct.pack_into("<9I", tg, HDR, *code)
    struct.pack_into("<2I", us, HDR + 0x40, 0x80010508, 0x80010604)
    struct.pack_into("<2I", tg, HDR + 0x40, 0x80010538, 0x80010634)
    struct.pack_into("<I", us, HDR + 0x48, 0x80010804)  # D_80010800's one site; its target names US 8001000C's port
    struct.pack_into("<I", tg, HDR + 0x48, 0x80010010)
    struct.pack_into("<I", us, HDR + 0x4C, 0x0C004070)  # jal 800101C0: D_800101C0's one site
    struct.pack_into("<I", tg, HDR + 0x4C, 0x0C004074)  # jal 800101D0
    world = gap_world(v, us, tg, [(0x80010000, 0x20, 0x80010000)])
    world.hdr = {SRC: {"pc0": 0x80010000, "t_addr": 0x80010000, "t_size": 0x200},
                 v: {"pc0": 0x80010000, "t_addr": 0x80010000, "t_size": 0x210}}
    texts = {"symbols.main.manual.txt": "# hand note\n" + "".join(
        f"{k}\t{h(a)}\t-\t# main {h8(a)} in no run\n" for k, a in (
            ("D_80010190", 0x80010190), ("D_80010400", 0x80010400), ("D_80010500", 0x80010500),
            ("D_80010600", 0x80010600), ("D_80010700", 0x80010700), ("D_80010800", 0x80010800),
            ("D_800101C0", 0x800101C0)))
        + "D_80010180\t0x80010180\t0x80010199\t# hand\n",
        "main.manual.txt": "options.gp_value\t0x80010180\t-\t# main 80010180 in no run\n"
        f"main.bss_size\t{h(0x800E9860 - 0x80010200)}\t-\t# bss size\n"
        "main.vram:0x80010200\t0x80010200\t-\t# main 80010200 in no run\n"
        "main.row:0x9C0\t0x9C0\t-\t# main 800101C0 in no run\n"}
    rows = [r for f, t in sorted(texts.items()) for r in unfilled_rows(f, t)]
    start = start_values(world, v, 0x800E9860, EXPECT_BASE[v])
    anchors = {MAIN: [0x8001000C, 0x80010180, 0x80010190, 0x800101C0, 0x80010400, 0x80010500, 0x80010600, 0x80010700,
                      0x80010800, 0x80010900]}
    got, left = fill_values(world, v, rows, anchors, ref_sites(world, start["gp"][2]), start)
    sym, spl = fill_text("symbols.main.manual.txt", texts["symbols.main.manual.txt"], got), \
        fill_text("main.manual.txt", texts["main.manual.txt"], got)
    T = v.upper()
    expect("options.gp_value\t0x80010180\t0x80010194\t# " in spl, "fill: gp_value from the target __start lui/addiu gp")
    expect(f"D_80010400\t0x80010400\t0x80010420\t# {T} from 1 reference sites (fill)" in sym, "fill: a lui pair site")
    expect("D_80010190\t0x80010190\t0x800101B0\t" in sym, "fill: a gp-relative site off the target gp")
    expect("D_80010500\t0x80010500\t0x80010530\t" in sym, "fill: an aligned data word site")
    expect("D_800101C0\t0x800101C0\t0x800101D0\t" in sym, "fill: a jal site")
    expect(f"main.row:0x9C0\t0x9C0\t0x9D0\t# {T} rom of {T} 800101D0 from 1 reference sites (fill)" in spl,
           "fill: a yaml list row takes the version rom of its proven vram")
    expect("D_80010600\t0x80010600\t-\t" in sym and "D_80010700\t0x80010700\t-\t" in sym,
           "fill: disagreeing sites and no site stay unfilled")
    expect("D_80010800\t0x80010800\t-\t" in sym and "run port of US 8001000C" in left.get(
        ("symbols.main.manual.txt", "D_80010800"), ""),
           "fill: a value another US symbol's run port holds stays unfilled")
    expect(sym.startswith("# hand note\n") and "D_80010180\t0x80010180\t0x80010199\t# hand\n" in sym,
           "fill: comments and a filled value are kept")
    expect(f"main.bss_size\t{h(0x800E9860 - 0x80010200)}\t{h(end - 0x80010210)}\t" in spl
           and "main.vram:0x80010200\t0x80010200\t0x80010210\t" in spl, "fill: bss size and start from __start, header")


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("cmd", nargs="?", choices=("port", "check", "diff", "fill", "compare", "identity"))
    ap.add_argument("--version")
    ap.add_argument("--prog", help="compare: one program (else every ported one)")
    ap.add_argument("--self-test", action="store_true", help="the fixture cases; with compare, its control")
    a = ap.parse_args()
    try:
        if a.cmd == "compare":
            if not a.version:
                ap.error("compare needs --version")
            return cmd_compare(a.version, a.prog, a.self_test)
        if a.self_test:
            return selftest()
        if a.cmd == "identity":
            return cmd_identity()
        if not a.cmd or not a.version:
            ap.error("a command and --version are required")
        return {"port": cmd_port, "check": cmd_check, "diff": cmd_diff, "fill": cmd_fill}[a.cmd](a.version)
    except Stop as e:
        print(f"symport: stop: {e}")
        return 2


if __name__ == "__main__":
    sys.exit(main())
