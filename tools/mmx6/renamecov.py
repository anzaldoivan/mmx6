#!/usr/bin/env python3
"""renamecov.py -- rename coverage: every named symbol has a recorded basis; every `x4` basis row validates (stdlib).

  renamecov.py --all
      -> scans the real tree (config/us/symbols.*.txt, src/**/*.c|h, config/symbols/basis.tsv, config/x4/names.tsv,
         config/refs.toml) and prints the lines below.
  renamecov.py --self-test
      -> planted tree under .run/<phase>/renamecov-selftest/ (removed at the end): a clean tree passes; a symbols-file
         symbol with no basis, a src extern with no basis, an x4 row with a wrong name and an sdk row of tier `lead`
         are each refused with the right why; an sdk row of tier `proven-at-gate` passes; the src extern case again
         in a body under src/shared/<system>/ (no prog in its path) that a rock_01 unit includes through a role file
         is reported under rock_01; on a two-program dedup class a hand row citing no anchor is refused
         `shared-body`, rows citing a member define target or an exemplar define source pass, a `community` row
         without `code:` is DEFER and an `x4` row is not checked. Ends `RENAMECOV CONTROL OK` rc 0, or `RENAMECOV CONTROL FAIL <case>` rc 1.

Inputs
  symbols   config/us/symbols.<prog>.txt (prog = the filename middle): lines `name = 0xADDR; ...`; `//` lines skipped.
  src       src/**/*.c|h. progs = those of the units whose #include closure reaches the file (layout.includers:
            units, role files, src/shared bodies; c_units.txt order); a file outside every closure: the path part
            after src/ or src/shared/ (src/probes and files directly in src/ -> main). A src symbol = a column-0 file-scope declaration or definition with external linkage
            (brace depth 0, outside comments and preprocessor lines; not `static`, `typedef`, a bare struct/union/
            enum tag, a macro call or a body line). Its vram: the name in the first of its progs' symbols files
            that holds it, else in main's (overlays reference exe symbols, C0125), else `-` (reported under
            its first prog).
  basis     config/symbols/basis.tsv: `#` header, TAB `prog vram name basis-kind basis-ref tier`.
  names     config/x4/names.tsv: no header, TAB `prog vram kind x6name alias tier scope votes basis`.
  pin       config/refs.toml, the `[[ref]]` named "mmx4": `ref`[:7].

Rules
  Exempt (neither counted nor refused): placeholders `(func|D)_[<v>_]<8 hex>[_tag]` (`<v>` a version id us|eu|jp,
  e.g. func_jp_80012D08; the `_tag` form is a link-only second name, e.g. func_800139A0_2p) and segment symbols `<prog>_<UPPER>_(START|END|SIZE|VRAM)`.
  Every other symbol (distinct prog, vram, name) counts and needs a basis row with the same prog and name (and the
  same vram for a symbols-file symbol; for a src symbol a row of its prog or main is enough): else `no basis`.
  Each `x4` basis row, against the names.tsv row at its (prog, vram) (docs/naming.md, the mirror of
  x4names.py --promote):
    no names row               no names.tsv row at (prog, vram)
    basis mismatch             the names basis minus its `x4 ` prefix is not a prefix of basis-ref
    pin <sha7> not <pin7>      basis-ref's `sozud/mmx4@<sha7>` is not the refs.toml pin (`-` when absent)
    tier <t>                   func needs gate, data needs slot, and the basis tier equals the names tier
    scope <s> without role     scope engine passes; scope object passes only with a `; role <evidence>` clause
    scope <s>                  any other scope
    name <n> not <alias>       without a role clause the name is the names alias (col 5)
    role name equals alias <a> with a role clause the name differs from the alias
  Each `sdk` basis row (a PsyQ SDK library match): tier must be `proven-at-gate`, else `tier <t>`; counted as other.
  Shared body (R575 (2), mmx5 M22): a basis row of any kind but `x4`/`sdk` whose (prog, vram) is the exemplar or a
  member of a <symdir>/dedup_registry.txt class spanning >= 2 programs must cite (word-bounded) a site anchor other
  than its own name, else `shared-body`. Anchors: a member's own `define a=b` targets `b`; for the exemplar, every
  member's sources `a`; for prog != main also any symbol inside that overlay's image (a name of symbols.<prog>.txt or
  a `func_|D_<hex>` token; image = <symdir>/<prog>.yaml segment `vram:` + the closing `- [0xSIZE]`). A failing
  `community` row without a `code:` ref is a Tweaks-only name kept until 3.5d (R610): DEFER, not a refusal.

Lines (sorted, stable)
  RENAMECOV REFUSE <prog> <vram> <name> <why>     one per fault
  RENAMECOV DEFER <prog> <vram> <name> shared-body (R610)   not counted
  RENAMES x4 <k> role <r> other <o>                basis rows: x4 without role, x4 with role, other kinds (not a gate)
  RENAMECOV OK <n> symbols                         rc 0
  RENAMECOV FAIL <m> refusals                      rc 1 (RENAMES still printed)
"""
import argparse
import os
import re
import shutil
import sys
import tomllib
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import layout  # noqa: E402  (includers: a source file's programs, from the C units' #include closure)
from paths import CONFIG_V  # noqa: E402  (the version axis, 3.3 T37)

