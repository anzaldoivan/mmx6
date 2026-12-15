#!/usr/bin/env python3
"""residue.py -- the strategy-reset residue table and its layout-pilot sample (host, stdlib; 3.3b T30).

  residue.py --body-sha          (container)
      -> build/us/residue/body_sha.tsv: one `<prog> <vram> <sha1>` row per build/us/corpus/functions.jsonl row,
         sha1 = census.dup_key of the row's masked words (census.read_words; the same key census.py --all writes);
         a `#` comment line first. stdout `RESIDUE BODY-SHA <n> rows`.
  residue.py --build [--fresh P]
      -> docs/ops/strategy-reset/RESIDUE.tsv: `#` comment lines (commit, inputs, rule, `proven data left out: <n>`),
         then the header line and one row per union row, sorted (prog, vram). stdout `RESIDUE status <s> <n> ...`,
         `RESIDUE next_route <route> <n> ...`, `RESIDUE BUILT <r> rows`.
  residue.py --sample [--fresh P]
      -> docs/ops/strategy-reset/layout-pilot.sample.tsv: `#` comment lines (seed, per-stratum n, rule), header line,
         then the 45 pilot rows, 30 control rows and the known-failure rows. stdout `RESIDUE strata <s> <n> ...`,
         `RESIDUE SAMPLE <m> rows`.
  residue.py --check [--fresh P]
      -> rebuilds both files in memory; `RESIDUE CHECK OK <n> rows sample <m>` (rc 0) or the first differing line
         (rc 1), never writing.
  A missing build/us/residue/body_sha.tsv or build/us/corpus/functions.jsonl stops with `RESIDUE REFUSE missing
  <path>` and the container command that rebuilds it.

RESIDUE columns (tab, version = us):
  prog vram function  from the ledger row (`main` or `rock_*`, `0x%08X`, the function name).
  extent              words: the ledger closeness denominator `m/n`, else the corpus row's `words`.
  prior_blocker       ledger column 7 at commit bbbd929db; `-` for a row only in HEAD.
  fresh_cause         `<cause>; <detail>` from the --fresh refusecause tsv (default docs/ops/strategy-reset/
                      refusecause.fresh.tsv: the pilot programs after a fresh fleet; format `prog vram func key code
                      cause detail`); `-` when the pv is absent or the file is missing. Strata and next_route use the
                      prior cause, campaign/refusecause.after.tsv, so the sample does not move with fresh causes.
  donor               `x4:<donor_symbol>` (docs/ops/strategy-reset/x4-candidates.tsv by x6_func, campaign/priorart.tsv
                      x4 field's function) and `x5:<c|asm>:<unit>:<vram>:<name>` (priorart x5 entries), `;`-joined, x4 then x5 c then asm, first 3 and `+<n>` more;
                      `-` when none.
  exemplar fanout     from config/us/dedup_registry.txt (`<key> <exemplar> <shared path> <member> <state> <reason>`):
                      for a `dup:<key>` class the key's exemplar and line count; else for a `member-of:<pv>` blocker
                      the target and the target key's line count; else `-` and 0.
  port_tier           1 main rock_00 rock_02; 2 rock_18 rock_12 rock_46; else 3.
  next_route          member-of -> pin-pass+key-run; cause declaration -> decl-class; cause stale|path|address|reloc|
                      rodata -> recipe:<cause>; cause norow|body or plumbing:refused -> draft; jtbl-uncarved ->
                      carve-jtbl; plateau|wall|undrawn|routed -> 3.4:<kind>; any other plumbing/opt-mismatch -> draft.
  gate                V2 on every open row (`-` otherwise).
  status              open (in the HEAD ledger), banked (gone from HEAD, its function is C in src/: no INCLUDE_ASM
                      line and the name appears in src/**/*.c), gone (gone, still under INCLUDE_ASM); rows proven data
                      (gone, no INCLUDE_ASM and no src name) are left out and counted in the header.
  body_sha1           build/us/residue/body_sha.tsv; `-` when absent for the pv.

Draw rule (--sample): population = RESIDUE open rows not in waves/W316/targets.tsv or waves/W317/targets.tsv and not
one of the known-failure pvs. Order within a stratum by sha1("<seed>|<prog>|<vram>") ascending with seed
T30-2026-11-29; a row counts only in the first stratum it fits, in this order: untested 5 (docs/ops/
layout-test.untested.tsv pvs, SLUS_013.95 mapped to main), declaration 5 (cause declaration), plumbing:R2 9,
plumbing:R5 8, plumbing:R4 all (<=5), plumbing:refused all, jtbl-uncarved 4, member-of 5 (the first 3 exemplars by
the same order, then their members by order), donor 4 (donor != `-`); fill to exactly 45 from the rest of FILL
(declaration, plumbing:R2, plumbing:R5, member-of, jtbl-uncarved, donor).
Controls (10 each) are corpus c/c-empty rows: control-sibling (its src/<prog>/<tu>.c unit holds >= 5 C rows),
control-rodata (a function in docs/ops/strategy-reset/control-rodata.owners.tsv when that file is present -- the C
functions that own a carved `rodata` row in config/us/carve.<prog>.txt, so the plant's uncarve_rodata has a row to
drop; else any function of a unit with a jtbl|rodata row -- at most one per program; the twin pvs are reserved, so
a rodata redraw cannot move a twin), control-twin (a gated non-exemplar registry member, candidate_c its shared
path); first-fit in that order, same seeded order.
Known rows (stratum known) are added after the 45+30: carve-red rock_04 0x800EBAA0, rock_22 0x800F5C00, rock_39
0x800FEDAC; neg-reloc (the first twin control); decl-clash (the first sibling control); foreign-data (the first open
row whose fresh detail says foreign-rodata, else `-` fields, arm_note none-found). candidate_c: an untested row's
draft path, else the latest journal record's `draft` when that file exists, else a registry member's key shared body (dedup_registry col 3), else for member-of the exemplar's latest
journal draft when it exists, else `m2c`; controls use their current src path. candidate_kind: draft | journal |
shared | exemplar | m2c | src.
"""
import argparse
import hashlib
import json
import os
import re
import subprocess
import sys
from collections import Counter

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
import census  # noqa: E402  (read_words, dup_key)
import ledger  # noqa: E402  (journal_of, src_lines, pvkey, key)
from paths import BUILD, CONFIG_V  # noqa: E402  (the version axis)

