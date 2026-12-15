#!/usr/bin/env python3
"""thshard.py -- split the tools-health-full propagate dry-run into shards that fit a CI job (container, stdlib).

  <keys> | thshard.py count                 -> number of propagate shards n (shards 1..n; shard 0 is the other rungs)
  <keys> | thshard.py keys K                -> shard K's keys, one per line, in stdin order
  <keys> | thshard.py check [--rungs "<shard 0 rungs>" --serial "<TH_SERIAL>"]
                                            -> per shard `SHARD k keys n first..last est Ns`, per shard 0 part
                                               `SHARD 0 PART p rungs n est Ns (par Xs ser Ys)`, then
                                               `SHARDS CHECK OK <n> shards` rc 0, else `SHARDS CHECK FAIL <why>` rc 1
  thshard.py fresh OUT... -- IN...          -> rc 0 iff every OUT exists and none is older than the newest IN (and
                                               there is an IN), else `THSHARD STALE <why>` naming the rebuild, rc 2
  thshard.py --self-test                    -> planted shard lists (gap, overlap, over budget), planted shard 0 parts
                                               (over budget, gap, unknown rung, wrong mode) and stale outputs must fail
  [--registry config/us/dedup_registry.txt] [--parts config/thshard0.tsv]

<keys> is $(PROPAGATE_KEYS_CMD) (mk/tools-health.mk): sorted registry keys. Cost model (refit 3.0 T6 on the timed
shard 1 after T4's red-R5 bisect, `.run/3.0/logs/t6-shard1.log`: 387 keys, wall 1662 s vs 7644 s estimated by the
2.7 T4 constants): per (key, prog), prog = the col2 and col4 program prefixes of the key's rows (NF >= 5, col6 !=
family). Each rate is the measured rate +20%, rounded up. main: 20 s per unit (its 101-unit group, 19
re-isolated, took 1622 s = 16.1 s/unit). Other programs: 17 s per unit, 36 s when the key has a refused row there
(least-squares over shard 1's 48 rock groups, 374 units: 14.1 s grouped, 29.5 s isolated). Shard est = 300 +
max(max_P chain_P, sum_P chain_P / 8) (8 workers; one program's group runs serially in one worker). Shards are
greedy contiguous slices of the stdin order, closed before a key would push est over SPLIT_AT (15% headroom under
BUDGET) or the SLUS units over SLUS_MAX: per-unit cost grows with group size (cookbook C0414), so the SLUS rate is
never extrapolated past the group size it was measured on.

Refit 3.2 T11 (budget 50 min per step, developer): the flat SLUS rate hid where the cost is. T1's 11 shards (stamp
4c3539f89463, `.run/3.2/logs/t1-shard<k>.log`) ran 59-3434 s at an equal 2320 s estimate; shard 2 ran 3434 s and
3156 s on rerun (7 R5 rounds, 40 cross-key bisects, cookbook C0422), and key count does not predict cost. So the SLUS
rate is now per key range: SLUS_CAL holds each T1 shard's first key, grouped wall and SLUS units, and a key costs
its range's wall / units (sorted-key bisect, so a new key takes its neighbours' rate). Shard est = 300 + wall for an
unsplit T1 shard (BASE 300 s covers the 1-3 min step overhead measured). SPLIT_AT 2500 keeps ~17% headroom under
the 3000 s budget: 12 shards, max est 2499 s (2550 re-flows into 11 shards packed near the budget).

Refit 3.3b T35: one range ran over budget on every run (580d..70dc: 3872 s and 3806 s at T8, 4175 s at T13,
est 2169 s; 9 main R5 bisect rounds each time, cookbook C0422). It gets its own SLUS_CAL point at its measured
rate, so the greedy split cuts it in two; the T1 point it covered moves to the next shard's first key.

Refit 3.4 T3: same move for 7678..8b39 (3095 s at 3.4 T2, est 2486 s); 580d..662f ran 2160 s there (kept).

Shard 0 parts (3.4 T21; was the constant SHARD0_EST 2463, while W323's shard 0 ran 3008 s): config/thshard0.tsv
lists each part's rungs (`part rung mode wall_s source`), the walls measured TH-WALLs. A part runs as th-par runs it:
its par rungs at once on WORKERS jobs, then its ser rungs one at a time, so est = max(max par, sum par / WORKERS) +
sum ser. With --rungs/--serial (mk passes TOOLS_HEALTH_SHARD0_RUNGS and TH_SERIAL) every shard 0 rung is in a part,
no part names another rung, and each rung's mode is its TH_SERIAL membership; without them that is not checked and
check says so. `fresh` guards the key shards: corpus and census run once per recheck (`make th-corpus th-census`),
not in every key shard, and a key shard refuses outputs older than the linked build.
"""
import bisect
import os
import sys