ROOT = Path(__file__).resolve().parents[2]


def phase_scratch(root):
    """The open phase's temp folder (as tools/run.sh: `# Phase <id>` line 1 of PHASE_PLAN.md), else .run (no plan)."""
    try:
        line = (root / "phase-ends/current/PHASE_PLAN.md").read_text().split("\n", 1)[0]
    except OSError:
        line = ""
    m = re.match(r"#\s*Phase\s+([A-Za-z0-9._-]+)", line)
    return root / ".run" if not m or m.group(1) in (".", "..") else root / ".run" / m.group(1)


EXE = "main"
SELFTEST = phase_scratch(ROOT) / "renamecov-selftest"
PLACEHOLDER = re.compile(r"^(func|D)_(?:(?:us|eu|jp)_)?[0-9A-Fa-f]{8}(_\w+)?$")  # infix: version ids
SYMLINE = re.compile(r"^\s*([A-Za-z_]\w*)\s*=\s*0x([0-9A-Fa-f]+)\s*;")
# a column-0 declaration or definition: type words, then the name (or `(*name)`), then ( [ = ; or ,
DECL = re.compile(r"^(?:extern\s+)?(?:const\s+|volatile\s+|signed\s+|unsigned\s+)*[A-Za-z_]\w*(?:[\w \*]*?)"
                  r"[\s\*]\(?\s*\*?\s*([A-Za-z_]\w*)\s*\)?\s*(\(|\[|=|;|,)")
NOT_DECL = re.compile(r"^(static|typedef|return|if|else|for|while|do|switch|case|goto|break|continue|default)\b"
                      r"|^(struct|union|enum)\s+\w*\s*(\{|;|$)")
ROLE = re.compile(r";\s*role\s+\S")
PIN = re.compile(r"sozud/mmx4@([0-9A-Fa-f]+)")


def segment(prog, name):
    return re.match(rf"^{re.escape(prog)}_[A-Z]+_(START|END|SIZE|VRAM)$", name) is not None


def exempt(prog, name):
    return PLACEHOLDER.match(name) is not None or segment(prog, name)


def read_tsv(path):
    """Rows of a TAB file, `#` lines skipped; [] when absent."""
    if not os.path.isfile(path):
        return []
    return [x.split("\t") for x in Path(path).read_text().splitlines() if x and not x.startswith("#")]


def read_symbols(symdir):
    """{prog: {name: vram}} from <symdir>/symbols.<prog>.txt."""
    out = {}
    for p in sorted(Path(symdir).glob("symbols.*.txt")):
        prog = p.name[len("symbols."):-len(".txt")]
        table = out.setdefault(prog, {})
        for line in p.read_text(errors="replace").splitlines():
            if line.lstrip().startswith("//"):
                continue
            m = SYMLINE.match(line)
            if m:
                table.setdefault(m.group(1), f"0x{int(m.group(2), 16):08X}")
    return out


def src_prog(rel):
    parts = rel.parts
    if parts and parts[0] == "shared":
        parts = parts[1:]
    if len(parts) < 2 or parts[0] == "probes":
        return EXE
    return parts[0]


