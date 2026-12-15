#!/usr/bin/env python3
"""x4port.py -- the X4 lane: spelling-first port packs from mmx4's C for X6 functions with an exact mmx4 partner (container, stdlib).

  x4port.py --wave W-x4 [--root waves] [--pv P]... [--limit K]
      -> reads campaign/x4/partners.tsv (x4share.py --partners), the mmx4 clone .run/mmx4 (at PIN, the config/refs.toml mmx4 ref) and its
         objects .run/x4share/gcc2.95.2-psx-aspsx2.86/obj/<src>.o. Per census dup class (= exact key) with an open
         member (corpus asm|include_asm): skipped `class gated` (a gated registry row of the key) or `class banked <pv>`
         (a c|c-empty member: propagate's job) or `skipped no-c-unit` (no member bank can take); else the representative,
         its lowest (prog, vram) member that is include_asm in a config/c_units.txt unit (--pv: among those pvs), is
         ported from its partners.tsv partner (the first by src, func) into <root>/<wave>/<prog>_<func>/: pack.json
         {pv,prog,func,tu,words}, draft.c, verdict.json {pv,status:"draft",score:"-",lever:"-",notes}. --limit K: a
         deterministic stride sample of K representatives. Writes include/mmx6/x4.h (every run, the union of the run's
         packs' type/macro blocks; a pack whose block differs from an earlier pack's same-named block is skipped
         `x4.h conflict <name>`). Lines `X4PORT <pv> drafted <mmx4 src>:<func>` | `X4PORT <pv> skipped <why>`, last
         `X4PORT <wave> <k> packs of <o> open; <n> classes skipped no-c-unit; include/mmx6/x4.h <b> blocks`
         (o = open X6 functions in partners.tsv). Blocks whose mmx4 origin is include/psy-q-4.0/* (mmx4's copies of
         Sony SDK headers, not mmx4's AGPL) never reach x4.h: x4.h includes our include/mmx6/psyq_api.h instead (G102).
  x4port.py --wave W-x4 --x4h [--root waves]
      -> x4.h only, no packs written: the pv of every <root>/<wave>/*/pack.json (open or banked since) re-ported, in
         (prog, vram) order. Last line `X4PORT <wave> x4h <k> packs; include/mmx6/x4.h <b> blocks`.
  x4port.py --credits
      -> (re)writes the marked block (`<!-- x4port credits -->` .. `<!-- /x4port credits -->`, else in place of
         `*(none yet)*` and the table head above it) of THIRD_PARTY.md: the components table, one row per attribution
         header (include/mmx6/x4.h, then every header anywhere in a file of the C units' #include closure, layout.py;
         adapted()), sorted by (path, line). Line `X4PORT CREDITS <n> rows`.
  x4port.py --repin
      -> every attribution header (adapted(): any header in a file of the units' closure, bound to the C definition
         that follows it before any `#include "<x>.c"`: a header above an included body binds none, C0567) naming a
         pin != PIN: the partner by the header's exact key (campaign/x4/partners.tsv; the header's src:func first) re-ported at PIN for that function (build/us/corpus/functions.jsonl; prog and name: the
         first unit whose closure brings the definition under its own name). The draft's definition == the file's (code
         only: comments and whitespace dropped) -> only that header is rewritten (`same`); different -> that definition
         is replaced by the draft's, the file's declarations kept (they are what its TU's other shared files and
         declsync agree on), its `// !` mark lines kept before the same code line (`changed`, a candidate the build
         judges); no port, no definition or a lost mark anchor -> left (`skipped <why>`). Only the function's header and
         definition lines change; a file's other functions stay. A function in config/x4/hold.tsv (`key pin blocker`;
         key `path` = every function of the file, or `prog:func` through layout.locate) is never rewritten (`held
         <blocker>`); an unresolved `prog:func` key exits. Rewrites include/mmx6/x4.h from the union of the re-ported
         drafts' blocks, unless the hold list holds it. Lines `X4PORT REPIN <path>:<func> same|changed|skipped
         <why>|held <blocker>`, last `X4PORT REPIN <s> same <c> changed <k> skipped <h> held`.
  x4port.py --repin --dry-run | --wave W-x4 --x4h --dry-run
      -> everything computed, nothing written: `X4PORT DRY would change <path>` per file, last
         `X4PORT DRY <n> would change; homed <k> kept out`.
  Homed tags (config/x4/homed.tsv, `x4_tag home x6_tag`): a block of tag X4_<name> is never emitted to x4.h; under
  its guard x4.h emits `#define X4_<name> <x6_tag>` and includes the hand-written home once at its end.
  x4port.py --self-test
      -> planted control (C0054) in .run/x4port-selftest/: our banked func_8001E78C (body file by layout.locate, object by corpus tu)
         as a fake mmx4 source and object, every D_8/func_8 name renamed (Q_8/fanc_8, the object's strtab patched in place, same
         length). (1) the port maps every name back by address arithmetic: draft body == our body, verbatim ok, its
         pack probes `match`; (2) one unmasked bit of the fake object flipped -> `not exact`; (3) one X6 relocation
         addend shifted by 4 -> the draft names another symbol; (4) a psy-q-origin block never reaches x4.h; (5) on a
         planted unit tree, plain and as a layout.role_tree: a whole-file `path` hold, a `prog:func` hold in a
         two-function file and a held x4.h are byte-identical after --repin with a temp hold list (the file's other
         function reported on its own); (6) adapted() and the credit rows of today's tree are the same inside
         layout.role_tree of a unit that includes adapted files; (7) a homed tag's block stays out of x4.h (its alias
         and home include instead); (8) --repin --dry-run on the planted tree, no holds, reports x4.h and writes no
         file; (9) a header above an `#include` of a shared body binds no later definition (C0567).
         Ends `X4PORT CONTROL OK` | `X4PORT CONTROL FAIL <cases>`.

Port (G54, spelling first): the mmx4 definition's own text (raw source lines; the preprocessed text when the body holds
a preprocessor line), `static`/`inline` dropped from its head, then renamed: every mmx4 symbol the body relocates ->
the X6 name by relocation alignment (X4 object relocation at word i = symbol + addend; X6 TU object relocation at word
i = the splat name + addend; X6 base = X6 address - X4 offset into its symbol; name = an X6 ELF symbol at that address,
else D_/func_<ADDR>), the mmx4 function -> the X6 function. Context, only what the body uses (closure over the
preprocessed mmx4 TU's items before the definition, as mmx4's compile saw them, and cpp -dM): mmx4 macros (`#ifndef` guarded, ours win) and struct/union/enum definitions and
typedefs (tags and typedef names prefixed X4_, except typedef names our include/common.h already defines; each
guarded `#ifndef X4_D_<name>`) go to include/mmx6/x4.h (types and macros only, no data; a macro naming a relocated
symbol stays in the draft; a declaration defining a tag is split: the tag to x4.h, the declaration to the draft); the
draft holds `#include "common.h"`, `#include "mmx6/x4.h"` (when it uses a block), extern/prototype declarations
(definitions become `extern`, initialisers dropped: no initialised data is copied, G12), inline helpers whole, the
body. Refused (skipped): string literals, function-scope statics, a draft verbatim.check refuses. First line of a
draft and of x4.h: the attribution header (THIRD_PARTY.md; x4.h lists its mmx4 source files instead of a key).
"""
import argparse
import bisect
import collections
import contextlib
import io
import json
import os
import re
import shutil
import struct
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import census  # noqa: E402
import layout  # noqa: E402  (Tree, locate, role_tree: the C units' #include closure)
import probe  # noqa: E402  (sym_vram, sym_name, asm_labels: names resolved from tables, never their spelling)
import propagate  # noqa: E402  (registry_rows)
import sig  # noqa: E402
import verbatim  # noqa: E402
import x4core  # noqa: E402  (pin, short)
import x4share  # noqa: E402
from paths import BUILD, CONFIG_V, ASM  # noqa: E402  (the version axis, 3.3 T37)

PARTNERS = "campaign/x4/partners.tsv"
FUNCS = f"{BUILD}/corpus/functions.jsonl"
CLASSES = f"{BUILD}/census/classes.jsonl"
REGISTRY = CONFIG_V + "/dedup_registry.txt"
C_UNITS = "config/c_units.txt"
TRIPLE = "gcc2.95.2-psx-aspsx2.86"
REBUILD = f"rebuild: bash tools/docker/mx.sh run python3 tools/mmx6/x4share.py --triple {TRIPLE} --partners"
PIN = x4core.short(x4core.pin())  # the config/refs.toml mmx4 ref (was the literal "29b62af")
OPEN = ("asm", "include_asm")
SELFTEST = ".run/x4port-selftest"
SELF_PROG, SELF_VRAM, SELF_TU = "main", "0x8001E78C", "120A0"  # the self-test's function: name looked up
HEADER = ("/* Adapted from sozud/mmx4 @{pin} {src}:{func}, AGPL-3.0; proven shared with X6 by exact signature {key} "
          "(see THIRD_PARTY.md). */\n")
X4H = "include/mmx6/x4.h"
HOLD = "config/x4/hold.tsv"  # `path|prog:func pin blocker`: functions --repin never rewrites (x4.h included)
HOMED = "config/x4/homed.tsv"  # `x4_tag home x6_tag`: blocks x4.h never emits; their hand-written home defines x6_tag
FIELDS = "config/types/fields.tsv"  # `struct offset width signedness name ...`: the homed structs' members (objfields.py)
PSYQ = "include/psy-q-4.0/"  # mmx4's copies of the Sony SDK headers: never emitted; include/mmx6/psyq_api.h instead
X4H_HEADER = ("/* Adapted from sozud/mmx4 @{pin} {srcs}, AGPL-3.0; proven shared with X6 by the exact signature each "
              "including draft names (see THIRD_PARTY.md). */")
KEYWORDS = set("auto break case char const continue default do double else enum extern float for goto if int long "
               "register return short signed sizeof static struct switch typedef union unsigned void volatile while "
               "inline __inline__ __inline __attribute__ __asm__ asm __extension__ __volatile__ __const __signed__ "
               "__restrict defined".split())