from paths import CONFIG_V  # the version axis (3.3 T37)

BUDGET = 3000  # s per shard: 50 min per step (3.2 T11); was 9000 (3 h cap)
BASE = 300  # s, fixed cost per shard (corpus, census, worker trees)
SPLIT_AT = 2500  # s, greedy split threshold: ~17% headroom under BUDGET; was 7650
UNIT = 17  # s per (key, prog), grouped, non-SLUS; was 20 (2.7 T4 fit 16.4 +20%)
UNIT_REFUSED = 36  # s per (key, prog) with a refused row, non-SLUS; was 28 (2.7 T4 fit 22.6 +20%)
# main rate per key range (3.2 T11): (first key prefix, grouped wall s, SLUS units) of T1's shards 1..11;
# replaces UNIT_SLUS = 20 (one rate for every key; was 72 pre-bisect). Shard 2's wall is the larger of its two runs.
SLUS_CAL = (
    ("00006b8a5815", 1975, 100),
    ("1a993fe21b1b", 3434, 101),
    ("352cf890412f", 2197, 101),
    ("506fd071bf40", 1782, 101),
    # 3.3b T35: 580d..70dc (shard 5 of 12) ran 3872/3806 s (T8) and 4175 s (T13) vs est 2169 s: main R5 bisect,
    # 9 rounds (cookbook C0422, C0555); its own rate = T13 wall - BASE over its 101 SLUS units. 6ae6 range starts after.
    ("580d01c0221a", 3875, 101),
    ("7107c192b144", 2087, 100),  # was ("6ae6ba2676fb", 2087, 100)
    # 3.4 T3: 7678..8b39 (shard 7 of 12) ran 3095 s at T2 vs est 2486 s; its own rate = wall - BASE over its 94 SLUS
    # units. The 8151 point it covered moves to the next shard's first key.
    ("767854057419", 2795, 94),
    ("8b3cabf90d61", 2634, 100),  # was ("815174a61947", 2634, 100)
    ("95cf5435ad21", 2183, 101),
    ("b31bd5bef82a", 2002, 100),
    ("ce7bdf7311dd", 2259, 101),
    ("eb3a6db008dc", 2428, 100),
    ("fffe1e9b0361", 59, 1),
)
SLUS_MAX = 101  # SLUS units per shard at most: the calibrated group size (3.0 T6 shard 1)
WORKERS = 8  # container nproc
PARTS = "config/thshard0.tsv"  # shard 0 parts (3.4 T21); replaces SHARD0_EST = 2463 (measured 3.4 T2; W323 ran 3008 s)
REBUILD = "make th-corpus th-census"  # the once-per-recheck step a key shard's `fresh` guard names


def prog_of(ref):
    return ref.split(":", 1)[0]


def slus_rate(key, cal=SLUS_CAL):
    """s per SLUS unit for key: the rate of the calibrated range it sorts into (keys before the first take range 1)."""
    i = max(0, bisect.bisect_right([c[0] for c in cal], key[: len(cal[0][0])]) - 1)
    return cal[i][1] / cal[i][2]


def rate(key, prog, refused):
    if prog == "main":
        return slus_rate(key)
    return UNIT_REFUSED if (key, prog) in refused else UNIT


def load_weights(lines):
    """key -> {prog: seconds} from registry lines."""
    progs, refused = {}, set()
    for line in lines:
        if line.startswith("#"):
            continue
        f = line.split()
        if len(f) < 5 or (len(f) >= 6 and f[5] == "family"):
            continue
        key = f[0]
        ps = progs.setdefault(key, set())
        ps.add(prog_of(f[1]))
        ps.add(prog_of(f[3]))
        if f[4] == "refused":
            refused.add((key, prog_of(f[3])))
    return {k: {p: rate(k, p, refused) for p in sorted(ps)} for k, ps in progs.items()}


def estimate(keys, weights):
    chain = {}
    for k in keys:
        for p, s in weights.get(k, {}).items():
            chain[p] = chain.get(p, 0) + s
    if not chain:
        return BASE
    return BASE + max(max(chain.values()), sum(chain.values()) / WORKERS)


def slus_units(keys, weights):
    return sum(1 for k in keys if "main" in weights.get(k, {}))


def split(keys, weights):
    shards, cur = [], []
    for k in keys:
        if cur and (estimate(cur + [k], weights) > SPLIT_AT or slus_units(cur + [k], weights) > SLUS_MAX):
            shards.append(cur)
            cur = []
        cur.append(k)
    if cur:
        shards.append(cur)
    return shards


def load_parts(lines):
    """[(part, rung, mode, wall_s)] from config/thshard0.tsv lines (comments and the header row skipped)."""
    rows = []
    for line in lines:
        f = line.rstrip("\n").split("\t")
        if line.startswith("#") or not line.strip() or f[0] == "part":
            continue
        rows.append((int(f[0]), f[1], f[2], float(f[3])))
    return rows