def scrub(line, in_comment):
    """The line with comments, strings and char literals blanked; returns (text, still-in-block-comment)."""
    out, i, n = [], 0, len(line)
    while i < n:
        if in_comment:
            j = line.find("*/", i)
            if j < 0:
                return "".join(out), True
            out.append(" " * (j + 2 - i))
            i, in_comment = j + 2, False
        elif line.startswith("/*", i):
            in_comment = True
        elif line.startswith("//", i):
            break
        elif line[i] in "\"'":
            q, j = line[i], i + 1
            while j < n and line[j] != q:
                j += 2 if line[j] == "\\" else 1
            out.append(" " * (min(j + 1, n) - i))
            i = j + 1
        else:
            out.append(line[i])
            i += 1
    return "".join(out), in_comment


def src_names(text):
    """The external-linkage names declared or defined at file scope, column 0, in one C file's text."""
    names, depth, in_comment, cont = [], 0, False, False
    for raw in text.splitlines():
        if cont:  # a preprocessor continuation line
            cont = raw.rstrip().endswith("\\")
            continue
        col0 = depth == 0 and not in_comment and raw[:1] not in ("", " ", "\t", "}", "#", "/")
        if depth == 0 and not in_comment and raw.startswith("#"):
            cont = raw.rstrip().endswith("\\")
            continue
        line, in_comment = scrub(raw, in_comment)
        if col0 and not NOT_DECL.match(line):
            m = DECL.match(line)
            if m:
                names.append(m.group(1))
        depth = max(0, depth + line.count("{") - line.count("}"))
    return names


def collect(symdir, srcdir):
    """{(prog, vram, name)} of the counted (non-exempt) symbols, and the symbols table."""
    syms = read_symbols(symdir)
    found = set()
    for prog, table in syms.items():
        for name, vram in table.items():
            if not exempt(prog, name):
                found.add((prog, vram, name, "sym"))
    srcdir = Path(srcdir)
    inc = layout.includers(str(srcdir.parent))
    for p in sorted(srcdir.rglob("*")):
        if p.suffix not in (".c", ".h") or not p.is_file():
            continue
        rel = p.relative_to(srcdir)
        progs = list(dict.fromkeys(u[0] for u in inc.get("src/" + rel.as_posix(), []))) or [src_prog(rel)]
        for name in src_names(p.read_text(errors="replace")):
            prog = next((q for q in progs if name in syms.get(q, {})), progs[0])
            if exempt(prog, name):
                continue
            if name in syms.get(prog, {}):
                found.add((prog, syms[prog][name], name, "src"))
            elif name in syms.get(EXE, {}):
                found.add((EXE, syms[EXE][name], name, "src"))
            else:
                found.add((prog, "-", name, "src"))
    return found


def read_pin(refs):
    with open(refs, "rb") as f:
        rows = [r for r in tomllib.load(f).get("ref", []) if r.get("name") == "mmx4"]
    return rows[0]["ref"][:7] if rows else "-"


def read_image(symdir, prog):
    """(lo, hi) of an overlay's image from <symdir>/<prog>.yaml: the segment `vram:` and the closing `- [0xSIZE]`."""
    p = Path(symdir) / f"{prog}.yaml"
    if not p.is_file():
        return None
    text = p.read_text()
    v = re.search(r"^\s+vram:\s*0x([0-9A-Fa-f]+)", text, re.M)
    ends = re.findall(r"^\s*- \[0x([0-9A-Fa-f]+)\]\s*$", text, re.M)
    if not v or not ends:
        return None
    lo = int(v.group(1), 16)
    return lo, lo + int(ends[-1], 16)