OLD = "bbbd929db"
LEDGER = "campaign/ledger.tsv"
PRIOR = "campaign/refusecause.after.tsv"  # prior causes: strata, next_route
FRESH = "docs/ops/strategy-reset/refusecause.fresh.tsv"  # fresh refusecause rows of the pilot programs (fresh_cause)
JOURNAL = "campaign/journal.jsonl"
JOURNAL_SCAFFOLD = "campaign/scaffold/journal.jsonl"
SCAFFOLD = "campaign/scaffold/scaffold.jsonl"
REGISTRY = CONFIG_V + "/dedup_registry.txt"
PRIORART = "campaign/priorart.tsv"
X4CAND = "docs/ops/strategy-reset/x4-candidates.tsv"
UNTESTED = "docs/ops/layout-test.untested.tsv"
WAVES = ("waves/W316/targets.tsv", "waves/W317/targets.tsv")
CORPUS = f"{BUILD}/corpus/functions.jsonl"
BODY = f"{BUILD}/residue/body_sha.tsv"
OUT = "docs/ops/strategy-reset/RESIDUE.tsv"
SAMPLE = "docs/ops/strategy-reset/layout-pilot.sample.tsv"
OWNERS = "docs/ops/strategy-reset/control-rodata.owners.tsv"
SEED = "T30-2026-11-29"
COLS = ("version", "prog", "vram", "function", "extent", "prior_blocker", "fresh_cause", "donor", "exemplar",
        "fanout", "port_tier", "next_route", "gate", "status", "body_sha1")
SCOLS = ("id", "stratum", "prog", "vram", "function", "candidate_c", "candidate_kind", "arm_note")
# short strata fill to 45 from the rest of these, in this order (plumbing rows whose cause is declaration sit in
# the declaration stratum, so its rest is plumbing work too)
FILL = ("declaration", "plumbing:R2", "plumbing:R5", "member-of", "jtbl-uncarved", "donor")
PILOT = (("untested", 5), ("declaration", 5), ("plumbing:R2", 9), ("plumbing:R5", 8), ("plumbing:R4", None),
         ("plumbing:refused", None), ("jtbl-uncarved", 4), ("member-of", 5), ("donor", 4))