MARK = re.compile(r'^#\s*(\d+)\s+"([^"]*)"')
TOK = re.compile(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|/\*.*?\*/|//[^\n]*|[A-Za-z_]\w*|\S', re.S)
IDENT = re.compile(r"[A-Za-z_]\w*")
TAG = re.compile(r"\b(struct|union|enum)\s+([A-Za-z_]\w*)")
TAGDEF = re.compile(r"\b(struct|union|enum)\s+([A-Za-z_]\w*)\s*\{")
DEFINE = re.compile(r"#define\s+([A-Za-z_]\w*)(\([^)]*\))?[ \t]?(.*)")
ASMY = re.compile(r"\$[a-z]{1,2}[0-9]?\b|\$[0-9]{1,2}\b|\.word\b|\bglabel\b")
NOISE = re.compile(r"gcc2_compiled\.|__gnu_compiled_\w+")


class Skip(Exception):
    pass


def jl(path):
    with open(path) as f:
        return [json.loads(x) for x in f if x.strip()]


def strip_comments(text):
    return re.sub(r"/\*.*?\*/|//[^\n]*", lambda m: re.sub(r"[^\n]", " ", m.group(0)), text, flags=re.S)


# ---- ELF: relocations as (symbol, offset into it) per word -----------------------------------------------------------

class Elf:
    def __init__(self, path):
        with open(path, "rb") as f:
            self.b = b = f.read()
        shoff, = struct.unpack_from("<I", b, 0x20)
        shentsize, shnum, shstrndx = struct.unpack_from("<HHH", b, 0x2E)
        self.secs = [struct.unpack_from("<10I", b, shoff + i * shentsize) for i in range(shnum)]
        stro = self.secs[shstrndx][4]
        self.names = [b[stro + s[0]:b.index(b"\0", stro + s[0])].decode() for s in self.secs]
        self.syms, self.rels = [], {}
        for s in self.secs:
            if s[1] == 2:
                so = self.secs[s[6]][4]
                for o in range(s[4], s[4] + s[5], 16):
                    nm, val, size, info, _, shndx = struct.unpack_from("<IIIBBH", b, o)
                    self.syms.append((b[so + nm:b.index(b"\0", so + nm)].decode(), val, size, info, shndx))
        for s in self.secs:
            if s[1] == 9:  # SHT_REL
                self.rels[s[7]] = [struct.unpack_from("<II", b, s[4] + 8 * k) for k in range(s[5] // 8)]

    def word(self, sh, off):
        return struct.unpack_from("<I", self.b, self.secs[sh][4] + off)[0]

    def defined(self, name):
        return next((s for s in self.syms if s[0] == name and 0 < s[4] < len(self.secs)), None)

    def resolve(self, si, a):
        """(name, offset into it) of relocation symbol si + addend a; a section symbol -> the symbol holding a."""
        name, _, _, info, sh = self.syms[si]
        if info & 0xF != 3 or not 0 < sh < len(self.secs):
            return name, a
        cand = [s for s in self.syms if s[4] == sh and s[0] and s[3] & 0xF in (0, 1, 2) and not NOISE.fullmatch(s[0])
                and s[1] <= a]
        if not cand:
            return self.names[sh], a
        best = max(cand, key=lambda s: (s[1], s[3] & 0xF in (1, 2), s[0]))
        return best[0], a - best[1]

    def refs(self, func, n):
        """{word index: (reloc type, symbol, offset into it)} of func's n words (LO16, GPREL16, 26)."""
        s = self.defined(func)
        if s is None:
            raise Skip(f"no symbol {func}")
        sh, base = s[4], s[1]
        rels = [(off, info & 0xFF, info >> 8) for off, info in self.rels.get(sh, [])]
        his = {}
        for off, t, si in rels:
            if t == 5:
                his.setdefault(si, []).append((off, self.word(sh, off) & 0xFFFF))
        out = {}
        for off, t, si in rels:
            if not base <= off < base + 4 * n or t not in (4, 6, 7):
                continue
            w = self.word(sh, off)
            if t == 4:
                a = (w & 0x3FFFFFF) << 2
            else:
                a = (w & 0xFFFF) - ((w & 0x8000) << 1)
                h = his.get(si) if t == 6 else None
                if h:
                    before = [x for x in h if x[0] <= off]
                    a += (max(before) if before else min(h))[1] << 16
                    a = (a + 0x80000000) % (1 << 32) - 0x80000000
            name, e = self.resolve(si, a)
            out[(off - base) // 4] = (t, name, e)
        return out


class Addrs:
    """X6 symbol addresses of a linked program (build/us/<prog>.elf, absolute symbols included)."""

    def __init__(self, prog):
        e = Elf(f"{BUILD}/{prog}.elf")
        self.prog, self.labels = prog, None
        self.by_name, self.by_addr = {}, {}
        for name, val, _, info, sh in e.syms:
            if name and info & 0xF != 4 and sh != 0 and not name.startswith(".") and not NOISE.fullmatch(name):
                self.by_name.setdefault(name, val)
                self.by_addr.setdefault(val, set()).add(name)

    def addr(self, name):
        """name's address: the linked ELF, else config/us/symbols.<prog>.txt / the corpus, else its split asm label row."""
        if name in self.by_name:
            return self.by_name[name]
        a = probe.sym_vram(self.prog, name)
        if a is None:
            if self.labels is None:
                self.labels = {}
                for d, dirs, files in sorted(os.walk(f"{ASM}/{self.prog}")):
                    for f in sorted(x for x in files if x.endswith(".s")):
                        with open(os.path.join(d, f), errors="replace") as fh:
                            for _, n, v in probe.asm_labels(fh.read()):
                                self.labels.setdefault(n, v)
            a = self.labels.get(name)
        return a

    def name(self, a, text):
        names = self.by_addr.get(a)
        if names:
            pref = [x for x in names if re.fullmatch(r"(D|func|jtbl)_[0-9A-F]{8}", x)]
            return min(pref or names), False
        return f"{'func' if text else 'D'}_{a:08X}", True


# ---- the mmx4 TU: preprocessed items and macros ----------------------------------------------------------------------

def run_cpp(cmd, cwd):
    p = subprocess.run(cmd, capture_output=True, text=True, cwd=cwd)
    if p.returncode != 0:
        raise Skip("cpp " + (p.stderr.strip().splitlines() or ["rc"])[-1][:80])
    return p.stdout


def toks(text):
    return [t for t in TOK.findall(text) if not t.startswith(("/*", "//"))]


def split_items(pp):
    """[(text, file, line)] top-level items of preprocessed C (`;`-ended, or a function definition's closing brace)."""
    lines, where, cur_f, cur_l = [], [], "", 1
    for raw in pp.split("\n"):
        m = MARK.match(raw)
        if m:
            cur_l, cur_f = int(m.group(1)), m.group(2)
            continue
        if raw.startswith("#"):
            cur_l += 1
            continue
        lines.append(raw)
        where.append((cur_f, cur_l))
        cur_l += 1
    text = "\n".join(lines)
    starts, o = [], 0
    for x in lines:
        starts.append(o)
        o += len(x) + 1
    items, depth, paren, start, brace, i, n = [], 0, 0, 0, 0, 0, len(text)

    def emit(a, b):
        s = text[a:b]
        k = len(s) - len(s.lstrip())
        if s.strip():
            items.append((s.strip(), *where[bisect.bisect_right(starts, a + k) - 1]))
    while i < n:
        c = text[i]
        if c in "\"'":
            j = i + 1
            while j < n and text[j] != c:
                j += 2 if text[j] == "\\" else 1
            i = j + 1
            continue
        if c == "{":
            if depth == 0:
                brace = i
            depth += 1
        elif c == "}":
            depth -= 1
            if depth == 0 and paren == 0 and re.search(r"\)\s*$", text[start:brace]) and \
                    not re.match(r"\s*typedef\b", text[start:brace]) and "=" not in text[start:brace]:
                emit(start, i + 1)
                start = i + 1
        elif c == "(":
            paren += 1
        elif c == ")":
            paren -= 1
        elif c == ";" and depth == 0 and paren == 0:
            emit(start, i + 1)
            start = i + 1
        i += 1
    return items


def unbrace(s, mark=""):
    """s with every {...} group removed (balanced), each outermost group replaced by mark."""
    out, depth = [], 0
    for c in s:
        if c == "{":
            depth += 1
        elif c == "}":
            depth -= 1
            if depth == 0:
                out.append(mark)
        elif depth == 0:
            out.append(c)
    return "".join(out)


def unattr(s):
    while True:
        m = re.search(r"__attribute__\s*\(", s)
        if not m:
            return s
        d, i = 0, m.end() - 1
        while i < len(s):
            d += {"(": 1, ")": -1}.get(s[i], 0)
            if d == 0:
                break
            i += 1
        s = s[:m.start()] + s[i + 1:]


def top_split(ts, sep):
    parts, cur, d = [], [], 0
    for t in ts:
        if t in "([":
            d += 1
        elif t in ")]":
            d -= 1
        if t == sep and d == 0:
            parts.append(cur)
            cur = []
        else:
            cur.append(t)
    return parts + [cur]


def declarators(s):
    """[(name, is a function declarator)] of a declaration's text (no typedef keyword, braces removed)."""
    out = []
    for part in top_split(toks(unattr(unbrace(s, " {} ")).rstrip(";")), ","):  # `union {} f32`: f32 is no tag
        part = top_split(part, "=")[0]
        if "(" in part:
            p = part.index("(")
            if p + 1 < len(part) and part[p + 1] == "*":
                nm = next((t for t in part[p + 1:] if IDENT.fullmatch(t) and t not in KEYWORDS), None)
                if nm:
                    out.append((nm, False))
                continue
            if p > 0 and IDENT.fullmatch(part[p - 1]) and part[p - 1] not in KEYWORDS:
                out.append((part[p - 1], True))
                continue
        cut = part[:part.index("[")] if "[" in part else part
        ids = [t for t in cut if IDENT.fullmatch(t) and t not in KEYWORDS]
        if ids and not (len(cut) >= 2 and cut[-2] in ("struct", "union", "enum")):
            out.append((ids[-1], False))
    return out


class Item:
    def __init__(self, idx, text, file, line):
        self.idx, self.text, self.file, self.line = idx, text, file, line
        self.names, self.tags, self.consts, self.proto = set(), set(), set(), False
        body = text.split("{", 1)
        self.kind = "decl"
        if re.match(r"(__asm__|asm)\b", text):
            self.kind = "asm"
            return
        if text.endswith("}") and re.search(r"\)\s*$", body[0]) and not text.startswith("typedef"):
            self.kind = "fdef"
            head = toks(body[0])
            d, k = 0, len(head) - 1
            while k >= 0:
                d += {")": 1, "(": -1}.get(head[k], 0)
                if d == 0:
                    break
                k -= 1
            self.names = {head[k - 1]} if k > 0 else set()
            self.head = body[0].strip()
            return
        for m in TAGDEF.finditer(text):
            self.tags.add(m.group(2))
        for m in re.finditer(r"\benum\b[^{;]*\{([^}]*)\}", text):
            for c in m.group(1).split(","):
                c = c.split("=")[0].strip()
                if IDENT.fullmatch(c):
                    self.consts.add(c)
        if text.startswith("typedef"):
            self.kind = "typedef"
            self.names = {n for n, _ in declarators(text[len("typedef"):])}
        elif re.fullmatch(r"(struct|union|enum)\s*(\w+\s*)?\{.*\}\s*;", text, re.S):
            self.kind = "tag"
        elif re.fullmatch(r"(struct|union|enum)\s+\w+\s*;", text):
            self.kind = "fwd"
        else:
            ds = declarators(text)
            self.names = {n for n, _ in ds}
            self.proto = any(f for _, f in ds)
        self.extern = text.startswith("extern")


def uses(text):
    t = toks(text)
    ids = {x for x in t if IDENT.fullmatch(x) and x not in KEYWORDS}
    return ids, {m.group(2) for m in TAG.finditer(" ".join(t))}


class TU:
    """One preprocessed mmx4 C file: items, name index, macros."""

    def __init__(self, cpp, cwd, src, builtins):
        self.src, self.cwd = src, cwd
        pp = run_cpp(cpp + [src], cwd)
        self.items = [Item(i, *x) for i, x in enumerate(split_items(pp))]
        self.files = sorted({os.path.normpath(m.group(1)) for m in re.finditer(r'^#\s*\d+\s+"([^"<]*)"', pp, re.M)})
        self.texts = {}
        self.macros, self.defined = {}, set()  # defined: every macro name, builtins and -D included (for #ifdef)
        for line in run_cpp(cpp + ["-dM", src], cwd).split("\n"):
            m = DEFINE.match(line)
            if m:
                self.defined.add(m.group(1))
            if m and line not in builtins:
                self.macros[m.group(1)] = line
        self.by = {}
        for it in self.items:
            for n in it.names | {f"tag {t}" for t in it.tags} | it.consts:
                self.by.setdefault(n, []).append(it)

    def macro_file(self, name):
        """The first file of this TU (sorted) holding `#define name`, '' if none (a builtin or command-line macro)."""
        pat = re.compile(rf"^\s*#\s*define\s+{re.escape(name)}\b", re.M)
        for f in self.files:
            if f not in self.texts:
                p = os.path.join(self.cwd, f)
                self.texts[f] = Path(p).read_text(errors="replace") if os.path.isfile(p) else ""
            if pat.search(self.texts[f]):
                return f
        return ""


def ours_of(cpp, cwd, builtins):
    """Names our include/common.h defines (typedefs, tags, enum constants, declarations) and its macros."""
    p = os.path.abspath(".run/x4port/ours.c")
    os.makedirs(os.path.dirname(p), exist_ok=True)
    Path(p).write_text('#include "common.h"\n')
    items = [Item(i, *x) for i, x in enumerate(split_items(run_cpp(cpp + [p], cwd)))]
    typedefs = {}
    names, tags = set(), set()
    for it in items:
        names |= it.names | it.consts
        tags |= it.tags
        if it.kind == "typedef":
            for n in it.names:
                typedefs[n] = " ".join(toks(it.text))
    macros = {DEFINE.match(x).group(1) for x in run_cpp(cpp + ["-dM", p], cwd).split("\n")
              if DEFINE.match(x) and x not in builtins}
    return dict(names=names, tags=tags, typedefs=typedefs, macros=macros)


# ---- rename ----------------------------------------------------------------------------------------------------------

def rename(text, ids, tags):
    """text with tag names (after struct/union/enum) per tags and other identifiers per ids (never after . or ->)."""
    text = TAG.sub(lambda m: f"{m.group(1)} {tags.get(m.group(2), m.group(2))}", text)

    def one(m):
        pre = text[:m.start()].rstrip()
        if pre.endswith((".", "->")) or re.search(r"\b(struct|union|enum)$", pre):
            return m.group(0)
        return ids.get(m.group(0), m.group(0))
    out, last = [], 0
    for m in TOK.finditer(text):
        tk = m.group(0)
        if IDENT.fullmatch(tk) and tk in ids:
            out.append(text[last:m.start()])
            out.append(one(m))
            last = m.end()
    out.append(text[last:])
    return "".join(out)


# ---- port ------------------------------------------------------------------------------------------------------------

class Ctx:
    def __init__(self, clone, objroot, cpp, ours_cpp, root_cwd="."):
        self.clone, self.objroot, self.cpp = clone, objroot, cpp
        b = set(run_cpp(cpp + ["-dM", "/dev/null"], clone).split("\n"))
        self.builtins = b
        ob = set(run_cpp(ours_cpp + ["-dM", "/dev/null"], root_cwd).split("\n"))
        self.ours = ours_of(ours_cpp, root_cwd, ob)
        self.tus, self.addrs, self.elfs = {}, {}, {}
        self.asm_idx = census.asm_index() if os.path.isdir(ASM) else {}

    def tu(self, src):
        if src not in self.tus:
            try:
                self.tus[src] = TU(self.cpp, self.clone, src, self.builtins)
            except Skip as e:
                self.tus[src] = e
        if isinstance(self.tus[src], Skip):
            raise self.tus[src]
        return self.tus[src]

    def elf(self, path):
        if path not in self.elfs:
            self.elfs[path] = Elf(path)
        return self.elfs[path]

    def addr(self, prog):
        if prog not in self.addrs:
            self.addrs[prog] = Addrs(prog)
        return self.addrs[prog]


SKIPRE = re.compile(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', re.S)
COND = re.compile(r"#\s*(?:(ifdef|ifndef)\s+(\w+)|if\s+(!?)\s*defined\s*(?:\(\s*(\w+)\s*\)|\s(\w+))|(else|endif))$")


def body_end(text):
    """Index of the '}' closing the first '{' of text (comments and literals skipped), or None."""
    depth, i, n, seen = 0, 0, len(text), False
    while i < n:
        m = SKIPRE.match(text, i)
        if m:
            i = m.end()
            continue
        depth += {"{": 1, "}": -1}.get(text[i], 0)
        seen = seen or text[i] == "{"
        if seen and depth == 0:
            return i
        i += 1
    return None


def resolve_ifdefs(raw, defined):
    """raw with #ifdef/#ifndef/#if [!]defined/#else/#endif resolved against defined (directives and dead branches
    dropped), or None on any other directive or an unbalanced nest."""
    out, stack = [], []  # stack: [condition, in #else]
    for x in raw.split("\n"):
        s = x.lstrip()
        if not s.startswith("#"):
            if all(c != e for c, e in stack):
                out.append(x)
            continue
        m = COND.match(re.sub(r"/\*.*?\*/|//.*", "", s).strip())
        if not m:
            return None
        if m.group(6) == "else":
            if not stack or stack[-1][1]:
                return None
            stack[-1][1] = True
        elif m.group(6) == "endif":
            if not stack:
                return None
            stack.pop()
        elif m.group(1):
            stack.append([(m.group(2) in defined) == (m.group(1) == "ifdef"), False])
        else:
            stack.append([((m.group(4) or m.group(5)) in defined) != (m.group(3) == "!"), False])
    return None if stack else "\n".join(out)


def raw_body(ctx, it, name, defined=()):
    """The definition's own source text from its file and line (in-body #ifdef-style conditionals resolved against
    defined), or the preprocessed item text."""
    path = os.path.join(ctx.clone, it.file)
    if os.path.isfile(path):
        lines = Path(path).read_text(errors="replace").split("\n")[it.line - 1:]
        text = "\n".join(lines)
        i = body_end(text)
        if i is not None:
            raw = text[:i + 1]
            head = raw.split("{", 1)[0]
            if re.search(rf"\b{re.escape(name)}\s*\(", head):
                if not any(x.lstrip().startswith("#") for x in raw.split("\n")):
                    return raw, "raw"
                res = resolve_ifdefs(raw, defined)
                if res is not None and body_end(res) == len(res) - 1:
                    return res, "raw-if"
    return it.text, "pp"


def port(ctx, prog, row, key, src, xf, tamper=None):
    """(draft text, notes) of mmx4 src:xf for X6 corpus row, or raise Skip."""
    obj = os.path.join(ctx.objroot, src + ".o")
    if not os.path.isdir(ctx.objroot):  # no objects at all: every row would skip
        sys.exit(f"x4port: {ctx.objroot} missing ({REBUILD})")
    if not os.path.isfile(obj):
        raise Skip(f"no object {obj}")
    fns = {n: (w, m) for n, w, m in x4share.functions(obj)}
    if xf not in fns:
        raise Skip(f"no symbol {xf}")
    if sig.sig_of("X4", xf, *fns[xf])["exact"] != key:
        raise Skip("not exact")
    n = len(fns[xf][0])
    r4 = ctx.elf(obj).refs(xf, n)
    o6 = census.obj_of(row, ctx.asm_idx)
    if not o6 or not os.path.isfile(o6):
        raise Skip(f"no X6 object {o6}")
    r6 = ctx.elf(o6).refs(row["name"], n)
    if tamper:
        r6 = tamper(r6)
    ad = ctx.addr(prog)
    ids, new, bad = {xf: row["name"]}, set(), []
    for i in sorted(r4):
        t4, n4, e4 = r4[i]
        if i not in r6:
            bad.append(f"unaligned {i}")
            continue
        t6, n6, e6 = r6[i]
        a6 = ad.addr(n6)
        if a6 is None:
            bad.append(f"unresolved {n6}")
            continue
        if e4 == e6:
            nm, fresh = n6, False
        else:
            nm, fresh = ad.name(a6 + e6 - e4, t4 == 4)
        if ids.setdefault(n4, nm) != nm:
            bad.append(f"conflict {n4}")
        elif fresh:
            new.add(nm)
    tu = ctx.tu(src)
    fd = next((it for it in tu.items if it.kind == "fdef" and xf in it.names), None)
    if fd is None:
        raise Skip(f"no definition of {xf} in {src}")
    body, how = raw_body(ctx, fd, xf, tu.defined)
    code = strip_comments(body)
    if re.search(r'"', re.sub(r"'(?:\\.|[^'\\])*'", "''", code)):
        raise Skip("string literal")
    if re.search(r"\bstatic\b", code.split("{", 1)[1]):
        raise Skip("function-scope static")
    body = re.sub(r"/\*.*?\*/|//[^\n]*", lambda m: "" if ASMY.search(m.group(0)) else m.group(0), body, flags=re.S)
    head, rest = body.split("{", 1)
    body = re.sub(r"\b(static|inline|__inline__|__inline)\s+", "", head) + "{" + rest
    # closure: macros first (raw body), then items
    want_ids, want_tags = uses(code)
    mac, todo = {}, list(want_ids)
    while todo:
        x = todo.pop()
        if x in tu.macros and x not in mac and x not in ctx.ours["macros"]:
            mac[x] = tu.macros[x]
            i2, t2 = uses(DEFINE.match(mac[x]).group(3))
            todo += list(i2)
            want_ids |= i2
            want_tags |= t2
    chosen, inline, seen = {}, set(), set()
    todo = [x for x in want_ids] + [f"tag {t}" for t in want_tags]
    while todo:
        x = todo.pop()
        if x in seen or x == xf:
            continue
        seen.add(x)
        cands = [it for it in tu.by.get(x, []) if it.idx < fd.idx]  # visible at the definition (else implicit, as mmx4)
        if x.startswith("tag "):
            pick = next((it for it in cands if it.kind in ("tag", "typedef", "decl") and x[4:] in it.tags), None)
        elif x in ctx.ours["typedefs"] and any(it.kind == "typedef" for it in cands):
            continue
        else:
            pick = next((it for it in cands if it.kind in ("typedef", "tag") or x in it.consts), None) or \
                next((it for it in cands if it.kind == "decl" and (it.extern or it.proto)), None) or \
                next((it for it in cands if it.kind == "decl"), None) or \
                next((it for it in cands if it.kind == "fdef"), None)
        if pick is None or pick.idx in chosen:
            continue
        if pick.kind == "fdef" and re.search(r"\binline\b|\b__inline", pick.head):
            inline.add(pick.idx)
            text = pick.text
        elif pick.kind == "fdef":
            text = pick.head + ";"
        else:
            text = pick.text
        chosen[pick.idx] = (pick, text)
        a, b = uses(text)
        todo += list(a) + [f"tag {t}" for t in b]
    # renames: X6 names (relocation map), X4_ types
    tmap, idmap = {}, dict(ids)
    for pick, text in chosen.values():
        for t in pick.tags:
            tmap[t] = f"X4_{t}"
        if pick.kind == "typedef":
            for nm in pick.names:
                if nm not in ctx.ours["typedefs"]:
                    idmap[nm] = f"X4_{nm}"
    for text in [body] + [t for _, t in chosen.values()] + list(mac.values()):
        for m in TAG.finditer(text):
            if m.group(2) not in ctx.ours["tags"]:
                tmap.setdefault(m.group(2), f"X4_{m.group(2)}")
    for c in {c for p, _ in chosen.values() for c in p.consts} & ctx.ours["names"]:
        idmap[c] = f"X4_{c}"
    # types and macros -> include/mmx6/x4.h (blocks keyed by guard); a macro naming a relocated symbol stays here
    hblocks, dmac, ext = [], [], []
    for nm in sorted(mac):
        t = f"#ifndef {nm}\n{rename(mac[nm], idmap, tmap)}\n#endif"
        if uses(DEFINE.match(mac[nm]).group(3))[0] & set(ids):
            dmac.append(t + "\n")
        else:
            hblocks.append(("m " + nm, t, tu.macro_file(nm)))
    order = sorted(chosen.values(), key=lambda x: x[0].idx)
    for pick, text in order:
        if pick.kind in ("typedef", "tag") or (pick.kind == "decl" and pick.tags):
            dec = None
            if pick.kind == "decl":
                text, dec = split_tagged(text)
                g = sorted(pick.tags)
            else:
                g = sorted(pick.names) or sorted(pick.tags) or sorted(pick.consts)
            gname = "X4_D_" + rename(g[0], idmap, tmap).replace("X4_", "")
            hblocks.append(("t " + gname, f"#ifndef {gname}\n#define {gname}\n{rename(text, idmap, tmap)}\n#endif",
                            pick.file))
            if dec:
                ext.append(extern_of(rename(dec, idmap, tmap), pick) + "\n")
        elif pick.kind == "decl" or pick.kind == "fdef" and pick.idx not in inline:
            ext.append(extern_of(rename(text, idmap, tmap), pick) + "\n")
    out = [HEADER.format(pin=PIN, src=src, func=xf, key=key[:12]), '#include "common.h"\n']
    out += (['#include "mmx6/x4.h"\n'] if hblocks else []) + dmac + ext
    for pick, text in order:
        if pick.idx in inline:
            g = "X4_D_" + sorted(pick.names)[0]
            out.append(f"#ifndef {g}\n#define {g}\n{rename(text, idmap, tmap)}\n#endif\n")
    fbody, refuse = homed_members(rename(body, idmap, tmap), "".join(ext))
    out.append("\n" + fbody.rstrip() + "\n")
    draft = "\n".join(x.rstrip("\n") for x in out) + "\n"
    ok, why, _ = verbatim.check(draft)
    if not ok:
        raise Skip(f"verbatim {why}")
    notes = [f"x4 port {src}:{xf} ({how})"] + (["new " + " ".join(sorted(new))] if new else []) + bad + refuse
    return draft, "; ".join(notes), hblocks


def split_tagged(text):
    """(`struct T {...};`, the declaration with the body removed) of a declaration that defines tag T."""
    m = TAGDEF.search(text)
    d, i = 0, m.end() - 1
    while True:
        d += {"{": 1, "}": -1}.get(text[i], 0)
        if d == 0:
            break
        i += 1
    return text[m.start():i + 1] + ";", text[:m.start()] + f"{m.group(1)} {m.group(2)}" + text[i + 1:]


def homed(path=HOMED):
    """{X4_<name>: (home, x6 tag)} of the homed list (`x4_tag home x6_tag`, tab-separated, `#` comments)."""
    rows = [x.rstrip("\n").split("\t") for x in open(path) if x.strip() and not x.startswith("#")] if os.path.isfile(path) else []
    return {r[0]: (r[1], r[2]) for r in rows}


def homed_out(blocks, home):
    """The guards of blocks whose tag the homed list homes (`t X4_D_<name>` with X4_<name> a homed tag)."""
    return sorted(g for g in blocks if g.startswith("t X4_D_") and "X4_" + g[7:] in home)


MEMBER = re.compile(r"(?<![\w.>])([A-Za-z_]\w*)\s*(->|\.)\s*(unk([0-9A-Fa-f]+))\b")
DECLX4 = re.compile(r"\bstruct\s+(X4_\w+)\s*(\**)\s*([A-Za-z_]\w*)\s*(\[?)")


def homed_members(body, decls="", home=None, fields=FIELDS):
    """(body, refusals): each `v->unkNN` / `v.unkNN` whose v the body or decls declare `struct X4_T*` / `struct X4_T`
    (X4_T homed to T) and T lacks unkNN, rewritten to T's one member at +0xNN (fields.tsv, else a `// +0xNN` comment
    of the home's struct T). Refusals (`member: T.unkNN no homed member at +0xNN` | `... ambiguous`) leave it as is;
    an untyped base is never touched (2.6 T31.c2: upstream 4e16dfc spells our homed role names unk5, unk6, ...)."""
    home = homed() if home is None else home
    rows = [x.rstrip("\n").split("\t") for x in open(fields) if x.strip() and not x.startswith("#")] if os.path.isfile(fields) else []
    typ = {}
    tops = "\n".join(x for x in decls.split("\n") if "(" not in x)  # objects only: a prototype's parameters type nothing
    for m in list(DECLX4.finditer(body)) + list(DECLX4.finditer(tops)):  # the body's own declarations first
        if m.group(1) in home:
            typ.setdefault(m.group(3), (home[m.group(1)], len(m.group(2)) + (m.group(4) == "[")))
    refuse = []

    def one(m):
        v, op, nm, hx = m.groups()
        if v not in typ or typ[v][1] != (op == "->"):
            return m.group(0)
        (hpath, tag), _ = typ[v]
        off = int(hx, 16)
        names = {r[4] for r in rows if r[0] == tag}
        cand = sorted({r[4] for r in rows if r[0] == tag and int(r[1], 16) == off})
        if hpath and os.path.isfile(hpath):
            t = Path(hpath).read_text()
            sm = re.search(rf"\bstruct\s+{tag}\s*\{{(.*?)\n\}};", t, re.S)
            for ln in (sm.group(1).split("\n") if sm else []):
                dm = re.match(r"\s*[^/;]*?\b([A-Za-z_]\w*)\s*(?:\[[^\]]*\])?\s*;(?:\s*//\s*\+0x([0-9A-Fa-f]+))?", ln)
                if dm:
                    names.add(dm.group(1))
                    if not rows or tag not in {r[0] for r in rows}:
                        if dm.group(2) and int(dm.group(2), 16) == off:
                            cand = sorted(set(cand) | {dm.group(1)})
        if nm in names:
            return m.group(0)
        if len(cand) != 1:
            refuse.append(f"member: {tag}.{nm} " + ("ambiguous" if cand else f"no homed member at +0x{off:02X}"))
            return m.group(0)
        return f"{v}{op}{cand[0]}"
    return MEMBER.sub(one, body), sorted(set(refuse))


def x4h(blocks, home=None):
    """include/mmx6/x4.h text: attribution, guard, common.h, psyq_api.h, macros (sorted), then types (first-seen
    order). blocks: {guard: (text, mmx4 file)}; a block from PSYQ is dropped (psyq_api.h re-expresses it). A homed
    block (home: {X4_<name>: (home, x6 tag)}, default HOMED) is never emitted: first among the types (so an earlier
    `struct X4_<name>*` use names the home's tag too), under its own guard, `#define X4_<name> <x6 tag>`, and its home
    is included once at the end (it needs x4.h's types before it)."""
    home = homed() if home is None else home
    blocks = {g: v for g, v in blocks.items() if not v[1].startswith(PSYQ)}
    out_h = homed_out(blocks, home)
    for g in out_h:
        n = g[7:]
        blocks[g] = (f"#ifndef X4_D_{n}\n#define X4_D_{n}\n#define X4_{n} {home['X4_' + n][1]}\n#endif", blocks[g][1])
    srcs = ", ".join(sorted({f for _, f in blocks.values() if f})) or "-"
    out = [X4H_HEADER.format(pin=PIN, srcs=srcs),
           "/* Generated by tools/mmx6/x4port.py --wave (never hand-edited): the X4_ types and mmx4 macros the W-x4 "
           "drafts use. */", "#ifndef MMX6_X4_H", "#define MMX6_X4_H", "", '#include "common.h"',
           '#include "mmx6/psyq_api.h"', ""]
    out += [t for g, (t, _) in sorted(blocks.items()) if g.startswith("m ")]
    out += [blocks[g][0] for g in out_h] + [t for g, (t, _) in blocks.items() if g.startswith("t ") and g not in out_h]
    out += ([""] if out_h else []) + [f'#include "{h[len("include/"):]}"' for h in sorted({home["X4_" + g[7:]][0]
                                                                                           for g in out_h})]
    return "\n".join(out + ["", "#endif /* MMX6_X4_H */", ""])


def extern_of(text, pick):
    """A declaration: static/inline dropped; a definition becomes `extern`, its initialisers dropped."""
    text = re.sub(r"\b(static|inline|__inline__|__inline)\s+", "", text).strip()
    if pick.kind == "fdef" or pick.proto:
        return text if text.endswith(";") else text + ";"
    parts = []
    for p in top_split_text(text.rstrip(";")):
        parts.append(top_split_text(p, "=")[0].rstrip())
    text = ", ".join(parts) + ";"
    return text if text.startswith("extern") else "extern " + text


def top_split_text(s, sep=","):
    out, cur, d = [], "", 0
    for c in s:
        if c in "([{":
            d += 1
        elif c in ")]}":
            d -= 1
        if c == sep and d == 0:
            out.append(cur)
            cur = ""
        else:
            cur += c
    return out + [cur]


# ---- the lane --------------------------------------------------------------------------------------------------------

def mmx4_ctx():
    head = subprocess.run(["git", "-C", x4share.CLONE, "rev-parse", "--short", "HEAD"], capture_output=True,
                          text=True).stdout.strip()
    if head != PIN:
        sys.exit(f"x4port: {x4share.CLONE} at {head or 'absent'}, pinned {PIN} ({REBUILD})")
    inc = os.path.abspath(f"{x4share.SCR}/inc")
    os.makedirs(inc, exist_ok=True)
    Path(f"{inc}/common.h").write_text(x4share.OVERRIDE)
    cpp = x4share.CPP + [f"-I{inc}"] + x4share.CPP_TAIL
    ours = ["cpp", "-undef", "-D__GNUC__=2", f"-I{os.path.abspath('include')}"] + x4share.CPP_TAIL[2:]
    return Ctx(x4share.CLONE, os.path.abspath(f"{x4share.SCR}/{TRIPLE}/obj"), cpp, ours)


def write_pack(root, wave, row, prog, draft, notes):
    d = os.path.join(root, wave, f"{prog}_{row['name']}")
    shutil.rmtree(d, ignore_errors=True)
    os.makedirs(d)
    pv = f"{prog}:{row['vram']}"
    with open(os.path.join(d, "pack.json"), "w") as f:
        json.dump(dict(pv=pv, prog=prog, func=row["name"], tu=row["tu"], words=row["words"]), f)
    Path(os.path.join(d, "draft.c")).write_text(draft)
    with open(os.path.join(d, "verdict.json"), "w") as f:
        json.dump(dict(pv=pv, status="draft", score="-", lever="-", notes=notes[:400]), f)
    return d


def lane(wave, root, pvs, limit, only_h=False, dry=False):
    for p in (PARTNERS, FUNCS, CLASSES):
        if not os.path.isfile(p):
            sys.exit(f"x4port: {p} missing")
    funcs = {(r["prog"], r["vram"]): r for r in jl(FUNCS)}
    rows = [x.rstrip("\n").split("\t") for x in open(PARTNERS) if x.strip()]
    partners, key_of = {}, {}
    for p, v, _, _, k, src, fn, _, _ in rows:
        partners.setdefault((p, v), []).append((src, fn))
        key_of[(p, v)] = k
    opn = sorted((pv for pv in key_of if funcs.get(pv, {}).get("state") in OPEN), key=lambda x: (x[0], int(x[1], 16)))
    members = {}
    for c in jl(CLASSES):
        if c["kind"] == "dup":
            members[c["key"]] = [tuple(m) for m in c["members"]]
    gated = {t[0] for _, t in propagate.registry_rows(REGISTRY) if t[4] == "gated"}
    want = {tuple(x.rsplit(":", 1)) for x in pvs}
    reps, lines, nounit = [], [], 0
    by_key, units = {}, {}
    for pv in opn:
        by_key.setdefault(key_of[pv], []).append(pv)
    for p in sorted({p for p, _ in opn}):
        units[p] = {t[1] for t in (x.split() for x in open(C_UNITS) if not x.startswith("#")) if len(t) >= 2
                    and t[0] == p}
    for k in sorted(by_key, key=lambda k: (by_key[k][0][0], int(by_key[k][0][1], 16))):
        ms = by_key[k]
        if want and not want & set(ms):
            continue
        cand = sorted(want & set(ms), key=lambda x: (x[0], int(x[1], 16))) if want else ms
        # representative: the lowest (prog, vram) member bank can take (include_asm in a c unit), else none
        bankable = [m for m in cand if funcs[m]["state"] == "include_asm" and funcs[m]["tu"] in units[m[0]]]
        rep = bankable[0] if bankable else cand[0]
        banked = [m for m in members.get(k, []) if funcs.get(m, {}).get("state") in ("c", "c-empty")]
        if k in gated:
            lines.append((rep, "class gated"))
        elif banked:
            lines.append((rep, f"class banked {banked[0][0]}:{banked[0][1]}"))
        elif not bankable:
            lines.append((rep, "skipped no-c-unit"))
            nounit += 1
        else:
            reps.append(rep)
    if limit and len(reps) > limit:
        reps = [reps[i * len(reps) // limit] for i in range(limit)]
    if only_h:  # the wave's own packs, open or banked since
        reps = sorted({tuple(json.load(open(f))["pv"].rsplit(":", 1)) for f in Path(root, wave).glob("*/pack.json")},
                      key=lambda x: (x[0], int(x[1], 16)))
        lines = []
    ctx = mmx4_ctx()
    k, blocks = 0, {}
    for rep in reps:
        row, why, done = funcs[rep], [], None
        for src, fn in sorted(partners[rep]):
            try:
                draft, notes, hb = port(ctx, rep[0], row, key_of[rep], src, fn)
                clash = sorted(g[2:] for g, t, _ in hb if blocks.get(g, (t,))[0] != t)
                if clash:
                    raise Skip("x4.h conflict " + " ".join(clash))
            except Skip as e:
                why.append(str(e))
                continue
            for g, t, f in hb:
                f = os.path.normpath(f) if f else ""
                blocks.setdefault(g, (t, f if f and not os.path.isabs(f) and not f.startswith("..") else ""))
            if not only_h:
                write_pack(root, wave, row, rep[0], draft, notes)
            done = f"{src}:{fn}"
            break
        lines.append((rep, f"drafted {done}" if done else "skipped " + "; ".join(dict.fromkeys(why))))
        k += bool(done)
    text = x4h(blocks)
    ok, why, _ = verbatim.check(text)
    if not ok:
        sys.exit(f"x4port: {X4H} refused by verbatim ({why})")
    if dry:
        return dry_report([X4H] if not os.path.isfile(X4H) or Path(X4H).read_text() != text else [],
                          len(homed_out(blocks, homed())))
    Path(X4H).write_text(text)
    for rep, what in sorted(lines, key=lambda x: (x[0][0], int(x[0][1], 16))):
        print(f"X4PORT {rep[0]}:{rep[1]} {what}")
    psyq = sorted(g[2:] for g, (_, f) in blocks.items() if f.startswith(PSYQ))
    print(f"X4PORT psy-q blocks not emitted ({len(psyq)}): {' '.join(psyq) or '-'}")
    if only_h:
        print(f"X4PORT {wave} x4h {k} packs; {X4H} {len(blocks) - len(psyq)} blocks")
        return 0
    print(f"X4PORT {wave} {k} packs of {len(opn)} open; {nounit} classes skipped no-c-unit; {X4H} "
          f"{len(blocks) - len(psyq)} blocks")
    return 0


# ---- repin -----------------------------------------------------------------------------------------------------------

MARKLINE = re.compile(r"^\s*//\s*!")


def code_of(text):
    """text's code tokens, its leading comment (the attribution header), comments and whitespace dropped."""
    if text.lstrip().startswith("/*"):
        text = text.split("*/", 1)[1]
    return " ".join(t for t in TOK.findall(strip_comments(text)))


FDECL = re.compile(r"^(?:extern\s+)?(?P<ret>[\w\s*]+?)\s*\b(?P<name>\w+)\s*\((?P<args>[^()]*)\)\s*;\s*$", re.M)


def cast_calls(kept, draft, body):
    """body with each direct call `f(` cast to the draft's `((R (*)())f)(` where the file's kept declaration of f
    (siblings share it in the overlay's TU, so it stays) has another return type or other non-pointer parameters
    than the draft's prototype: upstream dropped its `((void (*)())f)(x)` casts at 807a01b for real prototypes, and
    `f(x)` under the old `M2C_UNK f(void*);` changes the register allocation (2.1 T5). A name the kept text
    #defines is left alone."""
    alias = dict(re.findall(r"^#define\s+(\w+)\s+(\w+)\s*$", kept, re.M))
    defined = set(re.findall(r"^#define\s+(\w+)", kept, re.M))

    def sig(m):
        ret = " ".join(alias.get(t, t) for t in m.group("ret").replace("*", " * ").split() if t != "extern")
        args = m.group("args").strip()
        if not args:
            return ret, None  # unprototyped
        ps = []
        for p in args.split(","):
            t = p.replace("*", " * ").split()
            t = t[:-1] if len(t) > 1 and t[-1] != "*" and t[-1] not in ("int", "char", "short", "long") else t
            ps.append("*" if "*" in t else " ".join(alias.get(x, x) for x in t))
        return ret, ps

    old = {m.group("name"): sig(m) for m in FDECL.finditer(kept)}
    for m in FDECL.finditer(draft):
        nm = m.group("name")
        if nm in defined or nm not in old:
            continue
        (r0, p0), (r1, p1) = old[nm], sig(m)
        if r0 != r1 or (p0 is not None and p1 is not None and p0 != p1):
            ret = m.group("ret").strip()
            ret = ret[len("extern"):].strip() if ret.startswith("extern ") else ret
            head, rest = body.split("{", 1)
            rest = re.sub(rf"(?<![\w.>]){re.escape(nm)}\s*\(", f"(({ret} (*)()){nm})(", rest)
            body = head + "{" + rest
    return body


def keep_marks(old, new):
    """new with each `// !` mark line of old inserted before the first line of new whose code equals the code line
    that follows the mark in old; Skip when that line is absent from new."""
    lines, out, marks = old.split("\n"), new.split("\n"), []
    for i, x in enumerate(lines):
        if MARKLINE.match(x):
            nxt = next((code_of(y) for y in lines[i + 1:] if code_of(y)), "")
            marks.append((x, nxt))
    for x, nxt in marks:
        at = next((j for j, y in enumerate(out) if nxt and code_of(y) == nxt and not MARKLINE.match(y)), None)
        if at is None:
            raise Skip(f"mark anchor lost: {x.strip()[:60]}")
        out.insert(at, x)
    return "\n".join(out)


def held(hold=HOLD, tree=None):
    """{key: blocker} of the hold list (`key pin blocker`, tab-separated, `#` comments). A row names functions: key
    `path` (every function of that file; include/mmx6/x4.h: x4.h) -> the normalised path; key `prog:func` (one
    function, found through layout.locate, so the row survives a layout move) -> (path, definition line)."""
    rows = [x.rstrip("\n").split("\t") for x in open(hold) if x.strip() and not x.startswith("#")] if os.path.isfile(hold) else []
    out = {}
    for r in rows:
        if "/" not in r[0] and ":" in r[0]:
            prog, fn = r[0].split(":", 1)
            loc = layout.locate(prog, fn, tree or layout.Tree(os.path.abspath(".")))
            if loc is None:
                sys.exit(f"x4port: {hold}: hold key {r[0]} not found (layout.locate)")
            out[(loc[0], loc[1])] = r[2]
        else:
            out[os.path.normpath(r[0])] = r[2]
    return out


def dry_report(would, kept):
    """--dry-run's report: one `X4PORT DRY would change <path>` line per file, then the count line; rc 0."""
    for f in would:
        print(f"X4PORT DRY would change {f}")
    print(f"X4PORT DRY {len(would)} would change; homed {kept} kept out")
    return 0


def repin(hold=HOLD, root=".", dry=False):
    import cards  # noqa: E402  (body_of)
    for p in (PARTNERS, FUNCS):
        if not os.path.isfile(p):
            sys.exit(f"x4port: {p} missing")
    funcs = {(r["prog"], r["name"]): r for r in jl(FUNCS)}
    rows = [x.rstrip("\n").split("\t") for x in open(PARTNERS) if x.strip()]
    tree = layout.Tree(os.path.abspath(root))
    hl, ctx = held(hold, tree), None
    blocks, counts, out = {}, {"same": 0, "changed": 0, "skipped": 0, "held": 0}, []
    by_file, would = {}, []
    for a in adapted(tree):
        by_file.setdefault(a.path, []).append(a)
    for f in sorted(by_file):
        text = Path(root, f).read_text()
        lines, edits = text.split("\n"), []
        for a in by_file[f]:
            # held and at-pin functions are ported for their x4.h blocks only, never rewritten
            m, label = a.m, f"{f}:{a.defname or '-'}"
            hw = hl.get((f, a.dfirst), hl.get(os.path.normpath(f)))
            if hw is not None:
                counts["held"] += 1
                out.append(f"X4PORT REPIN {label} held {hw}")
            if not m.group(3):
                continue
            keep = hw is not None or m.group(1) == PIN
            hsrc, hfn = m.group(2).rsplit(":", 1)
            prog, name = a.prog, a.name
            try:
                if a.dfirst is None:
                    raise Skip("no definition follows the header")
                row = funcs.get((prog, name))
                if row is None:
                    raise Skip(f"no corpus row {prog}:{name}")
                mine = [r for r in rows if r[4].startswith(m.group(3))]
                if not mine:
                    raise Skip(f"no partner of key {m.group(3)}")
                own = [r for r in mine if (r[0], r[1]) == (prog, row["vram"])] or mine
                cands = sorted({(r[5], r[6]) for r in own}, key=lambda x: (x != (hsrc, hfn), x))
                why, got = [], None
                for src, fn in cands:
                    try:
                        ctx = ctx or mmx4_ctx()
                        got = (src, fn) + port(ctx, prog, row, own[0][4], src, fn)
                        break
                    except Skip as e:
                        why.append(f"{src}:{fn} {e}")
                if got is None:
                    raise Skip("; ".join(why))
                src, fn, draft, pnotes, hb = got
                if hw is None and not keep and "member: " in pnotes:  # an unmapped homed unkNN: cc1 would refuse it
                    raise Skip("; ".join(x for x in pnotes.split("; ") if x.startswith("member: ")))
                old, fdef = "\n".join(lines[a.dfirst - 1:a.dlast]), cards.body_of(draft, name)
                if not fdef:
                    raise Skip(f"no definition of {name} in the draft")
                clash = sorted(g[2:] for g, t, _ in hb if blocks.get(g, (t,))[0] != t)
                if clash:
                    raise Skip("x4.h conflict " + " ".join(clash))
                head, body, what = draft.split("\n", 1)[0], None, "same"
                if code_of(fdef) != code_of(old):
                    fdef = cast_calls(text.replace(old, ""), draft.replace(fdef, ""), fdef)
                    body, what = keep_marks(old, fdef), "changed"
            except Skip as e:
                if hw is not None:
                    out[-1] += f" (no blocks: {e})"
                    continue
                counts["skipped"] += 1
                out.append(f"X4PORT REPIN {label} skipped {e}" + (" (at pin, no blocks)" if keep else ""))
                continue
            for g, t, hf in hb:
                hf = os.path.normpath(hf) if hf else ""
                blocks.setdefault(g, (t, hf if hf and not os.path.isabs(hf) and not hf.startswith("..") else ""))
            if keep:
                if hw is None:
                    counts["same"] += 1
                    if what != "same":
                        out.append(f"X4PORT REPIN {label} at pin, port differs (not rewritten) {src}:{fn}")
                continue
            edits.append((a, head, body))
            counts[what] += 1
            out.append(f"X4PORT REPIN {label} {what} {src}:{fn}" + ("" if (src, fn) == (hsrc, hfn) else f" (was {hsrc}:{hfn})"))
        # only each rewritten function's header and definition lines change, bottom-up so earlier ranges hold
        for a, head, body in sorted(edits, key=lambda e: -e[0].first):
            if body is not None:
                lines[a.dfirst - 1:a.dlast] = body.split("\n")
            lines[a.first - 1:a.last] = [head]
        if edits and dry and "\n".join(lines) != text:
            would.append(f)
        elif edits and not dry:
            Path(root, f).write_text("\n".join(lines))
    if X4H in hl:
        out.append(f"X4PORT REPIN {X4H} held {hl[X4H]}")
    else:
        text = x4h(blocks)
        ok, why, _ = verbatim.check(text)
        if not ok:
            sys.exit(f"x4port: {X4H} refused by verbatim ({why})")
        if not dry:
            Path(root, X4H).write_text(text)
        elif not Path(root, X4H).is_file() or Path(root, X4H).read_text() != text:
            would.append(X4H)
    print("\n".join(out))
    print(f"X4PORT REPIN {counts['same']} same {counts['changed']} changed {counts['skipped']} skipped "
          f"{counts['held']} held {len(blocks)} x4.h blocks")
    return dry_report(would, len(homed_out(blocks, homed()))) if dry else 0


# ---- credits ---------------------------------------------------------------------------------------------------------

THIRD = "THIRD_PARTY.md"
CREDITS = ("<!-- x4port credits -->", "<!-- /x4port credits -->")
TABLE = ("| Component | Upstream | Commit / version | License | Paths here | Basis (proof it is shared) |\n"
         "|---|---|---|---|---|---|\n")
ADAPTED = re.compile(r"/\* Adapted from sozud/mmx4 @(\w+) (.+?), AGPL-3\.0; proven shared with X6 by "
                     r"(?:exact signature (\w+)|the exact signature each including draft names)")
ADAPTED_AT = re.compile(r"/\*\s*Adapted from sozud/mmx4\b")
INC_C = re.compile(r'^[ \t]*#[ \t]*include[ \t]+"[^"]+\.c"', re.M)  # an #included C body (adapted(): ends a header's reach)
Adapted = collections.namedtuple("Adapted", "path first last m prog tu name defname dfirst dlast")


def adapted(root="."):
    """[Adapted] of every mmx4 attribution header (ADAPTED) anywhere in a file of the C units' #include closure
    (layout.py; root a repo-shaped dir or a layout.Tree), sorted by (path, first). first/last: the comment's lines;
    dfirst/dlast, defname: the C definition that follows it in that file before any other header and before any
    `#include "<x>.c"` (a header just above an included body credits that body, never the next definition; C0567)
    (None if none);
    prog, tu, name: the first unit (config/c_units.txt order) whose closure brings that definition under its own
    name, else the first under an alias (name = that unit's name for it). Lines 1-based, paths relative to root."""
    tree = root if isinstance(root, layout.Tree) else layout.Tree(os.path.abspath(str(root)))
    defs = {}  # path -> {first line index: (last, defname, [(prog, tu, name)])}
    for p, tu in tree.units():
        for e in tree.entries(tree.unit_rel(p, tu), ctx=p):
            for f in e.fns:
                if f.kind == "def":
                    defs.setdefault(f.path, {}).setdefault(f.first, (f.last, f.defname, []))[2].append((p, tu, f.name))
    out = []
    for rel in sorted(tree.closure()):
        text = "\n".join(tree.lines(rel))
        heads = []
        for h in ADAPTED_AT.finditer(text):
            end = text.find("*/", h.start())
            m = ADAPTED.match(" ".join(text[h.start():end].split())) if end >= 0 else None
            if m:
                heads.append((text.count("\n", 0, h.start()), text.count("\n", 0, end), m))
        starts = sorted(defs.get(rel, {}))
        incs = [text.count("\n", 0, i.start()) for i in INC_C.finditer(text)]
        for k, (h0, h1, m) in enumerate(heads):
            stop = heads[k + 1][0] if k + 1 < len(heads) else len(text)
            stop = next((i for i in incs if h1 < i < stop), stop)  # C0567: an included body ends the header's reach
            d0 = next((d for d in starts if h1 < d < stop), None)
            if d0 is None:
                out.append(Adapted(rel, h0 + 1, h1 + 1, m, None, None, None, None, None, None))
                continue
            d1, dn, sites = defs[rel][d0]
            p, tu, nm = next((x for x in sites if x[2] == dn), sites[0])
            out.append(Adapted(rel, h0 + 1, h1 + 1, m, p, tu, nm, dn, d0 + 1, d1 + 1))
    return out


def credit_rows(root="."):
    """The components table rows: include/mmx6/x4.h (its leading comment), then every attribution header of the
    C units' closure (adapted(): any header anywhere in a file, one row each), in (path, line) order."""
    heads, rows = [], []
    if os.path.isfile(os.path.join(root, X4H)):
        m = ADAPTED.match(" ".join(Path(root, X4H).read_text().split("*/", 1)[0].split()))  # reflow-proof (clang-format)
        if m:
            heads.append((X4H, m))
    for f, m in heads + [(a.path, a.m) for a in adapted(root)]:
        pin, what, key = m.groups()
        basis = f"exact signature `{key}`, `{what}`" if key else f"types and macros of `{what}` used by the rows below"
        rows.append(f"| mmx4 port | [sozud/mmx4](https://github.com/sozud/mmx4) | `{pin}` | AGPL-3.0 | `{f}` | {basis} |")
    return rows


def credits():
    rows = credit_rows()
    block = CREDITS[0] + "\n" + TABLE + "".join(r + "\n" for r in rows) + CREDITS[1]
    text = Path(THIRD).read_text()
    if CREDITS[0] in text:
        a, b = text.index(CREDITS[0]), text.index(CREDITS[1]) + len(CREDITS[1])
    elif TABLE + "\n*(none yet)*" in text:
        a = text.index(TABLE + "\n*(none yet)*")
        b = a + len(TABLE + "\n*(none yet)*")
    else:
        sys.exit(f"x4port: {THIRD} has neither the credits block nor the empty table")
    Path(THIRD).write_text(text[:a] + block + text[b:])
    print(f"X4PORT CREDITS {len(rows)} rows")
    return 0


# ---- self-test -------------------------------------------------------------------------------------------------------

def self_test():
    import cards  # noqa: E402  (top_decls, body_of)
    fails = []
    SELF_FUNC = probe.sym_name(SELF_PROG, int(SELF_VRAM, 16))
    # planted: a name that spells no address resolves from its split asm label row; a spelled one alone does not
    ad = Addrs(SELF_PROG)
    ad.labels = {"alpha_helper": 0x80001000}
    planted = (ad.addr("alpha_helper"), ad.addr("func_8FFFFFF0"))
    print(f"X4PORT self control: planted non-address name alpha_helper -> {planted}")
    if planted != (0x80001000, None):
        fails.append("planted-name")
    shutil.rmtree(SELFTEST, ignore_errors=True)
    clone, objroot = os.path.abspath(f"{SELFTEST}/clone"), os.path.abspath(f"{SELFTEST}/obj")
    src = "src/main/120A0.c"
    at = layout.locate(SELF_PROG, SELF_FUNC, os.getcwd())  # L-B: the unit is a thin include list; the body's role file
    text = Path(at[0]).read_text() if at else ""
    body = cards.body_of(text, SELF_FUNC)
    if body is None:
        print(f"X4PORT self control: {SELF_FUNC}'s body not found (layout.locate -> {at})")
        fails.append("body")
        print(f"X4PORT CONTROL FAIL {' '.join(fails)}")
        return 1
    fake = '#include "common.h"\n' + "\n".join(cards.top_decls(text)) + "\n\n" + body
    fake = re.sub(r"\bfunc_8", "fanc_8", re.sub(r"\bD_8", "Q_8", fake))
    os.makedirs(os.path.dirname(f"{clone}/{src}"))
    Path(f"{clone}/{src}").write_text(fake)
    obj = f"{objroot}/{src}.o"
    os.makedirs(os.path.dirname(obj))
    real = x4share.self_obj()  # the built unit holding SELF_VRAM, by corpus tu (3.4 T14.c4: W324 cut 120A0 -> 18774)
    if real is None or not os.path.isfile(real):
        sys.exit(f"x4port: self-test object missing ({SELF_PROG} {SELF_VRAM} in {x4share.CORPUS}, {real})")
    b = bytearray(Path(real).read_bytes())
    e = Elf(real)
    for i, s in enumerate(e.secs):
        if s[1] == 3 and i != struct.unpack_from("<H", b, 0x32)[0]:  # the symbol string table
            seg = bytes(b[s[4]:s[4] + s[5]]).replace(b"\0D_8", b"\0Q_8").replace(b"\0func_8", b"\0fanc_8")
            b[s[4]:s[4] + s[5]] = seg
    Path(obj).write_bytes(b)
    x6 = next(s for s in x4share.load_x6() if (s["prog"], s["vram"]) == (SELF_PROG, SELF_VRAM))
    row = next(r for r in jl(FUNCS) if (r["prog"], r["vram"]) == (SELF_PROG, SELF_VRAM))
    inc = os.path.abspath("include")
    cpp = ["cpp", "-undef", "-D__GNUC__=2", f"-I{inc}"] + x4share.CPP_TAIL[2:]
    ctx = Ctx(clone, objroot, cpp, cpp)
    xf = "fanc_" + SELF_FUNC[5:]
    try:
        draft, notes, _ = port(ctx, SELF_PROG, row, x6["exact"], src, xf)
    except Skip as ex:
        draft, notes = None, str(ex)
    got = draft.split("\n\n")[-1] if draft else ""
    Path(f"{SELFTEST}/draft.c").write_text(draft or "")
    ok1 = draft is not None and got.strip() == body.strip() and "Q_8" not in draft.split("\n", 1)[1] and "fanc_8" not in draft.split("\n", 1)[1]
    print(f"X4PORT self positive: names mapped back {ok1} ({notes})")
    if ok1:
        d = write_pack(SELFTEST, "W-x4", row, SELF_PROG, draft, notes)
        probes = f"{SELFTEST}/probes"  # scratch counter: the self-test never counts against waves/.probes
        p = subprocess.run([sys.executable, "tools/mmx6/cards.py", "--probe-pack", d, "--probes", probes],
                           capture_output=True, text=True)
        shutil.rmtree(probes, ignore_errors=True)
        line = next((x for x in p.stdout.splitlines() if x.startswith("PACK ")), "no PACK line")
        print(f"X4PORT self probe: {line}")
        ok1 = " match " in line
    if not ok1:
        fails.append("positive")
    # control: one unmasked bit of the fake object's function flipped
    w, m = {n: (w, m) for n, w, m in x4share.functions(obj)}[xf]
    k = next(i for i, x in enumerate(m) if x == 0)
    s = e.defined(SELF_FUNC)
    off = e.secs[s[4]][4] + s[1] + 4 * k
    b2 = bytearray(Path(obj).read_bytes())
    b2[off] ^= 1
    flip = f"{objroot}/flip/{src}.o"
    os.makedirs(os.path.dirname(flip))
    Path(flip).write_bytes(b2)
    ctx.objroot = f"{objroot}/flip"
    try:
        port(ctx, SELF_PROG, row, x6["exact"], src, xf)
        why = "ported"
    except Skip as ex:
        why = str(ex)
    print(f"X4PORT self control: word {k} bit 0 flipped -> {why}")
    if why != "not exact":
        fails.append("flip")
    ctx.objroot = objroot

    def shift(r6):
        i = next(i for i in sorted(r6) if r6[i][0] == 6)
        return {**r6, i: (r6[i][0], r6[i][1], r6[i][2] + 4)}
    try:
        d2, _, _ = port(ctx, SELF_PROG, row, x6["exact"], src, xf, tamper=shift)
        moved = d2.split("\n\n")[-1].strip() != body.strip()
    except Skip as ex:
        moved = False
        print(f"X4PORT self control: shift skipped {ex}")
    print(f"X4PORT self control: X6 addend +4 -> other symbol {moved}")
    if not moved:
        fails.append("shift")
    # control: a function-like macro in the live branch of an in-body #ifdef survives porting; the dead branch goes
    i = body.index("{") + 1
    live = body[:i] + "\n    PLANT_M(0);" + body[i:]
    cond = body[:i] + "\n#ifdef X4PORT_NEVER_DEFINED\n    DEAD_PLANT(1);\n#else\n    PLANT_M(0);\n#endif" + body[i:]
    fake2 = '#include "common.h"\n#define PLANT_M(x) ((void)(x))\n' + "\n".join(cards.top_decls(text)) + "\n\n" + cond
    Path(f"{clone}/{src}").write_text(re.sub(r"\bfunc_8", "fanc_8", re.sub(r"\bD_8", "Q_8", fake2)))
    ctx.tus.pop(src, None)
    try:
        d3, n3, hb = port(ctx, SELF_PROG, row, x6["exact"], src, xf)
    except Skip as ex:
        d3, n3, hb = "", str(ex), []
    kept = (d3.split("\n\n")[-1].strip() == live.strip() and "(raw-if)" in n3
            and any(k == "m PLANT_M" and "#define PLANT_M(x)" in t for k, t, _ in hb))
    print(f"X4PORT self control: macro kept unexpanded under #ifdef, dead branch dropped {kept} ({n3})")
    if not kept:
        fails.append("ifdef-macro")
    # control: a psy-q-origin block never reaches x4.h, nor its file the attribution
    t = x4h({"t X4_D_X4_RECT": ("#ifndef X4_D_X4_RECT\n#define X4_D_X4_RECT\nPSYQ_PLANT\n#endif", PSYQ + "LIBGPU.H"),
             "m FOO": ("#ifndef FOO\n#define FOO 1\n#endif", "include/common.h")})
    clean = "PSYQ_PLANT" not in t and PSYQ not in t and "#define FOO 1" in t and '#include "mmx6/psyq_api.h"' in t
    print(f"X4PORT self control: psy-q block kept out of x4.h {clean}")
    if not clean:
        fails.append("psyq")
    # control: a homed tag's block (as a draft's port would hand it) stays out of x4.h; its alias and home come instead
    plant = "struct X4_PlantObj {\n    s8 plant_member;\n};"
    t = x4h({"t X4_D_PlantObj": (f"#ifndef X4_D_PlantObj\n#define X4_D_PlantObj\n{plant}\n#endif", "include/obj.h"),
             "t X4_D_Other": ("#ifndef X4_D_Other\n#define X4_D_Other\nstruct X4_Other { s8 o; };\n#endif", "include/obj.h")},
            {"X4_PlantObj": ("include/mmx6/plant_home.h", "PlantObj")})
    home = ("plant_member" not in t and "#define X4_PlantObj PlantObj" in t and t.count('#include "mmx6/plant_home.h"') == 1
            and "struct X4_Other {" in t and t.index("struct X4_Other {") < t.index('#include "mmx6/plant_home.h"'))
    print(f"X4PORT self control: homed tag kept out of x4.h, alias and home include emitted {home}")
    if not home:
        fails.append("homed")
    # control: an upstream `unkNN` on a typed homed base becomes the homed member at +0xNN; an unmapped offset is refused
    mb, mr = homed_members("void f(struct X4_PlayerObj* self) {\n    self->unk5 = 1;\n    self->unkFFF = 2;\n}")
    mapped = "self->action = 1;" in mb and "self->unkFFF = 2;" in mb and "unk5" not in mb and \
        mr == ["member: PlayerObj.unkFFF no homed member at +0xFFF"]
    print(f"X4PORT self control: homed unk5 -> action, unmapped +0xFFF refused and kept {mapped} ({mr})")
    if not mapped:
        fails.append("member")
    # control: on a planted unit tree (plain, then as a layout.role_tree) a whole-file `path` hold, a `prog:func` hold in
    # a two-function file and a held x4.h are never rewritten by --repin; the file's other function is its own line
    mini, x4h0 = os.path.abspath(f"{SELFTEST}/tree"), Path(X4H).read_bytes() if os.path.isfile(X4H) else None
    hd = HEADER.format(pin="0000000", src=src, func=xf, key=x6["exact"])
    plants = {"config/c_units.txt": f"{SELF_PROG} {SELF_TU}\n",
              f"src/{SELF_PROG}/{SELF_TU}.c": '#include "../shared/held/whole.c"\n\n#include "../shared/held/multi.c"\n',
              "src/shared/held/whole.c": hd + "void x4port_selftest_whole(void) {\n}\n",
              "src/shared/held/multi.c": hd + body.strip() + "\n\n" + hd + "void x4port_selftest_two(void) {\n}\n"}
    for rel, t in plants.items():
        os.makedirs(os.path.dirname(f"{mini}/{rel}"), exist_ok=True)
        Path(f"{mini}/{rel}").write_text(t)
    Path(f"{SELFTEST}/hold.tsv").write_text(f"# key\tpin\tblocker\nsrc/shared/held/whole.c\t0000000\tplanted\n"
                                            f"{SELF_PROG}:{SELF_FUNC}\t0000000\tplanted\n{X4H}\t0000000\tplanted\n")
    want = [f"X4PORT REPIN src/shared/held/multi.c:{SELF_FUNC} held planted",
            f"X4PORT REPIN src/shared/held/multi.c:x4port_selftest_two skipped no corpus row {SELF_PROG}:x4port_selftest_two",
            "X4PORT REPIN src/shared/held/whole.c:x4port_selftest_whole held planted", f"X4PORT REPIN {X4H} held planted"]
    runs = []
    try:
        for role in (False, True):
            with layout.role_tree(SELF_PROG, SELF_TU, root=mini) if role else contextlib.nullcontext():
                with contextlib.redirect_stdout(io.StringIO()) as so:
                    repin(f"{SELFTEST}/hold.tsv", mini)
            lines = so.getvalue().splitlines()
            runs.append(all(any(x == w or x.startswith(w + " (no blocks") for x in lines) for w in want)
                        and lines[-1].startswith("X4PORT REPIN 0 same 0 changed 1 skipped 2 held"))
    except layout.Refuse as ex:
        print(f"X4PORT self control: role tree {ex}")
    kept = (runs == [True, True] and all(Path(f"{mini}/{r}").read_text() == t for r, t in plants.items())
            and (Path(X4H).read_bytes() if os.path.isfile(X4H) else None) == x4h0 and not os.path.exists(f"{mini}/{X4H}"))
    print(f"X4PORT self control: path and prog:func holds, two-function file and x4.h byte-identical after repin, "
          f"plain and role tree {runs} {kept}")
    if not kept:
        fails.append("held")
    # control: --repin --dry-run on the planted tree with no holds computes the rewrites and writes no file
    Path(f"{SELFTEST}/hold0.tsv").write_text("# key\tpin\tblocker\n")
    with contextlib.redirect_stdout(io.StringIO()) as so:
        rc = repin(f"{SELFTEST}/hold0.tsv", mini, dry=True)
    last = so.getvalue().splitlines()[-1:] or [""]
    m = re.fullmatch(r"X4PORT DRY (\d+) would change; homed \d+ kept out", last[0])
    dry = (rc == 0 and m is not None and int(m.group(1)) >= 1 and f"X4PORT DRY would change {X4H}" in so.getvalue()
           and all(Path(f"{mini}/{r}").read_text() == t for r, t in plants.items())
           and (Path(X4H).read_bytes() if os.path.isfile(X4H) else None) == x4h0 and not os.path.exists(f"{mini}/{X4H}"))
    print(f"X4PORT self control: dry-run repin reports changes and writes no file {dry} ({last[0]})")
    if not dry:
        fails.append("dry-run")
    # control (C0567): a header just above an `#include` of a shared body credits that body, not the next definition
    mini2, unit2 = os.path.abspath(f"{SELFTEST}/tree2"), f"src/{SELF_PROG}/{SELF_TU}.c"
    for rel, t in {"config/c_units.txt": f"{SELF_PROG} {SELF_TU}\n",
                   unit2: hd + '#include "../shared/inc/body.c"\n\nvoid x4port_selftest_after(void) {\n}\n',
                   "src/shared/inc/body.c": "void x4port_selftest_inc(void) {\n}\n"}.items():
        os.makedirs(os.path.dirname(f"{mini2}/{rel}"), exist_ok=True)
        Path(f"{mini2}/{rel}").write_text(t)
    a2 = [(x.defname, x.dfirst) for x in adapted(mini2) if x.path == unit2]
    inc = a2 == [(None, None)]
    print(f"X4PORT self control: header above an #include binds no later definition {inc} ({a2})")
    if not inc:
        fails.append("include-header")
    # control: adapted() and the credit rows of today's tree are the same when a unit holding adapted files is a role tree
    a0, r0 = adapted("."), credit_rows()
    p6, t6 = next((x.prog, x.tu) for x in a0 if x.prog)
    unit, role = f"src/{p6}/{t6}.c", f"src/{p6}/{layout.ROLE_DIR}/{t6}.c"
    try:
        with layout.role_tree(p6, t6):
            a1, r1 = adapted("."), credit_rows()
    except layout.Refuse as ex:
        a1, r1 = [], [str(ex)]
    key = lambda xs: [(unit if x.path == role else x.path,) + tuple(x[1:3]) + tuple(x[4:]) for x in xs]
    same = key(a0) == key(a1) and r0 == r1 and any(x.prog for x in a0)
    print(f"X4PORT self control: {len(a0)} headers, {len(r0)} credit rows same in role tree of {p6}/{t6} {same}")
    if not same:
        fails.append("role-tree")
    if fails:
        print(f"X4PORT CONTROL FAIL {' '.join(fails)}")
        return 1
    shutil.rmtree(SELFTEST, ignore_errors=True)
    print("X4PORT CONTROL OK")
    return 0


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--wave", help="lane wave id (W-x4)")
    ap.add_argument("--root", default="waves")
    ap.add_argument("--pv", action="append", default=[], help="port only the class of this prog:0xVRAM (repeatable)")
    ap.add_argument("--limit", type=int, default=0, help="a deterministic stride sample of K representatives")
    ap.add_argument("--x4h", action="store_true", help="with --wave: rewrite include/mmx6/x4.h only, no packs")
    ap.add_argument("--credits", action="store_true", help=f"rewrite the mmx4 credits table of {THIRD}")
    ap.add_argument("--repin", action="store_true", help=f"re-port every adapted function at another pin, except those {HOLD} holds")
    ap.add_argument("--dry-run", action="store_true", help="with --repin or --x4h: compute all, write nothing, list "
                    "the files that would change")
    ap.add_argument("--self-test", action="store_true")
    a = ap.parse_args()
    if a.dry_run and not (a.repin or a.x4h):
        ap.error("--dry-run needs --repin or --x4h")
    if a.self_test:
        sys.exit(self_test())
    if a.credits:
        sys.exit(credits())
    if a.repin:
        sys.exit(repin(dry=a.dry_run))
    if not (a.wave and re.fullmatch(r"W-[a-z0-9]+", a.wave)):
        ap.error("--wave W-<lane> required")
    sys.exit(lane(a.wave, a.root, a.pv, a.limit, a.x4h, a.dry_run))


if __name__ == "__main__":
    main()