def read_classes(symdir):
    """{(prog, vram): set of site anchors} for every exemplar or member of a dedup_registry class that spans >= 2
    programs. member: the `b` of its own `define a=b` pairs; exemplar: the `a` of every member's pairs."""
    classes = {}
    p = Path(symdir) / "dedup_registry.txt"
    for line in (p.read_text().splitlines() if p.is_file() else []):
        f = line.split(None, 5)
        if len(f) < 5 or line.startswith("#"):
            continue
        words = f[5].split() if len(f) > 5 else []
        after = words[words.index("define") + 1:] if "define" in words else []
        pairs = [x.split("=", 1) for x in after if "=" in x]
        c = classes.setdefault(f[0], {"ex": f[1], "rows": {}})
        c["rows"].setdefault(f[3], []).extend(pairs)
    out = {}
    for c in classes.values():
        sites = set(c["rows"]) | {c["ex"]}
        if len({s.split(":", 1)[0] for s in sites}) < 2:
            continue
        for s in sites:
            anchors = out.setdefault(tuple(s.split(":", 1)), set())
            if s == c["ex"]:
                anchors.update(a for m in c["rows"].values() for a, _ in m)
            else:
                anchors.update(b for _, b in c["rows"][s])
    return out


IDENT = re.compile(r"\b[A-Za-z_]\w*")
HEXSYM = re.compile(r"^(?:func|D)_([0-9A-Fa-f]{8})$")


def shared_body_ok(row, anchors, syms, image):
    """A row on a multi-program class cites a site anchor other than its own name (R575 (2))."""
    prog, _, name, _, ref = (row + [""] * 5)[:5]
    toks = set(IDENT.findall(ref)) - {name}
    if toks & anchors:
        return True
    if prog == EXE or image is None:
        return False
    lo, hi = image
    for t in toks:
        m = HEXSYM.match(t)
        a = int(m.group(1), 16) if m else (int(syms[t], 16) if t in syms else None)
        if a is not None and lo <= a < hi:
            return True
    return False


def check_x4(row, names, pin7):
    """The faults of one x4 basis row (list of why strings)."""
    prog, vram, name, _, ref, tier = (row + [""] * 6)[:6]
    nr = names.get((prog, vram))
    if nr is None:
        return ["no names row"]
    _, _, kind, _, alias, ntier, scope, _, nbasis = (nr + [""] * 9)[:9]
    why = []
    role = ROLE.search(ref) is not None
    if not nbasis.startswith("x4 ") or not ref.startswith(nbasis[3:]):
        why.append("basis mismatch")
    m = PIN.search(ref)
    sha7 = m.group(1)[:7] if m else "-"
    if sha7 != pin7:
        why.append(f"pin {sha7} not {pin7}")
    need = "slot" if kind == "data" else "gate"
    if tier != need or tier != ntier:
        why.append(f"tier {tier if tier != need else ntier}")
    if scope == "object" and not role:
        why.append(f"scope {scope} without role")
    elif scope not in ("engine", "object"):
        why.append(f"scope {scope}")
    if not role and name != alias:
        why.append(f"name {name} not {alias}")
    elif role and name == alias:
        why.append(f"role name equals alias {alias}")
    return why


def scan(symdir, srcdir, basis_path, names_path, refs_path):
    """Run every check; returns (refuse lines, defer lines, renames line, n symbols)."""
    basis = read_tsv(basis_path)
    classes = read_classes(symdir)
    syms = read_symbols(symdir)
    images = {}
    defer = set()
    names = {(r[0], r[1]): r for r in read_tsv(names_path) if len(r) >= 2}
    pin7 = read_pin(refs_path)
    have = {(r[0], r[2]) for r in basis if len(r) >= 3}
    have_at = {(r[0], r[1], r[2]) for r in basis if len(r) >= 3}
    found = collect(symdir, srcdir)
    refuse = set()
    for prog, vram, name, origin in found:
        if origin == "sym":
            ok = (prog, vram, name) in have_at
        else:
            ok = (prog, name) in have or (EXE, name) in have
        if not ok:
            refuse.add(f"RENAMECOV REFUSE {prog} {vram} {name} no basis")
    k = r = o = 0
    for row in basis:
        site = tuple(row[:2])
        if len(row) >= 4 and row[3] not in ("x4", "sdk") and site in classes:
            if site[0] not in images:
                images[site[0]] = read_image(symdir, site[0])
            if not shared_body_ok(row, classes[site], syms.get(site[0], {}), images[site[0]]):
                if row[3] == "community" and "code:" not in (row + [""] * 5)[4]:
                    defer.add(f"RENAMECOV DEFER {row[0]} {row[1]} {row[2]} shared-body (R610)")
                else:
                    refuse.add(f"RENAMECOV REFUSE {row[0]} {row[1]} {row[2]} shared-body")
        if len(row) < 4 or row[3] != "x4":
            o += 1
            if len(row) >= 4 and row[3] == "sdk" and (row + [""] * 6)[5] != "proven-at-gate":
                refuse.add(f"RENAMECOV REFUSE {row[0]} {row[1]} {row[2]} tier {(row + [''] * 6)[5]}")
            continue
        if ROLE.search(row[4] if len(row) > 4 else ""):
            r += 1
        else:
            k += 1
        for why in check_x4(row, names, pin7):
            refuse.add(f"RENAMECOV REFUSE {row[0]} {row[1]} {row[2]} {why}")
    n = len({(p, v, nm) for p, v, nm, _ in found})
    return sorted(refuse), sorted(defer), f"RENAMES x4 {k} role {r} other {o}", n