def part_estimate(rows):
    """(est, par term, ser sum) of one part's rows, as th-par runs them."""
    par = [w for _, _, m, w in rows if m == "par"]
    ser = sum(w for _, _, m, w in rows if m == "ser")
    pt = max(max(par), sum(par) / WORKERS) if par else 0
    return pt + ser, pt, ser


def check_parts(rows, rungs=None, serial=None):
    """Return (lines, failure or None) for shard 0's parts."""
    out = []
    if not rows:
        return out, "shard 0 has no parts"
    for _, r, m, _ in rows:
        if m not in ("par", "ser"):
            return out, "shard 0 rung %s mode %s (par or ser)" % (r, m)
    parts = sorted({p for p, _, _, _ in rows})
    for p in parts:
        mine = [x for x in rows if x[0] == p]
        names = [x[1] for x in mine]
        if len(set(names)) != len(names):
            return out, "shard 0 part %d names a rung twice" % p
        est, pt, ser = part_estimate(mine)
        out.append("SHARD 0 PART %d rungs %d est %ds (par %ds ser %ds)" % (p, len(mine), est, pt, ser))
        if est > BUDGET:
            return out, "shard 0 part %d est %ds over budget %ds" % (p, est, BUDGET)
    if parts != list(range(1, len(parts) + 1)):
        return out, "shard 0 parts %s not numbered 1..%d" % (parts, len(parts))
    if rungs is None:
        out.append("SHARD 0 rungs unchecked (no --rungs)")
        return out, None
    named = {r for _, r, _, _ in rows}
    if set(rungs) - named:
        return out, "shard 0 rung(s) in no part: %s" % " ".join(sorted(set(rungs) - named))
    if named - set(rungs):
        return out, "shard 0 part names a rung shard 0 does not run: %s" % " ".join(sorted(named - set(rungs)))
    for _, r, m, _ in rows:
        if (m == "ser") != (r in set(serial or ())):
            return out, "shard 0 rung %s mode %s, TH_SERIAL says %s" % (r, m, "ser" if m == "par" else "par")
    out.append("SHARD 0 rungs %d in %d parts" % (len(set(rungs)), len(parts)))
    return out, None


def stale(outs, ins):
    """outs, ins: {path: mtime or None}. Return why the outputs cannot be used, or None."""
    have = {p: t for p, t in ins.items() if t is not None}
    if not have:
        return "no linked build output (%s)" % (" ".join(sorted(ins)) or "none given")
    newest = max(have, key=lambda p: (have[p], p))
    for p in sorted(outs):
        if outs[p] is None:
            return "%s missing" % p
        if outs[p] < have[newest]:
            return "%s older than %s" % (p, newest)
    return None


def fresh(argv):
    if "--" not in argv:
        print(__doc__, file=sys.stderr)
        return 2
    i = argv.index("--")
    mt = lambda p: os.stat(p).st_mtime if os.path.exists(p) else None  # noqa: E731
    why = stale({p: mt(p) for p in argv[:i]}, {p: mt(p) for p in argv[i + 1 :]})
    if why:
        print("THSHARD STALE %s; rebuild them: %s" % (why, REBUILD))
        return 2
    print("THSHARD FRESH %d outputs" % i)
    return 0


def check(keys, shards, weights):
    """Return (lines, failure or None)."""
    out = []
    flat = [k for s in shards for k in s]
    if len(set(flat)) != len(flat):
        return out, "overlap: a key is in more than one shard"
    if flat != keys:
        return out, "shards do not cover the key list in order (gap or reorder)"
    for i, s in enumerate(shards, 1):
        est = estimate(s, weights)
        out.append("SHARD %d keys %d %s..%s est %ds" % (i, len(s), s[0][:12], s[-1][:12], est))
        if est > BUDGET:
            return out, "shard %d est %ds over budget %ds" % (i, est, BUDGET)
        if not s:
            return out, "shard %d empty" % i
    return out, None