CONTROLS = (("control-sibling", 10), ("control-rodata", 10), ("control-twin", 10))
CARVE_RED = (("rock_04", "0x800EBAA0"), ("rock_22", "0x800F5C00"), ("rock_39", "0x800FEDAC"))
PV = re.compile(r"[A-Za-z0-9_.]+:0x[0-9A-F]{8}")
SCORE_RE = re.compile(r"(\d+)/(\d+)")
TIER1 = ("main", "rock_00", "rock_02")
TIER2 = ("rock_18", "rock_12", "rock_46")
RECIPE = ("stale", "path", "address", "reloc", "rodata")


class Refuse(Exception):
    pass


# ---- inputs ---------------------------------------------------------------------------------------------------------

def p(rel):
    return os.path.join(ROOT, rel)


def read_lines(path):
    """The file's lines, or None when it is missing."""
    try:
        with open(path, encoding="utf-8", errors="replace") as f:
            return f.read().splitlines()
    except OSError:
        return None


def seedkey(prog, vram):
    return hashlib.sha1(f"{SEED}|{prog}|{vram}".encode()).hexdigest()


def git_text(rel, ref=OLD):
    r = subprocess.run(["git", "show", f"{ref}:{rel}"], cwd=ROOT, capture_output=True, text=True)
    if r.returncode:
        raise Refuse(f"RESIDUE REFUSE git show {ref}:{rel} rc {r.returncode}: {r.stderr.strip()[:160]}")
    return r.stdout


def ledger_table(text):
    return [t for t in (x.split("\t") for x in text.splitlines() if x) if len(t) == 8]


def nonvendor(rows):
    return [t for t in rows if not t[3].startswith("vendor:") and ledger.stage(t[6]) != "vendor"]


def body_sha():
    lines = read_lines(p(BODY))
    if lines is None:
        raise Refuse(f"RESIDUE REFUSE missing {BODY} (container: tools/docker/mx.sh run python3 "
                     "tools/mmx6/residue.py --body-sha, then copy it to a .run/ work dir and "
                     "tools/docker/mx.sh pull that path; mx.sh pull refuses build/)")
    return {(t[0], t[1]): t[2] for t in (x.split("\t") for x in lines if x and not x.startswith("#"))
            if len(t) == 3}


def corpus_rows():
    lines = read_lines(p(CORPUS))
    if lines is None:
        raise Refuse(f"RESIDUE REFUSE missing {CORPUS} (container: make fleet-quick, then copy it to a .run/ "
                     "work dir and tools/docker/mx.sh pull that path; mx.sh pull refuses build/)")
    return [json.loads(x) for x in lines if x.strip()]


def rodata_owners():
    """[(pv, func, tu)] of control-rodata.owners.tsv -- the C functions that own a carved rodata row (so the control
    plant's uncarve_rodata has a row to drop), or None when the file is missing."""
    lines = read_lines(p(OWNERS))
    if lines is None:
        return None
    out = []
    for x in lines:
        if not x.strip() or x.startswith("#"):
            continue
        if x.split("\t")[0] == "prog":
            continue
        t = x.split("\t")
        if len(t) != 5:
            raise Refuse(f"RESIDUE REFUSE bad row in {OWNERS}: {x[:120]}")
        if not re.fullmatch(r"0x[0-9A-F]{8}", t[1]):
            raise Refuse(f"RESIDUE REFUSE bad vram in {OWNERS}: {x[:120]}")
        out.append((ledger.key(t[0], t[1]), t[2], t[3]))
    return out


def registry():
    """({key: [row]}, {key: n}, {pv: key}) from config/us/dedup_registry.txt."""
    reg, count, member = {}, {}, {}
    for x in read_lines(p(REGISTRY)) or []:
        if not x.strip() or x.startswith("#"):
            continue
        t = x.split(None, 5)
        if len(t) < 5:
            continue
        reg.setdefault(t[0], []).append(t)
        count[t[0]] = count.get(t[0], 0) + 1
        member.setdefault(t[3], t[0])
        member.setdefault(t[1], t[0])
    return reg, count, member


def priorart():
    """{pv: [donor item]} from campaign/priorart.tsv."""
    out = {}
    for x in read_lines(p(PRIORART)) or []:
        if not x.strip() or x.startswith("#"):
            continue
        t = x.split("\t")
        if len(t) != 8:
            continue
        items = ["x4:" + t[5].rsplit(":", 1)[-1]] if t[5] != "-" else []
        if t[4] != "-":
            items += ["x5:" + e for e in t[4].split(";") if e]
        out[ledger.key(t[0], t[1])] = items
    return out