def report(refuse, defer, renames, n):
    for line in refuse + defer:
        print(line)
    print(renames)
    if refuse:
        print(f"RENAMECOV FAIL {len(refuse)} refusals")
        return 1
    print(f"RENAMECOV OK {n} symbols")
    return 0


def real():
    return scan(ROOT / CONFIG_V, ROOT / "src", ROOT / "config/symbols/basis.tsv", ROOT / "config/x4/names.tsv",
                ROOT / "config/refs.toml")


# ---- self-test: planted tree, never the real files (C0054) ----------------------------------------------------------

PIN_FULL = "abcdef0123456789abcdef0123456789abcdef01"
NB = "x4 exact 0123456789ab sozud/mmx4@abcdef0 src/main/a.c:do_thing"


def plant(base, extra_sym="", extra_src="", alias="do_thing", extra_basis="", role="", dedup=False):
    if base.exists():
        shutil.rmtree(base)
    (base / "config/symbols").mkdir(parents=True)
    (base / CONFIG_V).mkdir(parents=True)
    (base / "src/shared/rock_01").mkdir(parents=True)
    (base / CONFIG_V / "symbols.main.txt").write_text(
        "// header\n// basis: hand\n__start = 0x80054AD8;\nfunc_80010000 = 0x80010000; // type:func\n"
        "do_thing = 0x80010010;\n" + extra_sym)
    (base / CONFIG_V / "symbols.rock_01.txt").write_text("D_801E0000_r = 0x801E0000;\n")
    (base / "src/shared/rock_01/func_801E0004.c").write_text(
        "/* extern int not_me; */\n#define M(x) \\\n    int nor_me;\n"
        "extern u8 rock_01_RODATA_START[];\nextern s32 D_801E0000_r[];\nstatic int hidden;\n"
        "typedef struct Foo { int a; } Foo;\nstruct Bar;\nvoid do_thing(void);\n" + extra_src +
        "void func_801E0004(void) {\nint inner;\n}\n")
    head = "# prog\tvram\tname\tbasis-kind\tbasis-ref\ttier\n"
    (base / "config/symbols/basis.tsv").write_text(
        head + f"main\t0x80010010\tdo_thing\tx4\t{NB[3:]}; corroborator hand community\tgate\n"
        "main\t0x80054AD8\t__start\tcommunity\tcrt0\t-\n" + extra_basis)
    (base / "names.tsv").write_text(f"main\t0x80010010\tfunc\tfunc_80010010\t{alias}\tgate\tengine\t-\t{NB}\n")
    if role:                                         # unit rock_01 u -> role file sys/r.c -> src/shared/stage/s.c
        for rel, text in (("config/c_units.txt", "rock_01 u\n"), ("src/rock_01/u.c", '#include "sys/r.c"\n'),
                          ("src/rock_01/sys/r.c", '#include "../../shared/stage/s.c"\n'),
                          ("src/shared/stage/s.c", role)):
            (base / rel).parent.mkdir(parents=True, exist_ok=True)
            (base / rel).write_text(text)
    if dedup:                                        # a two-program class: exemplar rock_01, members on main
        k = "k1 rock_01:0x801E0004 src/shared/b.c"
        (base / CONFIG_V / "dedup_registry.txt").write_text(
            "# header\n" f"{k} rock_01:0x801E0004 gated exemplar\n"
            f"{k} main:0x80010010 gated define ex_body=do_thing\n"
            f"{k} main:0x80010020 gated define ex_body=mem_body D_80030000=D_80030010\n")
        (base / CONFIG_V / "rock_01.yaml").write_text("segments:\n  - name: rock_01\n    vram: 0x801E0000\n"
                                                      "  - [0x1000]\n")
    (base / "refs.toml").write_text(f'[[ref]]\nname = "other"\nref = "1111111"\n\n[[ref]]\nname = "mmx4"\n'
                                    f'ref = "{PIN_FULL}"\n')