def self_test():
    w = {k: {"main": UNIT} for k in "abcdef"}
    w["f"] = {"main": BUDGET}
    keys = list("abcde")
    good = [["a", "b"], ["c", "d", "e"]]
    planted = {
        "gap": [["a", "b"], ["d", "e"]],
        "overlap": [["a", "b", "c"], ["c", "d", "e"]],
        "over-budget": [["a", "b"], ["c", "d", "e", "f"]],
    }
    ok = check(keys, good, w)[1] is None
    lw = load_weights(["# c", "k S:1 s S:1 gated", "k S:1 s T:2 refused", "k S:1 s U:3 gated family"])
    ok &= lw == {"k": {"S": UNIT, "T": UNIT_REFUSED}}
    ok &= split(keys, w) == [keys]
    cap = [str(i) for i in range(SLUS_MAX + 1)]  # cheap SLUS keys: the SLUS_MAX cap alone must close a shard
    capped = split(cap, {k: {"main": 1} for k in cap})
    print("thshard self-test slus-cap: %s" % ("split" if len(capped) == 2 else "NOT SPLIT"))
    ok &= len(capped) == 2
    cal = (("10", 100, 10), ("80", 300, 10))  # range rates 10 and 30 s/unit
    ranged = [slus_rate(k, cal) for k in ("0f", "10", "7f", "80", "ff")] == [10, 10, 10, 30, 30]
    print("thshard self-test slus-range: %s" % ("ranged" if ranged else "NOT RANGED"))
    ok &= ranged
    for name, sh in planted.items():
        ks = keys + ["f"] if name == "over-budget" else keys
        failed = check(ks, sh, w)[1] is not None
        print("thshard self-test %s: %s" % (name, "refused" if failed else "ACCEPTED"))
        ok &= failed
    # shard 0 parts: par a,b (max 100, sum/8 25) + ser s 2000 = 2100; ser t 900 alone
    rows = load_parts(["# c\n", "part\trung\tmode\twall_s\tsource\n", "1\ta\tpar\t100\tW\n",
                       "1\tb\tpar\t100\tW\n", "1\ts\tser\t2000\tW\n", "2\tt\tser\t900\tW\n"])
    rungs, serial = ["a", "b", "s", "t"], ["s", "t"]
    ok &= part_estimate([x for x in rows if x[0] == 1])[0] == 2100
    ok &= check_parts(rows, rungs, serial)[1] is None
    parts = {
        "part-over-budget": (rows + [(1, "u", "ser", 1000.0)], rungs + ["u"], serial + ["u"]),
        "part-gap": (rows, rungs + ["u"], serial),
        "part-unknown-rung": (rows + [(2, "u", "par", 1.0)], rungs, serial),
        "part-wrong-mode": (rows, rungs, ["s"]),
    }
    for name, (rs, ru, se) in parts.items():
        failed = check_parts(rs, ru, se)[1] is not None
        print("thshard self-test %s: %s" % (name, "refused" if failed else "ACCEPTED"))
        ok &= failed
    ok &= stale({"o": 10, "c": 11}, {"e1": 9, "e2": 10}) is None
    for name, (o, i) in {
        "stale-older": ({"o": 10, "c": 9}, {"e1": 9, "e2": 10}),
        "stale-missing": ({"o": 10, "c": None}, {"e1": 9}),
        "stale-no-build": ({"o": 10}, {"e1": None}),
    }.items():
        failed = stale(o, i) is not None
        print("thshard self-test %s: %s" % (name, "refused" if failed else "ACCEPTED"))
        ok &= failed
    print("THSHARD SELF-TEST %s" % ("OK" if ok else "FAIL"))
    return 0 if ok else 1


def main(argv):
    registry = CONFIG_V + "/dedup_registry.txt"
    if "--registry" in argv:
        i = argv.index("--registry")
        registry = argv[i + 1]
        argv = argv[:i] + argv[i + 2 :]
    parts, rungs, serial = PARTS, None, None
    for opt in ("--parts", "--rungs", "--serial"):
        if opt in argv:
            i = argv.index(opt)
            v = argv[i + 1]
            argv = argv[:i] + argv[i + 2 :]
            if opt == "--parts":
                parts = v
            elif opt == "--rungs":
                rungs = v.split()
            else:
                serial = v.split()
    if argv == ["--self-test"]:
        return self_test()
    if argv[:1] == ["fresh"]:
        return fresh(argv[1:])
    if not argv or argv[0] not in ("count", "keys", "check") or (argv[0] == "keys") != (len(argv) == 2):
        print(__doc__, file=sys.stderr)
        return 2
    keys = [line.strip() for line in sys.stdin if line.strip()]
    with open(registry) as fh:
        weights = load_weights(fh)
    shards = split(keys, weights)
    if argv[0] == "count":
        print(len(shards))
        return 0
    if argv[0] == "keys":
        try:
            k = int(argv[1])
        except ValueError:
            k = 0
        if not 1 <= k <= len(shards):
            print("thshard: shard %s out of range 1..%d" % (argv[1], len(shards)), file=sys.stderr)
            return 2
        sys.stdout.write("".join(x + "\n" for x in shards[k - 1]))
        return 0
    lines, why = check(keys, shards, weights)
    if not why:
        with open(parts) as fh:
            more, why = check_parts(load_parts(fh), rungs, serial)
        lines += more
    for line in lines:
        print(line)
    if why:
        print("SHARDS CHECK FAIL %s" % why)
        return 1
    print("SHARDS CHECK OK %d shards" % len(shards))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