def x4_candidates():
    """{x6_func: [donor_symbol]} from docs/ops/strategy-reset/x4-candidates.tsv."""
    out = {}
    for x in read_lines(p(X4CAND)) or []:
        if not x.strip() or x.startswith("#"):
            continue
        t = x.split("\t")
        if len(t) >= 4 and t[0].startswith("src/"):
            out.setdefault(t[1], []).append(t[3])
    return out


def donor_of(row, x4, pa):
    items = []
    for d in sorted(set(x4.get(row["function"], ()))):
        items.append("x4:" + d)
    for it in pa.get((row["prog"], row["vram"]), ()):
        if it not in items:
            items.append(it)
    if not items:
        return "-"
    # c leads first, then the first 3 items and a count: priorart holds every x5 twin, some rows carry hundreds
    items.sort(key=lambda it: (not it.startswith("x4:"), not it.startswith("x5:c") and not it.startswith("c:")))
    head = ";".join(items[:3])
    return head if len(items) <= 3 else f"{head};+{len(items) - 3}"


def fresh_causes(path):
    """{pv: (cause, detail, `<cause>; <detail>`)} from a refusecause tsv (`prog vram func key code cause detail`)."""
    out = {}
    for x in read_lines(path) or []:
        t = x.split("\t")
        if len(t) == 7:
            detail = t[6]
            out[ledger.key(t[0], t[1])] = (t[5], detail, t[5] if detail in ("", "-") else f"{t[5]}; {detail}")
    return out


def untested():
    """{pv: draft path} from docs/ops/layout-test.untested.tsv (SLUS_013.95 mapped to main)."""
    out = {}
    for x in read_lines(p(UNTESTED)) or []:
        t = x.split("\t")
        if len(t) >= 4 and PV.fullmatch(t[0]):
            out[ledger.pvkey(t[0])] = t[3]
    return out


def waves():
    out = set()
    for rel in WAVES:
        for x in read_lines(p(rel)) or []:
            t = x.split("\t")
            if len(t) >= 2 and re.fullmatch(r"0x[0-9A-Fa-f]{8}", t[1]):
                out.add(ledger.pvkey(t[0] + ":" + t[1]))
    return out


def carve_units():
    """{prog: {tu}} of the units a jtbl or rodata row of config/us/carve.<prog>.txt names."""
    out = {}
    d = p(CONFIG_V)
    for name in sorted(os.listdir(d)) if os.path.isdir(d) else []:
        if not (name.startswith("carve.") and name.endswith(".txt")):
            continue
        tus = set()
        for x in read_lines(os.path.join(d, name)) or []:
            t = x.split()
            if t and t[0] == "jtbl" and len(t) >= 3:
                tus.add(t[2])
            elif t and t[0] == "rodata" and len(t) >= 4:
                tus.add(t[3])
        out[name[len("carve."):-len(".txt")]] = tus
    return out


def scaffold():
    out = {}
    for x in read_lines(p(SCAFFOLD)) or []:
        if x.strip():
            r = json.loads(x)
            out[ledger.pvkey(r["pv"])] = r
    return out


def journal_last():
    return ledger.journal_of({"journal_scaffold": p(JOURNAL_SCAFFOLD), "journal": p(JOURNAL), "root": ROOT}, {})[1]


def src_tokens():
    """Every identifier of src/**/*.c (the banked-vs-data test on the host, where asm/ is absent)."""
    out = set()
    for d, ds, fs in os.walk(p("src")):
        ds.sort()
        for f in sorted(fs):
            if f.endswith(".c"):
                with open(os.path.join(d, f), errors="replace") as h:
                    out.update(re.findall(r"[A-Za-z_]\w*", h.read()))
    return out


# ---- rules -----------------------------------------------------------------------------------------------------------

def port_tier(prog):
    return 1 if prog in TIER1 else 2 if prog in TIER2 else 3


def next_route(blocker, cause):
    if blocker.startswith("member-of:"):
        return "pin-pass+key-run"
    if cause == "declaration":
        return "decl-class"
    if cause in RECIPE:
        return f"recipe:{cause}"
    if cause in ("norow", "body") or blocker == "plumbing:refused":
        return "draft"
    if blocker == "jtbl-uncarved":
        return "carve-jtbl"
    if blocker.startswith(("plateau:", "wall:", "routed:")) or blocker == "undrawn":
        return f"3.4:{blocker.split(':', 1)[0]}"
    if blocker.startswith("plumbing:") or blocker == "opt-mismatch":
        return "draft"
    return "-"