def selftest():
    cases = [
        ("clean", {}, None),
        ("sym-no-basis", {"extra_sym": "g_Planted = 0x80020000;\n"},
         "RENAMECOV REFUSE main 0x80020000 g_Planted no basis"),
        ("src-no-basis", {"extra_src": "extern s32 planted_extern;\n"},
         "RENAMECOV REFUSE rock_01 - planted_extern no basis"),
        ("src-version-placeholder", {"extra_src": "extern s32 func_jp_80012D08;\n"}, None),
        ("src-version-non-placeholder", {"extra_src": "extern s32 func_jp_foo;\n"},
         "RENAMECOV REFUSE rock_01 - func_jp_foo no basis"),
        ("role-src-no-basis", {"role": "extern s32 planted_extern;\n"},
         "RENAMECOV REFUSE rock_01 - planted_extern no basis"),
        ("x4-wrong-name", {"alias": "other_thing"},
         "RENAMECOV REFUSE main 0x80010010 do_thing name do_thing not other_thing"),
        ("sdk-proven", {"extra_basis": "main\t0x80050000\tCdInit\tsdk\tLIBCD CDINIT.OBJ\tproven-at-gate\n"},
         None),
        ("sdk-lead", {"extra_basis": "main\t0x80050000\tCdInit\tsdk\tLIBCD CDINIT.OBJ\tlead\n"},
         "RENAMECOV REFUSE main 0x80050000 CdInit tier lead"),
        ("shared-x4-unchecked", {"dedup": True}, None),
        ("shared-no-anchor", {"dedup": True, "extra_basis": "main\t0x80010020\tmem_body\tcode\tsrc/b.c:3 mem_body\t-\n"},
         "RENAMECOV REFUSE main 0x80010020 mem_body shared-body"),
        ("shared-member-define", {"dedup": True,
                                  "extra_basis": "main\t0x80010020\tmem_body\tcode\tsrc/b.c:3 D_80030010\t-\n"}, None),
        ("shared-exemplar-define", {"dedup": True,
                                    "extra_basis": "rock_01\t0x801E0004\tex_body\tcode\tsrc/b.c:3 D_80030000\t-\n"},
         None),
        ("shared-community-defer", {"dedup": True,
                                    "extra_basis": "main\t0x80010020\tmem_body\tcommunity\ttweaks.tsv:1 mem_body\t-\n"},
         "RENAMECOV DEFER main 0x80010020 mem_body shared-body (R610)"),
    ]
    rc = 0
    try:
        for case, kw, want in cases:
            plant(SELFTEST, **kw)
            refuse, defer, renames, n = scan(SELFTEST / CONFIG_V, SELFTEST / "src",
                                             SELFTEST / "config/symbols/basis.tsv", SELFTEST / "names.tsv",
                                             SELFTEST / "refs.toml")
            ok = renames == f"RENAMES x4 1 role 0 other {1 + ('extra_basis' in kw)}"
            ok = ok and (refuse + defer == [] and n == 2 if want is None else refuse + defer == [want])
            if not ok:
                print(f"RENAMECOV CONTROL FAIL {case}")
                for line in refuse + defer + [renames, f"n {n}"]:
                    print(f"  {line}")
                rc = 1
    finally:
        shutil.rmtree(SELFTEST, ignore_errors=True)
    if rc == 0:
        print("RENAMECOV CONTROL OK")
    return rc


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    g = ap.add_mutually_exclusive_group(required=True)
    g.add_argument("--all", action="store_true", help="scan the real tree")
    g.add_argument("--self-test", action="store_true", help="planted controls")
    a = ap.parse_args()
    return selftest() if a.self_test else report(*real())


if __name__ == "__main__":
    sys.exit(main())