def build_rows(fresh_path=FRESH):
    """(rows, proven-data-left-out) -- the union table, sorted (prog, vram)."""
    body = body_sha()
    corpus = {ledger.key(r["prog"], r["vram"]): r for r in corpus_rows()}
    old = {(t[0], t[1]): t for t in nonvendor(ledger_table(git_text(LEDGER)))}
    head = {(t[0], t[1]): t for t in nonvendor(ledger_table(git_text(LEDGER, "HEAD")))}
    reg, reg_n, reg_member = registry()
    pa, x4 = priorart(), x4_candidates()
    prior_c = fresh_causes(PRIOR)
    fresh = fresh_causes(fresh_path) if os.path.isfile(p(fresh_path)) else {}
    scaf, last = scaffold(), journal_last()
    inc = {(prog, name) for prog, name, _, _ in ledger.src_lines(ROOT)}
    toks = None
    union = dict(old)
    union.update({k: v for k, v in head.items() if k not in union})
    rows, left = [], 0
    for pv, t in union.items():
        prog, vram = pv
        o, h = old.get(pv), head.get(pv)
        func = t[2]
        if pv in head:
            status = "open"
        elif (prog, func) in inc:
            status = "gone"
        else:
            if toks is None:
                toks = src_tokens()
            if func in toks:
                status = "banked"
            else:
                left += 1  # proven data: the function is not C in src and holds no INCLUDE_ASM
                continue
        m = SCORE_RE.fullmatch(t[4])
        if not m and h is not None:
            m = SCORE_RE.fullmatch(h[4])
        extent = int(m.group(2)) if m else (corpus.get(pv) or {}).get("words")
        if extent is None:
            extent = (scaf.get(pv) or {}).get("n", (last.get(pv) or {}).get("words"))
        cause, detail, _ = prior_c.get(pv, ("-", "", "-"))
        fresh_s = fresh.get(pv, ("-", "", "-"))[2]
        prior = ledger.stage(o[6]) if o else "-"
        cls = t[3]
        exemplar, fanout = "-", 0
        if cls.startswith("dup:") and cls[4:] in reg:
            exemplar, fanout = reg[cls[4:]][0][1], reg_n[cls[4:]]
        elif prior.startswith("member-of:"):
            exemplar = prior[len("member-of:"):]
            fanout = reg_n.get(reg_member.get(exemplar), 0)
        row = dict(version="us", prog=prog, vram=vram, function=func,
                   extent="-" if extent is None else str(extent), prior_blocker=prior, fresh_cause=fresh_s,
                   donor="-", exemplar=exemplar, fanout=fanout, port_tier=port_tier(prog),
                   next_route=next_route(prior, cause), gate="V2" if status == "open" else "-", status=status,
                   body_sha1=body.get(pv, "-"), cause=cause, detail=detail, seed=seedkey(prog, vram))
        row["donor"] = donor_of(row, x4, pa)
        rows.append(row)
    rows.sort(key=lambda r: (r["prog"], int(r["vram"], 16)))
    return rows, left


# ---- sample ----------------------------------------------------------------------------------------------------------

def candidate_of(row, unt, last):
    """(candidate_c, candidate_kind) of a residue row."""
    pv = (row["prog"], row["vram"])
    if pv in unt:
        return unt[pv], "draft"
    rec = last.get(pv)
    if rec and rec.get("draft") not in (None, "-") and os.path.isfile(p(rec["draft"])):
        return rec["draft"], "journal"
    reg, _, member = registry()
    key = member.get(f"{row['prog']}:{row['vram']}")
    if key:  # a registry member: the key's shared body is the C its live run gates (propagate.py)
        path = reg[key][0][2]
        if os.path.isfile(p(path)):
            return path, "shared"
    b = row["prior_blocker"]
    if b.startswith("member-of:"):
        er = last.get(ledger.pvkey(b[len("member-of:"):]))
        if er and er.get("draft") not in (None, "-") and os.path.isfile(p(er["draft"])):
            return er["draft"], "exemplar"
    return "m2c", "m2c"


def stratum_of(row, unt):
    pv = (row["prog"], row["vram"])
    if pv in unt:
        return "untested"
    b = row["prior_blocker"]
    if row["cause"] == "declaration":
        return "declaration"
    for name in ("plumbing:R2", "plumbing:R5", "plumbing:R4", "plumbing:refused"):
        if b == name:
            return name
    if b == "jtbl-uncarved":
        return "jtbl-uncarved"
    if b.startswith("member-of:"):
        return "member-of"
    if row["donor"] != "-":
        return "donor"
    return None


def member_order(rows):
    ex = {}
    for r in rows:
        ex.setdefault(r["prior_blocker"][len("member-of:"):], []).append(r)
    rank = {t: i for i, t in enumerate(sorted(ex, key=lambda t: seedkey(*t.rsplit(":", 1))))}
    return sorted(rows, key=lambda r: (rank[r["prior_blocker"][len("member-of:"):]], r["seed"]))


def controls(corpus, reg):
    """[{stratum, prog, vram, function, candidate_c, candidate_kind}]: 10 per control stratum, first-fit."""
    crows = [r for r in corpus if r["state"] in ("c", "c-empty")]
    cnt = Counter((r["prog"], r["tu"]) for r in crows)
    bypv = {ledger.key(r["prog"], r["vram"]): r for r in crows}
    carve = carve_units()
    sib = [(ledger.key(r["prog"], r["vram"]), r["name"], f"src/{r['prog']}/{r['tu']}.c") for r in crows
           if cnt[(r["prog"], r["tu"])] >= 5 and os.path.isfile(p(f"src/{r['prog']}/{r['tu']}.c"))]
    own = rodata_owners()
    twin = []
    for t in (x for rows in reg.values() for x in rows):
        if t[4] == "gated" and t[3] != t[1] and ledger.pvkey(t[3]) in bypv:
            pv = ledger.pvkey(t[3])
            twin.append((pv, bypv[pv]["name"], t[2]))
    if own is not None:  # the plant can uncarve these: each owns a carved rodata row at HEAD
        twin_pv = {pv for pv, _, _ in twin}  # a twin is a gated registry member: the redraw must not move the twin rows
        rod = [(pv, func, f"src/{pv[0]}/{tu}.c") for pv, func, tu in own if pv not in twin_pv]
    else:
        rod = [(ledger.key(r["prog"], r["vram"]), r["name"], f"src/{r['prog']}/{r['tu']}.c") for r in crows
               if r["tu"] in carve.get(r["prog"], ())]
    out, used = [], set()
    for name, pool in (("control-sibling", sib), ("control-rodata", rod), ("control-twin", twin)):
        progs, picked = set(), 0
        for pv, func, cand in sorted(pool, key=lambda x: seedkey(*x[0])):
            if picked == 10:
                break
            if pv in used or (name == "control-rodata" and pv[0] in progs):
                continue
            used.add(pv)
            progs.add(pv[0])
            picked += 1
            out.append(dict(stratum=name, prog=pv[0], vram=pv[1], function=func, candidate_c=cand,
                            candidate_kind="src"))
    return out


def build_sample(rows):
    """(sample rows, per-stratum counts) -- 45 pilot + 30 controls + known rows."""
    corpus = corpus_rows()
    reg = registry()[0]
    unt, last, wav = untested(), journal_last(), waves()
    known_pv = {(p, v) for p, v in CARVE_RED}
    pop = [r for r in rows if r["status"] == "open" and (r["prog"], r["vram"]) not in wav
           and (r["prog"], r["vram"]) not in known_pv]
    by_stratum = {name: [] for name, _ in PILOT}
    for r in sorted(pop, key=lambda r: r["seed"]):
        s = stratum_of(r, unt)
        if s:
            by_stratum[s].append(r)
    counts = {name: 0 for name, _ in PILOT}
    picked = []
    for name, n in PILOT:
        rows_ = member_order(by_stratum[name]) if name == "member-of" else by_stratum[name]
        take = rows_ if n is None else rows_[:n]
        counts[name] = len(take)
        picked += [(name, r) for r in take]
    chosen = {(r["prog"], r["vram"]) for _, r in picked}
    for fill in FILL:
        rows_ = member_order(by_stratum[fill]) if fill == "member-of" else by_stratum[fill]
        for r in rows_:
            if len(picked) >= 45:
                break
            if (r["prog"], r["vram"]) not in chosen:
                chosen.add((r["prog"], r["vram"]))
                counts[fill] += 1
                picked.append((fill, r))
        if len(picked) >= 45:
            break
    sample = []
    for stratum, r in picked:
        cand, kind = candidate_of(r, unt, last)
        sample.append(dict(stratum=stratum, prog=r["prog"], vram=r["vram"], function=r["function"],
                           candidate_c=cand, candidate_kind=kind, arm_note="-"))
    ctrl = controls(corpus, reg)
    for c in ctrl:
        c.update(arm_note="-")
        sample.append(c)
    # known rows
    bypv = {(r["prog"], r["vram"]): r for r in rows}
    for i, (prog, vram) in enumerate(CARVE_RED, 1):
        r = bypv.get((prog, vram))
        if r:
            cand, kind = candidate_of(r, unt, last)
            func = r["function"]
        else:
            cand, kind, func = "m2c", "m2c", f"func_{int(vram, 16):08X}"
        sample.append(dict(id=f"carve-red-{i}", stratum="known", prog=prog, vram=vram, function=func,
                           candidate_c=cand, candidate_kind=kind, arm_note="carve-red; I must revert"))
    first = {}
    for c in ctrl:
        first.setdefault(c["stratum"], c)  # the first row picked for each control stratum
    for ident, stratum, note in (
            ("neg-reloc", "control-twin",
             "plant: change one relocated symbol to a neighbour with the same masked words; must not bank"),
            ("decl-clash", "control-sibling",
             "plant: conflicting prototype earlier in the unit; S must stop R2 or R3")):
        c = first.get(stratum)
        sample.append(dict(id=ident, stratum="known", prog=c["prog"] if c else "-", vram=c["vram"] if c else "-",
                           function=c["function"] if c else "-", candidate_c=c["candidate_c"] if c else "-",
                           candidate_kind=c["candidate_kind"] if c else "-", arm_note=note))
    fd = next((r for r in sorted(pop, key=lambda r: r["seed"]) if "foreign-rodata" in r["detail"]), None)
    if fd:
        cand, kind = candidate_of(fd, unt, last)
        sample.append(dict(id="foreign-data", stratum="known", prog=fd["prog"], vram=fd["vram"],
                           function=fd["function"], candidate_c=cand, candidate_kind=kind,
                           arm_note="foreign-rodata; must not bank"))
    else:
        sample.append(dict(id="foreign-data", stratum="known", prog="-", vram="-", function="-", candidate_c="-",
                           candidate_kind="-", arm_note="none-found"))
    for i, r in enumerate(sample):
        if r["stratum"] in dict(PILOT) or r["stratum"] == "untested":
            r["id"] = f"p{i + 1:02d}"
    ci = 0
    for r in sample:
        if "id" not in r:
            ci += 1
            r["id"] = f"c{ci:02d}"
    counts.update({c["stratum"]: sum(1 for x in ctrl if x["stratum"] == c["stratum"]) for c in ctrl})
    counts["known"] = sum(1 for r in sample if r["stratum"] == "known")
    return sample, counts


# ---- render ----------------------------------------------------------------------------------------------------------

def render_rows(rows, left):
    out = [
        f"# {OUT} -- generated by tools/mmx6/residue.py --build; do not edit",
        f"# commit {OLD} (campaign/ledger.tsv read via git show) union HEAD campaign/ledger.tsv, non-vendor rows",
        "# inputs: campaign/ledger.tsv@" + OLD + ", campaign/ledger.tsv@HEAD, campaign/journal.jsonl, "
        "campaign/scaffold/journal.jsonl, campaign/scaffold/scaffold.jsonl, campaign/refusecause.after.tsv, "
        "config/us/dedup_registry.txt, campaign/priorart.tsv, docs/ops/strategy-reset/x4-candidates.tsv, "
        f"{BODY}, {CORPUS}",
        "# rule: key version+prog+vram+body_sha1, one row each, sorted (prog, vram); gate V2 on every open row",
        f"# proven data left out: {left}",
        "\t".join(COLS),
    ]
    out += ["\t".join(str(r[c]) for c in COLS) for r in rows]
    return "\n".join(out) + "\n"


def render_sample(sample, counts):
    pilot = " ".join(f"{n} {counts.get(n, 0)}" for n, _ in PILOT)
    ctrl = " ".join(f"{n} {counts.get(n, 0)}" for n, _ in CONTROLS)
    out = [
        f"# {SAMPLE} -- generated by tools/mmx6/residue.py --sample; do not edit",
        f"# seed {SEED}: order sha1(\"{SEED}|<prog>|<vram>\") ascending, first stratum a row fits, fill to 45 "
        "from the rest of " + ", ".join(FILL),
        f"# strata {pilot}",
        f"# controls {ctrl} known {counts.get('known', 0)}",
        "# rule: pilot rows = open RESIDUE rows off waves/W316, W317; controls = corpus c/c-empty rows "
        "(sibling unit >=5 C, or a function owning a carved rodata row per control-rodata.owners.tsv, "
        "at most one per program, or a gated registry member); known rows are added after",
        "\t".join(SCOLS),
    ]
    out += ["\t".join(str(r[c]) for c in SCOLS) for r in sample]
    return "\n".join(out) + "\n"


# ---- modes -----------------------------------------------------------------------------------------------------------

def say_counts(rows):
    st = Counter(r["status"] for r in rows)
    print("RESIDUE status " + " ".join(f"{k} {st[k]}" for k in sorted(st)))
    nr = Counter(r["next_route"] for r in rows)
    print("RESIDUE next_route " + " ".join(f"{k} {nr[k]}" for k in sorted(nr)))


def write(path, text):
    os.makedirs(os.path.dirname(path) or ".", exist_ok=True)
    with open(path, "w") as f:
        f.write(text)


def cmd_body_sha():
    rows = corpus_rows()
    wm = census.read_words(rows)
    out = sorted(((r["prog"], r["vram"], census.dup_key(w, m)) for r, (w, m) in zip(rows, wm)),
                 key=lambda x: (x[0], int(x[1], 16)))
    write(p(BODY), "# tools/mmx6/residue.py --body-sha: census.dup_key of the masked words; prog vram sha1\n"
          + "".join(f"{a}\t{b}\t{c}\n" for a, b, c in out))
    print(f"RESIDUE BODY-SHA {len(out)} rows -> {BODY}")
    return 0


def cmd_build(fresh):
    rows, left = build_rows(fresh)
    write(p(OUT), render_rows(rows, left))
    say_counts(rows)
    print(f"RESIDUE BUILT {len(rows)} rows (proven data left out {left})")
    return 0


def cmd_sample(fresh):
    rows, _ = build_rows(fresh)
    sample, counts = build_sample(rows)
    write(p(SAMPLE), render_sample(sample, counts))
    print("RESIDUE strata " + " ".join(f"{k} {v}" for k, v in counts.items()))
    print(f"RESIDUE SAMPLE {len(sample)} rows")
    return 0


def first_diff(path, want):
    have = read_lines(path)
    if have is None:
        return f"RESIDUE CHECK DIFF {path}: missing"
    for i in range(max(len(have), len(want))):
        a = have[i] if i < len(have) else "<eof>"
        b = want[i] if i < len(want) else "<eof>"
        if a != b:
            return f"RESIDUE CHECK DIFF {path}:{i + 1}\n expected: {b}\n actual:   {a}"
    return None


def cmd_check(fresh):
    rows, left = build_rows(fresh)
    sample, counts = build_sample(rows)
    for path, text in ((OUT, render_rows(rows, left)), (SAMPLE, render_sample(sample, counts))):
        d = first_diff(path, text.splitlines())
        if d:
            print(d)
            return 1
    print(f"RESIDUE CHECK OK {len(rows)} rows sample {len(sample)}")
    return 0


def main(argv=None):
    ap = argparse.ArgumentParser(formatter_class=argparse.RawDescriptionHelpFormatter, description=__doc__)
    ap.add_argument("--build", action="store_true", help="write RESIDUE.tsv")
    ap.add_argument("--sample", action="store_true", help="write layout-pilot.sample.tsv")
    ap.add_argument("--check", action="store_true", help="rebuild both in memory and compare the files")
    ap.add_argument("--body-sha", action="store_true", dest="body", help="write body_sha.tsv (container)")
    ap.add_argument("--fresh", default=FRESH, metavar="TSV",
                    help=f"refusecause tsv (`prog vram func key code cause detail`); default {FRESH}")
    a = ap.parse_args(argv)
    try:
        if a.body:
            return cmd_body_sha()
        if a.build:
            return cmd_build(a.fresh)
        if a.sample:
            return cmd_sample(a.fresh)
        if a.check:
            return cmd_check(a.fresh)
    except Refuse as e:
        print(e)
        return 1
    ap.error("one of --build, --sample, --check, --body-sha is required")


if __name__ == "__main__":
    sys.exit(main())
