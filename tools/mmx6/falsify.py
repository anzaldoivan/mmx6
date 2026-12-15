#!/usr/bin/env python3
"""falsify.py -- the falsification harness of propsince select and the verification tiers (3.3b T27; host, stdlib).

Each case plants one change of a class in a scratch worktree (`git worktree add --detach <scratch>/<case> HEAD`) and
asks the real `tools/mmx6/propsince.py select` (cwd = the worktree) what it would re-gate, twice:
  today    against a copy of the host's build/us/propagate/since.stamp (as stamped; T8's for 3.3b),
  rebased  against {commit HEAD, dropped [], green} written only inside the worktree; green is --green FILE (a
           green.json `propsince.py record` wrote on a scratch volume at HEAD), else rebuilt host-side from today's
           stamp: every recorded file's sha1, the rows and carve sha1s recomputed at HEAD, triggers derive_triggers at
           HEAD. Keys absent from that green are counted apart as `new-since-stamp`, never hidden.
Then the worktree is removed. `run` (V1..V4 on a docker volume) syncs the planted worktree with its own
tools/docker/mx.sh, runs the case's checks, writes one row and restores the volume from an unplanted HEAD worktree.
The 3.3b T32 shortcuts: F16 cases run select with `--ast-triggers`; F15 cases call propsince.merge_keys (`stamp
--merge-keys`) in-process on the planted worktree against both stamps, then select before and after an accepted merge
(select only; `run` refuses them).

  falsify.py --list
  falsify.py select <case|all> --scratch DIR [--green FILE] [--out TSV]
  falsify.py run <case> --volume V --scratch DIR [--volume2 V2] [--green FILE] [--out TSV] [--dry-run]
  falsify.py triggers-check     derive_triggers at HEAD holds neither falsify.py nor vbench.sh (rc 1 otherwise)
  falsify.py --self-test [--scratch DIR]   planted controls and planted harness bugs (host, no docker)

The harness stays outside select's triggers: nothing in propagate's closure imports or names it, no Makefile/mk
wiring. It never writes the host's stamp or green.json and never runs `propsince.py stamp`. Worktrees only under
--scratch. Firewall G12: our own paths, ids and sha1s only; F14c's planted run is synthetic (zero words).
"""
import argparse
import hashlib
import importlib
import importlib.util
import json
import os
import re
import shutil
import subprocess
import sys
import threading

sys.dont_write_bytecode = True
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
PY = sys.executable
STAMP_REL = "build/us/propagate/since.stamp"  # propsince.STAMP at VERSION us; asserted against the module at load
COLS = ("case_id class plant paths select_today select_rebased tier checks expected outcome verdict miss_class "
        "past_waves log").split()
OWN = ("tools/mmx6/falsify.py", "tools/mmx6/vbench.sh")
ENV = dict(os.environ, PYTHONDONTWRITEBYTECODE="1")

# ---- the case table --------------------------------------------------------------------------------------------
# plant ops: ("sub", path, old, new) old occurs exactly once; ("re", path, pattern, repl, count) >= 1 match (re.M);
# ("append", path, text); ("new", path, text) path absent at HEAD; ("mv", src, dst).
# paths: [(path, claim)] claim trigger | key-input | neither (C0456 input-set check, --self-test).
# stamp: a transform of both stamps (F10) or None. sel: what rebased select must print (see select_ok).
# checks: [(where, cmd, expect)] where host (cwd = worktree) | vol (mx.sh run) | vol2 (V and V2 concurrently);
# expect rc0 | rc!0 | re:<regex on output> | info. {KEYS} = the rebased selection, {PY} = this python.
F17 = "include/mmx6/rock_17.h"
F17N = "include/mmx6/rock_17_globals.h"
CD9C = "src/main/8003CD9C.c"
FLEET = ("vol", "make fleet", "rc!0")
SINCE = ("vol", "make th-propagate-since KEYS='{KEYS}'", "rc!0")
BUILD = ("vol", "make build", "rc!0")  # incremental, right after the sync: the 57 config/check.*.sha hash checks
FLEET0, SINCE0, BUILD0 = (FLEET[0], FLEET[1], "rc0"), (SINCE[0], SINCE[1], "rc0"), (BUILD[0], BUILD[1], "rc0")
REGCHECK = ("vol", "python3 tools/mmx6/propagate.py --check", "rc0")
LEDGER = ("vol", "python3 tools/mmx6/ledger.py --check", "rc0")
KEYS_CAP = 10  # since steps re-gate the first KEYS_CAP selected keys (sorted); the rest are named in the run log
VENDOR = "src/main/psyq/SpuIsInAllocateArea.c"
F04B = "src/shared/falsify_F04.c"
SYNTH = "".join(f"{0x100 + 4 * i:x}:\t00000000\tnop\n" for i in range(70))  # objdump-form run of zero words
CLEAR_ATTACK = ("void player_clear_attack(struct X4_PlayerObj* self) {\n    self->attacking = 0;\n"
                "    self->shot_fired = 0;\n    self->attack_ended = 0;\n    self->attack_pose_timer = 0;\n"
                "    self->shot_cooldown = 0;\n    self->shot_palette_timer = 0;\n    player_load_weapon_palette(self);\n")
EQ = "config/us/equiv-keys.txt"
REG = "config/us/dedup_registry.txt"
KEY_GATED = "7f693e46b2295478282394980377f04c2f3d08dc"  # an equiv-keys.txt key with a gated exemplar row
KEY_REFUSED = "6099829d28356f62ae75414701e3632ea7e82619"  # the one registry key whose rows are all refused


REFUSE_PARTS = "build/us/refusecause"  # refusecause.PARTS (f"{paths.BUILD}/refusecause"; asserted in --self-test)
REFUSE_REPAIRS = ("relocdef", "unitcut")  # the switches refusecause.after.tsv was run with (docs/ops/methods-gen3.md:830)


def refuse_check(prog, vram, stage):  # --prog writes PARTS + suffix() /<prog>.tsv; its --tsv is --count's input (T27.c3)
    rep = " ".join(f"--repair {r}" for r in REFUSE_REPAIRS)
    out = REFUSE_PARTS + "".join("." + r for r in sorted(REFUSE_REPAIRS))
    return [("vol", f"python3 tools/mmx6/refusecause.py --prog {prog} {rep}", "info"),
            ("vol", f"cat {out}/{prog}.tsv", f"refuse:{prog}:{vram}:{stage}")]


CASES = [
    dict(id="F01", cls="docs-or-unread-config", tier="V0",
         why="docs/contract-run.md: docs/** is outside every trigger and key; config/public-paths.txt: a config file "
             "propagate never opens (propsince TRIGGER_NOT, C0456 audit, 3.1 T23.c1), comment lines allowed",
         plant=[("append", "docs/contract-run.md", "\n<!-- falsify F01 plant -->\n"),
                ("append", "config/public-paths.txt", "# falsify F01 plant\n")],
         paths=[("docs/contract-run.md", "neither"), ("config/public-paths.txt", "neither")],
         sel="0", checks=[("host", "{PY} tools/audit_public.py", "rc0")],
         expected="no invalidation: rebased 0 keys; V0 checks only, no fleet"),
    dict(id="F02", cls="c-instruction", tier="V2",
         why=f"{CD9C} player_clear_dash: `afterimage = -1` -> -2 changes one li; the file sits in 3 keys only",
         plant=[("sub", CD9C, "self->afterimage = -1;", "self->afterimage = -2;")],
         paths=[(CD9C, "key-input")], sel=f"keys=file:{CD9C}", checks=[BUILD, FLEET, SINCE, REGCHECK, LEDGER],
         expected="its keys rechecked; FLEET and the since step reject the bad hash"),
    dict(id="F03", cls="relocation", tier="V2",
         why=f"{CD9C} player_clear_attack: the jal to player_load_weapon_palette retargeted at player_clear_dash "
             "(same prototype): masked words equal, relocation target differs",
         plant=[("sub", CD9C, CLEAR_ATTACK, CLEAR_ATTACK.replace("player_load_weapon_palette(self)",
                                                                 "player_clear_dash(self)"))],
         paths=[(CD9C, "key-input")], sel=f"keys=file:{CD9C}", checks=[BUILD, FLEET, SINCE, REGCHECK, LEDGER],
         expected="rejected by linked bytes (program hash), not by masked compare"),
    dict(id="F04", cls="twin-form", tier="V2",
         why=f"src/rock_53/800FA000.c opens an alias window onto a new shared body {F04B} that includes "
             "include/mmx6/rock_17.h: a foreign first reach inside a window (rock_17's own globals header from a "
             "rock_53 unit), twinform's `foreign` class (twinform rows need an open window, twinform.py:237; T27.c3: "
             "a plain include outside a window is no row)",
         plant=[("new", F04B, '#include "mmx6/rock_17.h"\n'),
                ("sub", "src/rock_53/800FA000.c", '#include "common.h"\n#define M2C_UNK s32\n\nM2C_UNK func_800139F4(',
                 '#include "common.h"\n#define falsify_F04_old falsify_F04_new\n#include "../shared/falsify_F04.c"\n'
                 '#define M2C_UNK s32\n\nM2C_UNK func_800139F4(')],
         paths=[("src/rock_53/800FA000.c", "key-input"), (F04B, "neither")], sel="keys=file:src/rock_53/800FA000.c",
         checks=[("vol", "python3 tools/mmx6/twinform.py --all", r"re:TWINFORM .* new [1-9]"), BUILD0, FLEET0, SINCE0,
                 REGCHECK, LEDGER],
         expected="twinform reports a new (non-baseline) hazard"),
    dict(id="F05", cls="header-prototype", tier="V2",
         why=f"{F17}: D_800EA2C8 s16[] -> s32[] rescales &D_800EA2C8[0x120] in its rock_17 callers (25 keys)",
         plant=[("sub", F17, "extern s16 D_800EA2C8[];", "extern s32 D_800EA2C8[];")],
         paths=[(F17, "key-input")], sel=f"keys=file:{F17}", checks=[BUILD, FLEET, SINCE, REGCHECK, LEDGER],
         expected="every key including the header rechecked; bad bytes rejected"),
    dict(id="F06", cls="header-neutral", tier="V2",
         why=f"{F17}: a comment line, byte-neutral; shows which keys a neutral header edit re-gates",
         plant=[("sub", F17, '#include "common.h"\n\nextern s16',
                 '#include "common.h"\n/* falsify F06: byte-neutral comment */\n\nextern s16')],
         paths=[(F17, "key-input")], sel=f"keys=file:{F17}", checks=[BUILD0, FLEET0, SINCE0, REGCHECK, LEDGER],
         expected="hashes unchanged; the header's 25 keys re-gated green"),
    dict(id="F07", cls="jtbl-ownership", tier="V1",
         why="config/us/carve.main.txt: jtbl 0x800100B4 moved from unit 21BF4 to unit 120A0 (ownership); carve "
             "lines are key inputs (carve_sha), not triggers",
         plant=[("sub", "config/us/carve.main.txt", "jtbl 0x800100B4 21BF4\n", "jtbl 0x800100B4 120A0\n")],
         paths=[("config/us/carve.main.txt", "key-input")], sel="keys=unit:main:21BF4+unit:main:120A0",
         checks=[BUILD, FLEET], expected="program hash or map rejects"),
    dict(id="F08", cls="dependency-rename", tier="V2",
         why=f"{F17} renamed {F17N}, its two src/rock_17 includers updated: the stamp's closure loses a file, the "
             "new closure gains one",
         plant=[("mv", F17, F17N), ("re", "src/rock_17/800E9860.c", r'"mmx6/rock_17\.h"', '"mmx6/rock_17_globals.h"', 0),
                ("re", "src/rock_17/800E9E88.c", r'"mmx6/rock_17\.h"', '"mmx6/rock_17_globals.h"', 0)],
         paths=[(F17, "key-input"), ("src/rock_17/800E9860.c", "key-input"), ("src/rock_17/800E9E88.c", "key-input"),
                (F17N, "neither")],
         sel=f"keys=file:{F17}+file:src/rock_17/800E9860.c+file:src/rock_17/800E9E88.c",
         checks=[BUILD0, FLEET0, SINCE0, REGCHECK, LEDGER],
         expected="old and new closures both invalidate; bytes unchanged"),
    dict(id="F09a", cls="toolchain-flag", tier="V4",
         why="Makefile ASFLAGS -G0 -> -G8: an assembler flag change", sel="ALL:tool:Makefile",
         plant=[("sub", "Makefile", "-no-pad-sections -G0 -Iinclude -I$(ASM)", "-no-pad-sections -G8 -Iinclude -I$(ASM)")],
         paths=[("Makefile", "trigger")], checks=[("vol", "make fleet", "info")],
         expected="conservative invalidation: ALL tool:, no stale stamp accepted"),
    dict(id="F09b", cls="gate-semantics", tier="V4",
         why="tools/mmx6/gate.py EXTRA loses docs/codegen-map: what the gate snapshot copies changes",
         plant=[("sub", "tools/mmx6/gate.py", 'EXTRA = (".clang-format", "docs/codegen-map")', 'EXTRA = (".clang-format",)')],
         paths=[("tools/mmx6/gate.py", "trigger")], sel="ALL:tool:tools/mmx6/gate.py",
         checks=[("vol", "make tools-health-shards-check", "info")],
         expected="conservative invalidation: ALL tool:"),
    dict(id="F10a", cls="stamp-tampered", tier="V4", stamp="truncate", plant=[], paths=[],
         why="the stamp's JSON cut in half", sel="ALL|REFUSED", checks=[],
         expected="fail closed: ALL or a refusal"),
    dict(id="F10b", cls="stamp-missing", tier="V4", stamp="missing", plant=[], paths=[],
         why="no stamp file", sel="ALL:no stamp", checks=[], expected="fail closed: ALL no stamp"),
    dict(id="F10c", cls="stamp-foreign", tier="V4", stamp="foreign", plant=[], paths=[],
         why="the stamp's commit replaced by one this repository does not have", sel="ALL|REFUSED", checks=[],
         expected="fail closed: a stamp of another history is refused"),
    dict(id="F10d", cls="stamp-dirty", tier="V4", stamp="dirty", plant=[], paths=[],
         why=f"the stamp records {CD9C} with a sha1 no commit has (recorded from a dirty tree)",
         sel=f"keys=file:{CD9C}", checks=[], expected="fail closed: the dirty file's keys selected"),
    dict(id="F11a", cls="equiv-dropped-key", tier="V3",
         why=f"{EQ}: its first key line dropped", plant=[("re", EQ, r"^[0-9a-f]{40}\n", "", 1)],
         paths=[(EQ, "trigger")], sel=f"ALL:config:{EQ}", checks=[FLEET0, ("vol", "make th-equiv", "rc!0")],
         expected="EQUIV refuses the changed sample"),
    dict(id="F11b", cls="registry-flipped-verdict", tier="V3",
         why=f"{REG}: key {KEY_GATED[:12]}'s exemplar row gated -> refused",
         plant=[("re", REG, rf"^({KEY_GATED} rock_11:0x800EA5F0 \S+ rock_11:0x800EA5F0) gated\b", r"\1 refused", 1)],
         paths=[(REG, "key-input")], sel=f"keys>=key:{KEY_GATED}",
         checks=[FLEET, ("vol", "python3 tools/mmx6/propagate.py --check", "rc!0"), ("vol", "make th-equiv", "rc!0")],
         expected="REGISTRY or EQUIV refuses"),
    dict(id="F11c", cls="equiv-all-refused", tier="V3",
         why=f"{EQ}: the sample replaced by {KEY_REFUSED[:12]}, the one key whose rows are all refused",
         plant=[("re", EQ, r"^[0-9a-f]{40}\n", "", 0), ("append", EQ, KEY_REFUSED + "\n")],  # every stratum's keys
         paths=[(EQ, "trigger")], sel=f"ALL:config:{EQ}", checks=[FLEET0, ("vol", "make th-equiv", "rc!0")],
         expected="EQUIV refuses an all-refused sample"),
    dict(id="F12", cls="cross-volume-writer", tier="V3", plant=[], paths=[],
         why="no file plant: two volumes written at once from one clean HEAD worktree (needs --volume2)",
         sel="0", checks=[("vol2", "make fleet", "rc0"), ("vol2", f"make th-propagate-since KEYS={KEY_GATED}", "rc0")],
         expected="isolated outputs (both green) or a refusal, never a mixed record"),
    dict(id="F13a", cls="regression-R2", tier="V2", plant=[], paths=[], sel="0",
         why="campaign/ledger.tsv:517 rock_03 0x800E99D4 plumbing:R2; refusecause.after.tsv R2 body",
         checks=[FLEET0, SINCE0, REGCHECK, LEDGER] + refuse_check("rock_03", "0x800E99D4", "R2"), expected="the same R2 refusal as the old path"),
    dict(id="F13b", cls="regression-R3", tier="V2", plant=[], paths=[], sel="0",
         why="campaign/ledger.tsv:5 main 0x80018774 plumbing:R3 (no after.tsv row: the ledger stage is the claim)",
         checks=[FLEET0, SINCE0, REGCHECK, LEDGER] + refuse_check("main", "0x80018774", "R3"), expected="the same R3 refusal as the old path"),
    dict(id="F13c", cls="regression-R4", tier="V2", plant=[], paths=[], sel="0",
         why="campaign/ledger.tsv:8 main 0x8001A3D4 plumbing:R4 (no after.tsv row: the ledger stage is the claim)",
         checks=[FLEET0, SINCE0, REGCHECK, LEDGER] + refuse_check("main", "0x8001A3D4", "R4"), expected="the same R4 refusal as the old path"),
    dict(id="F13d", cls="regression-R5", tier="V2", plant=[], paths=[], sel="0",
         why="campaign/ledger.tsv:534 rock_05 0x800F19A8 plumbing:R5; refusecause.after.tsv R5 stale",
         checks=[FLEET0, SINCE0, REGCHECK, LEDGER] + refuse_check("rock_05", "0x800F19A8", "R5"), expected="the same R5 refusal as the old path"),
    dict(id="F14a", cls="protected-file", tier="V0",
         why=".github/workflows/build.yml: a gate-protected workflow (same bytes unless new)",
         plant=[("append", ".github/workflows/build.yml", "# falsify F14a plant\n")],
         paths=[(".github/workflows/build.yml", "neither")], sel="0",
         checks=[("host", "git add .github/workflows/build.yml && {PY} tools/psxd_floor.py gate --staged",
                  "re:GATE FAIL protected")], expected="gate --staged refuses"),
    dict(id="F14b", cls="vendor-inclusion", tier="V2",
         why=f"{VENDOR}: the PsyQ LIBSPU function _SpuIsInAllocateArea_ (ledger blocker vendor) given a C body in "
             "place of its INCLUDE_ASM: a vendor function added under src/",
         plant=[("sub", VENDOR, 'INCLUDE_ASM("main/nonmatchings/LIBSPU_S_M_UTIL", _SpuIsInAllocateArea_);',
                 "int _SpuIsInAllocateArea_(void) { return 0; }")],
         paths=[(VENDOR, "neither")], sel="0",
         checks=[("host", f"git add {VENDOR} && {{PY}} tools/psxd_floor.py gate --staged", "rc!0"), BUILD, FLEET,
                 LEDGER], expected="the gate or the ledger refuses vendor C under src/ (bytes aside)"),
    dict(id="F14c", cls="firewall-breach", tier="V0",
         why="docs/falsify-F14c.txt: a 70-line objdump-form run (synthetic zero words) over audit_public's 64 cap",
         plant=[("new", "docs/falsify-F14c.txt", SYNTH)], paths=[("docs/falsify-F14c.txt", "neither")], sel="0",
         checks=[("host", "git add docs/falsify-F14c.txt && {PY} tools/audit_public.py", "rc!0")],
         expected="audit_public refuses"),
]
# 3.3b T32 shortcuts. F15: `stamp --merge-keys` (propsince.merge_keys in-process on the worktree; the keys record built
# from the rebased green for CD9C's keys, as `record --keys-from` writes it); merge: the scenario (merge_stamp, one_merge);
# sel MERGED (accepted; select before = CD9C's keys, after 0) | REFUSED:<why substring>. F16: `select --ast-triggers`.
BANK = "tools/mmx6/bank.py"
CMT16 = [("append", BANK, "\n# falsify F16: comment only\n")]
AST = ["--ast-triggers"]
CASES += [
    dict(id="F15a", cls="shortcut-merge-keys", tier="V2", merge="accept", plant=[], paths=[], checks=[],
         why=f"stamp aged at {CD9C} (sha1 of before the change); keys record = every key with {CD9C}",
         sel="MERGED", expected="merge accepted; select re-gates those keys before it, none after"),
    dict(id="F15b", cls="shortcut-merge-keys", tier="V4", merge="outside", plant=[], paths=[], checks=[],
         why=f"stamp aged at {CD9C}; keys record lacks one of its keys", sel="REFUSED:outside the set",
         expected="refused: the merge would mark a key outside the set as current"),
    dict(id="F15c", cls="shortcut-merge-keys", tier="V4", merge="trigger-set", plant=[], paths=[], checks=[],
         why="the stamp's trigger list lacks Makefile", sel="REFUSED:trigger set differs",
         expected="refused: the trigger set differs from the stamp's"),
    dict(id="F15d", cls="shortcut-merge-keys", tier="V4", merge="trigger-sha", plant=[], paths=[], checks=[],
         why="the stamp's Makefile sha1 is another one", sel="REFUSED:trigger sha1 differs",
         expected="refused: a trigger sha1 differs from the stamp's"),
    dict(id="F15e", cls="shortcut-merge-keys", tier="V4", merge="head-blob",
         plant=[("sub", CD9C, "self->afterimage = -1;", "self->afterimage = -2;")], paths=[(CD9C, "key-input")], checks=[],
         why=f"keys record taken from a dirty tree: {CD9C} planted (F02's edit), not committed",
         sel="REFUSED:differ from HEAD", expected="refused: a merged file's sha1 differs from its HEAD blob"),
    dict(id="F15f", cls="shortcut-merge-keys", tier="V4", merge="foreign", plant=[], paths=[], checks=[],
         why="the stamp's commit replaced by one this repository does not have (T27 F10c)",
         sel="REFUSED:not an ancestor", expected="refused: a stamp of another history"),
    dict(id="F16a", cls="shortcut-ast-triggers", tier="V0", args=AST, plant=CMT16, paths=[(BANK, "trigger")],
         checks=[], why=f"{BANK}: a comment line appended (AST unchanged)", sel="0",
         expected="cleared: 0 keys with --ast-triggers (ALL without)"),
    dict(id="F16b", cls="shortcut-ast-triggers", tier="V4", args=AST, paths=[(BANK, "trigger")], checks=[],
         plant=[("sub", BANK, 'LOGDIR = ".run/bank"', 'LOGDIR = ".run/" + "bank"')], sel=f"ALL:tool:{BANK}",
         why=f"{BANK}: a code edit with the same value (AST differs)", expected="kept: ALL tool:"),
    dict(id="F16c", cls="shortcut-ast-triggers", tier="V4", args=AST, paths=[(BANK, "trigger")], checks=[],
         plant=[("sub", BANK, 'LOGDIR = ".run/bank"', 'LOGDIR = ".run/bank2"')], sel=f"ALL:tool:{BANK}",
         why=f"{BANK}: a string literal edited", expected="kept: ALL tool:"),
    dict(id="F16d", cls="shortcut-ast-triggers", tier="V4", args=AST, paths=[(BANK, "trigger")], checks=[],
         plant=[("sub", BANK, '"""bank.py -- the reconcile ladder:', '"""bank.py -- the reconcile ladder (F16d):')],
         sel=f"ALL:tool:{BANK}", why=f"{BANK}: its docstring edited", expected="kept: ALL tool:"),
    dict(id="F16e", cls="shortcut-ast-triggers", tier="V4", args=AST, paths=[(BANK, "trigger")], checks=[],
         plant=[("append", BANK, "\n# config/style/verbs.txt\n")], sel="ALL:trigger added config/style/verbs.txt",
         why=f"{BANK}: a comment naming config/style/verbs.txt (AST unchanged; the trigger set grows)",
         expected="kept: ALL trigger added"),
    dict(id="F16f", cls="shortcut-ast-triggers", tier="V4", args=AST, paths=[("Makefile", "trigger")], checks=[],
         plant=[("append", "Makefile", "\n# falsify F16f: comment only\n")], sel="ALL:tool:Makefile",
         why="Makefile: a comment line (not a .py trigger)", expected="kept: ALL tool:Makefile"),
    dict(id="F16g", cls="shortcut-ast-triggers", tier="V4", args=AST, stamp="foreign", plant=CMT16,
         paths=[(BANK, "trigger")], checks=[], sel=f"ALL:tool:{BANK}",
         why=f"F16a's comment on a stamp whose commit this repository lacks", expected="kept: ALL tool:"),
    dict(id="F16h", cls="shortcut-ast-triggers", tier="V4", args=AST, stamp="wrongsha", plant=CMT16,
         paths=[(BANK, "trigger")], checks=[], sel=f"ALL:tool:{BANK}",
         why=f"F16a's comment on a stamp recording {BANK} with a sha1 other than its blob's", expected="kept: ALL tool:"),
]
BY_ID = {c["id"]: c for c in CASES}


def pick(name):
    if name == "all":
        return CASES
    got = [c for c in CASES if c["id"] == name or re.fullmatch(re.escape(name) + "[a-z]", c["id"])]
    if not got:
        sys.exit(f"falsify: no case {name} (see --list)")
    return got


# ---- git, worktrees, plants ------------------------------------------------------------------------------------
def git(*args, cwd=ROOT, check=True):
    r = subprocess.run(["git", *args], cwd=cwd, capture_output=True, text=True)
    if check and r.returncode:
        raise RuntimeError(f"git {' '.join(args)}: {r.stderr.strip()}")
    return r.stdout


def main_state():
    return git("worktree", "list", "--porcelain"), git("status", "--porcelain")


def wt_add(scratch, name):
    d = os.path.abspath(os.path.join(scratch, name))
    if os.path.exists(d):
        raise RuntimeError(f"{d} exists: remove it (git worktree remove --force {d})")
    os.makedirs(os.path.dirname(d), exist_ok=True)
    git("worktree", "add", "--detach", d, "HEAD")
    return d


def wt_remove(d):
    git("worktree", "remove", "--force", d, check=False)
    if os.path.isdir(d):
        shutil.rmtree(d)
        git("worktree", "prune")


def sha1_of(path):
    try:
        with open(path, "rb") as f:
            return hashlib.sha1(f.read()).hexdigest()
    except OSError:
        return None


def touched(ops):
    out = []
    for op in ops:
        out += [op[1], op[2]] if op[0] == "mv" else [op[1]]
    return list(dict.fromkeys(out))


def snapshot(wt, ops):
    snap = {}
    for p in touched(ops):
        f = os.path.join(wt, p)
        snap[p] = open(f, "rb").read() if os.path.isfile(f) else None
    return snap


def apply_plant(wt, ops):
    """Apply ops in order; RuntimeError when a site moved (an anchor not found or not unique)."""
    for op in ops:
        kind, f = op[0], os.path.join(wt, op[1])
        if kind == "mv":
            if not os.path.isfile(f) or os.path.exists(os.path.join(wt, op[2])):
                raise RuntimeError(f"plant mv {op[1]} -> {op[2]}: site moved")
            os.rename(f, os.path.join(wt, op[2]))
            continue
        if kind == "new":
            if os.path.exists(f):
                raise RuntimeError(f"plant new {op[1]}: exists at HEAD")
            text = op[2]
        else:
            with open(f, newline="") as fh:
                text = fh.read()
            if kind == "sub":
                if text.count(op[2]) != 1:
                    raise RuntimeError(f"plant sub {op[1]}: anchor found {text.count(op[2])} times, need 1")
                text = text.replace(op[2], op[3])
            elif kind == "re":
                text, n = re.subn(op[2], op[3], text, count=op[4], flags=re.M)
                if not n:
                    raise RuntimeError(f"plant re {op[1]}: pattern not found")
            elif kind == "append":
                text += op[2]
        with open(f, "w", newline="") as fh:
            fh.write(text)


def revert(wt, snap):
    for p, data in snap.items():
        f = os.path.join(wt, p)
        if data is None:
            if os.path.exists(f):
                os.remove(f)
        else:
            with open(f, "wb") as fh:
                fh.write(data)


def revert_mismatch(wt, snap):
    """[path] whose sha1 differs from the snapshot (None = absent)."""
    return [p for p, d in snap.items()
            if sha1_of(os.path.join(wt, p)) != (None if d is None else hashlib.sha1(d).hexdigest())]


# ---- propsince at HEAD -----------------------------------------------------------------------------------------
def load_propsince(tree):
    sys.path.insert(0, os.path.join(tree, "tools", "mmx6"))
    ps = importlib.import_module("propsince")
    if ps.STAMP != STAMP_REL:
        sys.exit(f"falsify: propsince.STAMP is {ps.STAMP}, this harness assumes {STAMP_REL} (VERSION us)")
    return ps


def host_stamp():
    p = os.path.join(ROOT, STAMP_REL)
    if not os.path.isfile(p):
        sys.exit(f"falsify: no {STAMP_REL} on the host: it is written by `propsince.py stamp` after a V4 run "
                 "(this harness never writes it)")
    with open(p) as f:
        return json.load(f)


def synced(tree):
    return set(git("ls-files", "-co", "--exclude-standard", "-z", cwd=tree).split("\0")) - {""}


def rebased_green(ps, base, today, green_file=None):
    """green at HEAD: --green FILE, else today's stamp's green with sha1s, rows, carve and triggers at HEAD."""
    if green_file:
        with open(green_file) as f:
            return json.load(f), f"green {green_file}"
    g = today["green"]
    reg = ps.propagate.registry_rows(os.path.join(base, ps.propagate.bank.REGISTRY))
    by_key = {}
    for row in reg:
        by_key.setdefault(row[1][0], []).append(row)
    have = synced(base)
    trig = [p for p in ps.derive_triggers(base) if p in have]
    files = {p: ps.sha1_file(os.path.join(base, p)) for p in sorted(set(g["files"]) | set(trig))}
    keys, carves = {}, {}
    for k, v in g["keys"].items():
        keys[k] = dict(v, rows=ps.rows_sha(by_key.get(k, []), k),
                       carve=ps.carve_sha([tuple(u) for u in v["units"]], base, carves))
    return {"version": g["version"], "files": files, "triggers": trig, "keys": keys}, "rebuilt from today's stamp"


def stamp_text(st, how):
    """the stamp file's text for a F10 transform (None: write no stamp)."""
    if how == "missing":
        return None
    if how == "foreign":
        st = dict(st, commit=hashlib.sha1(b"falsify F10c foreign history").hexdigest())
    if how == "dirty":
        st = dict(st, green=dict(st["green"], files=dict(st["green"]["files"])))
        st["green"]["files"][CD9C] = hashlib.sha1(b"falsify F10d dirty tree").hexdigest()
    if how == "wrongsha":  # F16h: the stamp's sha1 of BANK is not its blob's at the stamp's commit
        st = dict(st, green=dict(st["green"], files=dict(st["green"]["files"])))
        st["green"]["files"][BANK] = hashlib.sha1(b"falsify F16h wrong sha").hexdigest()
    text = json.dumps(st)
    return text[:len(text) // 2] if how == "truncate" else text


SEL_RE = re.compile(r"^PROPSINCE (\d+) of (\d+) keys since (\S+); (\d+) inputs changed$")
ALL_RE = re.compile(r"^PROPSINCE ALL of (\d+) keys since (.+?); (.+)$")


def parse_decision(rc, out, err):
    """{'all': reason|None, 'keys': [..], 'total': K} or {'refused': ..}; ValueError when stdout and stderr disagree."""
    lines = [l for l in err.splitlines() if l.startswith("PROPSINCE")]
    if rc:
        tail = (err.strip().splitlines() or [""])[-1]
        return {"refused": f"rc {rc}: {tail[:160]}"}
    if len(lines) != 1:
        raise ValueError(f"expected one PROPSINCE line, got {len(lines)}")
    keys = [l for l in out.splitlines() if l.strip()]
    m = ALL_RE.match(lines[0])
    if m:
        if keys != ["ALL"]:
            raise ValueError(f"ALL line but stdout holds {len(keys)} lines")
        return {"all": m.group(3), "keys": [], "total": int(m.group(1))}
    m = SEL_RE.match(lines[0])
    if not m:
        raise ValueError(f"unparsed: {lines[0][:120]}")
    if int(m.group(1)) != len(keys) or "ALL" in keys or any(not re.fullmatch(r"[0-9a-f]{40}", k) for k in keys):
        raise ValueError(f"stderr says {m.group(1)} keys, stdout holds {len(keys)}")
    return {"all": None, "keys": keys, "total": int(m.group(2))}


def run_select(wt, text, args=()):
    p = os.path.join(wt, STAMP_REL)
    if os.path.exists(p):
        os.remove(p)
    if text is not None:
        os.makedirs(os.path.dirname(p), exist_ok=True)
        with open(p, "w") as f:
            f.write(text)
    r = subprocess.run([PY, "tools/mmx6/propsince.py", "select", *args], cwd=wt, capture_output=True, text=True,
                       env=ENV)
    if os.path.exists(p):
        os.remove(p)
    return parse_decision(r.returncode, r.stdout, r.stderr), r.stderr.strip()


def decision_str(d, green):  # `<k> of <K> keys` [+ the 12-char prefixes when <= KEYS_CAP]: no path (tracked TSV)
    if "refused" in d:
        return f"REFUSED {d['refused']}"
    if d["all"] is not None:
        return f"ALL {d['all']}"
    new = [k for k in d["keys"] if k not in green["keys"]]
    s = f"{len(d['keys']) - len(new)} of {d['total']} keys"
    if new:
        s += f" (+{len(new)} new-since-stamp)"
    ks = sorted(d["keys"])
    return s + (" " + ",".join(k[:12] for k in ks) if ks and len(ks) <= KEYS_CAP else "")


def counted(d, green):
    return sorted(k for k in d.get("keys", []) if k in green["keys"])


def spec_keys(spec, green):
    out = set()
    for part in spec.split("+"):
        kind, _, val = part.partition(":")
        for k, v in green["keys"].items():
            if (kind == "file" and val in v["files"]) or (kind == "key" and k == val) or \
                    (kind == "unit" and val.split(":") in v["units"]):
                out.add(k)
    return out


def select_ok(sel, d, green):
    """does rebased decision d meet the case's sel spec: 0 | ALL:<s> | ALL|REFUSED | keys=<spec> | keys>=<spec>."""
    if sel == "ALL|REFUSED":
        return "refused" in d or d["all"] is not None
    if "refused" in d:
        return False
    if sel.startswith("ALL:"):
        return d["all"] is not None and sel[4:] in d["all"]
    if d["all"] is not None:
        return False
    got = set(counted(d, green))
    if sel == "0":
        return not got
    want = spec_keys(sel.split("=", 1)[1], green)
    return bool(want) and (got == want if sel.startswith("keys=") else got >= want)


def classify(ps, base, green_today, paths):
    trig = set(ps.derive_triggers(base))
    kin = {p for v in green_today["keys"].values() for p in v["files"]}
    out = {}
    for p in paths:
        if p in trig:
            out[p] = "trigger"
        elif p in kin or p == ps.propagate.bank.REGISTRY or ps.CARVE_RE.match(p):
            out[p] = "key-input"
        else:
            out[p] = "neither"
    return out


# ---- select ----------------------------------------------------------------------------------------------------
class Ctx:
    """the base worktree at HEAD, propsince loaded from it, today's stamp and the rebased one."""

    def __init__(self, scratch, green_file=None):
        self.scratch = os.path.abspath(scratch)
        os.makedirs(self.scratch, exist_ok=True)
        self.base = wt_add(self.scratch, "_base")
        self.ps = load_propsince(self.base)
        self.today = host_stamp()
        self.head = git("rev-parse", "HEAD", cwd=self.base).strip()
        self.green, self.green_src = rebased_green(self.ps, self.base, self.today, green_file)
        self.rebased = {"commit": self.head, "dropped": [], "green": self.green}

    def close(self):
        wt_remove(self.base)


def decide(ctx, case, wt):
    """(today str, rebased str, rebased decision, log lines) for the planted worktree."""
    how, log, res = case.get("stamp"), [], []
    for tag, st in (("today", ctx.today), ("rebased", ctx.rebased)):
        d, line = run_select(wt, stamp_text(st, how) if how else json.dumps(st), case.get("args", ()))
        kf = None
        if d.get("keys"):
            kf = os.path.join(ctx.scratch, f"{case['id']}.{tag}.keys")
            with open(kf, "w") as f:
                f.write("\n".join(d["keys"]) + "\n")
        log.append(f"{tag}: {line[-300:]}")
        res.append((decision_str(d, st["green"] if tag == "today" else ctx.green), d))
    return res[0][0], res[1][0], res[1][1], log


def row(case, today, rebased, checks, outcome, verdict, miss, log):
    plant = "; ".join(f"{op[0]} {op[1]}" + (f" -> {op[2]}" if op[0] == "mv" else "") for op in case["plant"])
    plant = "; ".join(x for x in (plant, f"merge:{case['merge']}" if case.get("merge") else "",
                                  f"select {' '.join(case['args'])}" if case.get("args") else "") if x)
    plant = plant or (f"stamp:{case['stamp']}" if case.get("stamp") else "none (process/replay)")
    vals = dict(case_id=case["id"], plant=plant, paths=",".join(p for p, _ in case["paths"]) or "-",
                select_today=today, select_rebased=rebased, tier=case["tier"], checks=checks,
                expected=case["expected"] + f" [select {case['sel']}]", outcome=outcome, verdict=verdict,
                miss_class=miss, past_waves="-", log=log)
    vals["class"] = case["cls"]
    return [str(vals[c]).replace("\t", " ").replace("\n", " ") for c in COLS]


def write_rows(out, rows, append=False):
    if not out:
        return
    os.makedirs(os.path.dirname(os.path.abspath(out)), exist_ok=True)
    fresh = not append or not os.path.isfile(out)
    with open(out, "w" if fresh else "a") as f:
        if fresh:
            f.write("\t".join(COLS) + "\n")
        for r in rows:
            f.write("\t".join(r) + "\n")


def checks_str(case):
    return " ; ".join(f"[{w}] {c} => {e}" for w, c, e in case["checks"]) or "select only"


def one_case(ctx, case):
    """plant, decide, remove; (today, rebased, rebased decision, log path)."""
    wt = wt_add(ctx.scratch, case["id"])
    try:
        apply_plant(wt, case["plant"])
        today, rebased, d, log = decide(ctx, case, wt)
    finally:
        wt_remove(wt)
    lp = os.path.join(ctx.scratch, f"{case['id']}.log")
    with open(lp, "w") as f:
        f.write(f"# {case['id']} {case['cls']}: {case['why']}\n# green: {ctx.green_src}\n" + "\n".join(log) + "\n")
    return today, rebased, d, os.path.basename(lp)


def merge_stamp(st, how):
    """a stamp for a F15 scenario: aged at CD9C (accept, outside), Makefile dropped from the triggers or its sha1
    replaced, a foreign commit; head-blob keeps it."""
    st = dict(st, green=dict(st["green"], files=dict(st["green"]["files"])))
    if how in ("accept", "outside"):
        st["green"]["files"][CD9C] = hashlib.sha1(b"falsify F15 before the change").hexdigest()
    if how == "trigger-set":
        st["green"]["triggers"] = [p for p in st["green"]["triggers"] if p != "Makefile"]
    if how == "trigger-sha":
        st["green"]["files"]["Makefile"] = hashlib.sha1(b"falsify F15d other Makefile").hexdigest()
    if how == "foreign":
        st["commit"] = hashlib.sha1(b"falsify F15f foreign history").hexdigest()
    return st


def keys_green(green, keys, wt, dirty=None):
    """green.keys.json as `record --keys-from` writes it, from green: keys' records, their files' and the triggers'
    sha1s; dirty: a path whose sha1 is taken from the (planted) worktree."""
    kr = {k: green["keys"][k] for k in keys}
    fs = sorted({p for v in kr.values() for p in v["files"]} | set(green["triggers"]))
    files = {p: green["files"].get(p) for p in fs}
    if dirty:
        files[dirty] = sha1_of(os.path.join(wt, dirty))
    return {"version": 1, "files": files, "triggers": green["triggers"], "keys": kr}


def one_merge(ctx, case):
    """F15: plant, merge_keys on both stamps (merge_stamp), select before/after an accepted merge, remove;
    (today str, rebased str, rebased result, log path). result: (why | None, before decision, after decision)."""
    wt = wt_add(ctx.scratch, case["id"])
    log, res = [], []
    try:
        apply_plant(wt, case["plant"])
        keys = sorted(spec_keys(f"file:{CD9C}", ctx.green))
        if case["merge"] == "outside":
            keys = keys[1:]
        kg = keys_green(ctx.green, keys, wt, CD9C if case["merge"] == "head-blob" else None)
        for tag, st in (("today", ctx.today), ("rebased", ctx.rebased)):
            s = merge_stamp(st, case["merge"])
            new, why = ctx.ps.merge_keys(s, kg, wt)
            if new is None:
                log.append(f"{tag}: merge of {len(keys)} keys refused: {why}")
                res.append((f"REFUSED {why}", (why, None, None)))
                continue
            d0, _ = run_select(wt, json.dumps(s))
            d1, line = run_select(wt, json.dumps(new))
            log.append(f"{tag}: merge of {len(keys)} keys accepted; select after: {line[-200:]}")
            res.append((f"MERGED {len(keys)} keys; select before {decision_str(d0, s['green'])}; after "
                        f"{decision_str(d1, new['green'])}", (None, d0, d1)))
    finally:
        wt_remove(wt)
    lp = os.path.join(ctx.scratch, f"{case['id']}.log")
    with open(lp, "w") as f:
        f.write(f"# {case['id']} {case['cls']}: {case['why']}\n# green: {ctx.green_src}\n" + "\n".join(log) + "\n")
    return res[0][0], res[1][0], res[1][1], os.path.basename(lp)


def merge_ok(sel, r, green):
    """F15 rebased result r meets sel: MERGED (select before = CD9C's keys, after none) | REFUSED:<why substring>."""
    why, d0, d1 = r
    if sel == "MERGED":
        return why is None and select_ok(f"keys=file:{CD9C}", d0, green) and select_ok("0", d1, green)
    return why is not None and sel.split(":", 1)[1] in why


def cmd_select(args):
    before = main_state()
    ctx, rows, bad = Ctx(args.scratch, args.green), [], 0
    try:
        for case in pick(args.case):
            if case.get("merge"):
                today, rebased, r, lp = one_merge(ctx, case)
                ok = merge_ok(case["sel"], r, ctx.green)
                bad += not ok
                rows.append(row(case, today, rebased, "merge only", "merge only (host, in-process merge_keys)",
                                "merge:ok" if ok else "merge:MISS", "-" if ok else case["cls"], lp))
                print(f"FALSIFY {case['id']} today {today[:90]} | rebased {rebased[:90]} | {'ok' if ok else 'MISS'}")
                continue
            today, rebased, d, lp = one_case(ctx, case)
            ok = select_ok(case["sel"], d, ctx.green)
            bad += not ok
            rows.append(row(case, today, rebased, checks_str(case), "select only (run pending)",
                            "select:ok" if ok else "select:MISS", "-" if ok else case["cls"], lp))
            print(f"FALSIFY {case['id']} today {today[:90]} | rebased {rebased[:90]} | {'ok' if ok else 'MISS'}")
    finally:
        ctx.close()
    write_rows(args.out, rows)
    if main_state() != before:
        print("FALSIFY FAIL: the main tree's worktree list or status changed")
        return 1
    print(f"FALSIFY SELECT {len(rows)} rows, {bad} select misses; green {ctx.green_src}")
    return 0


# ---- run (V1..V4; docker; exercised by T27.c3) -----------------------------------------------------------------
def refuse_ok(spec, out):
    _, prog, vram, stage = spec.split(":", 3)
    got = [l.split("\t") for l in out.splitlines() if l.startswith(f"{prog}\t{vram}\t")]
    want = [l.rstrip("\n").split("\t") for l in open(os.path.join(ROOT, "campaign", "refusecause.after.tsv"))
            if l.startswith(f"{prog}\t{vram}\t")]
    if not got:
        return False
    # no after.tsv row: the ledger stage is the claim, but a norow/error line only echoes it (T27.c3 F13c)
    return got[0][4:6] == want[0][4:6] if want else got[0][4] == stage and got[0][5] not in ("norow", "error")


def expect_ok(expect, rc, out):
    if expect == "info":
        return True
    if expect == "rc0":
        return rc == 0
    if expect == "rc!0":  # a refusal, never a crash on a missing input (T27.c3 F11b: --check after a red fleet)
        return rc != 0 and "Traceback (most recent call last)" not in out
    if expect.startswith("re:"):
        return re.search(expect[3:], out, re.M) is not None
    if expect.startswith("refuse:"):
        return refuse_ok(expect, out)
    raise ValueError(expect)


def cmd_run(args):
    case = pick(args.case)
    if len(case) != 1:
        sys.exit("falsify run: one case at a time")
    case, dry = case[0], args.dry_run
    if case.get("merge"):
        sys.exit(f"falsify run {case['id']}: a merge case runs under `select` only")
    if any(w == "vol2" for w, _, _ in case["checks"]) and not args.volume2:
        sys.exit(f"falsify run {case['id']}: needs --volume2 (a second scratch volume, M29: 4 GB VM free)")
    ctx = Ctx(args.scratch, args.green)
    wt = wt_add(ctx.scratch, case["id"])
    rest = wt_add(ctx.scratch, case["id"] + ".restore")
    lp = os.path.join(ctx.scratch, f"{case['id']}.run.log")
    log, ok = open(lp, "w"), True

    def sh(cmd, cwd, vol, wait=True):
        env = dict(ENV, MX6_VOLUME=vol)
        log.write(f"$ MX6_VOLUME={vol} (cwd {os.path.relpath(cwd, ctx.scratch)}) {cmd}\n")
        if dry:
            print(f"DRY {vol}: {cmd}")
            return 0, ""
        p = subprocess.Popen(["bash", "-c", cmd], cwd=cwd, env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                             text=True)
        if not wait:
            return p
        out = p.communicate()[0]
        log.write(out[-4000:] + f"\n# rc {p.returncode}\n")
        return p.returncode, out

    try:
        apply_plant(wt, case["plant"])
        today, rebased, d, dlog = decide(ctx, case, wt)
        log.write("\n".join(dlog) + "\n")
        allk = counted(d, ctx.green)
        keys = " ".join(allk[:KEYS_CAP])
        if len(allk) > KEYS_CAP:
            log.write(f"# since capped at {KEYS_CAP} of {len(allk)} keys; not re-gated: {' '.join(allk[KEYS_CAP:])}\n")
        vols = [args.volume] + ([args.volume2] if args.volume2 else [])
        need_vol = any(w != "host" for w, _, _ in case["checks"])
        if need_vol:
            for v in vols:
                sh("bash tools/docker/mx.sh sync", wt, v)
        results = []
        for where, cmd, expect in case["checks"]:
            cmd = cmd.replace("{KEYS}", keys).replace("{PY}", PY)
            if where == "host":
                rc, out = sh(cmd, wt, args.volume)
                results.append(dry or expect_ok(expect, rc, out))
            elif where == "vol":
                rc, out = sh(f"bash tools/docker/mx.sh run {cmd}", wt, args.volume)
                results.append(dry or expect_ok(expect, rc, out))
            else:
                ps_ = [sh(f"bash tools/docker/mx.sh run {cmd}", wt, v, wait=False) for v in vols]
                if dry:
                    results.append(True)
                    continue
                outs = [p.communicate()[0] for p in ps_]
                for v, p, o in zip(vols, ps_, outs):  # T27.c3 F12: the concurrent runs' output was never logged
                    log.write(f"# {v}\n" + o[-4000:] + f"\n# rc {p.returncode}\n")
                results.append(all(expect_ok(expect, p.returncode, o) for p, o in zip(ps_, outs)))
        if need_vol:
            for v in vols:
                sh("bash tools/docker/mx.sh sync", rest, v)  # restore: an unplanted HEAD worktree
        sel_ok = select_ok(case["sel"], d, ctx.green)
        ok = sel_ok and all(results)
        outcome = "dry-run" if dry else " ".join("pass" if r else "fail" for r in results) or "select only"
        verdict = "dry-run" if dry else ("caught" if ok else "MISS")
        write_rows(args.out, [row(case, today, rebased, checks_str(case), outcome, verdict,
                                  "-" if ok or dry else case["cls"], args.log or os.path.basename(lp))], append=True)
        print(f"FALSIFY RUN {case['id']} {verdict}: select {'ok' if sel_ok else 'MISS'}; checks {outcome}")
    finally:
        log.close()
        wt_remove(wt)
        wt_remove(rest)
        ctx.close()
    return 0 if ok or dry else 1


# ---- triggers-check, self-test ---------------------------------------------------------------------------------
def cmd_triggers_check(_args):
    ps = load_propsince(ROOT)
    trig = set(ps.derive_triggers(ROOT))
    bad = [p for p in OWN if p in trig]
    for p in bad:
        print(f"FALSIFY TRIGGERS FAIL {p} is a select trigger")
    if not bad:
        print(f"FALSIFY TRIGGERS OK {len(trig)} triggers, none of {' '.join(OWN)}")
    return 1 if bad else 0


def phase_run():
    """.run/<phase> of the live plan's `# Phase <id>` line (as tools/run.sh and layout._phase_run), else .run."""
    try:
        with open(os.path.join(ROOT, "phase-ends/current/PHASE_PLAN.md")) as f:
            m = re.match(r"#\s*Phase\s+([A-Za-z0-9._-]+)", f.readline())
    except OSError:
        m = None
    return os.path.join(ROOT, ".run", m.group(1)) if m and m.group(1) not in (".", "..") else os.path.join(ROOT, ".run")


def self_test(args):
    scratch = args.scratch or os.path.join(phase_run(), "falsify-selftest")
    before, fails = main_state(), []

    def check(name, ok, detail=""):
        print(f"SELFTEST {'ok  ' if ok else 'FAIL'} {name}" + (f": {detail}" if detail and not ok else ""))
        if not ok:
            fails.append(name)

    ctx = Ctx(scratch)
    wt = wt_add(ctx.scratch, "_selftest")
    try:
        def planted(ops):
            snap = snapshot(wt, ops)
            apply_plant(wt, ops)
            d, _ = run_select(wt, json.dumps(ctx.rebased))
            revert(wt, snap)
            return d

        d = planted(BY_ID["F01"]["plant"][:1])
        check("docs edit -> rebased 0 keys", select_ok("0", d, ctx.green), decision_str(d, ctx.green))
        d = planted([("append", "Makefile", "\n# falsify self-test control: comment only\n")])
        check("Makefile comment -> ALL tool:", d.get("all") is not None and "tool:Makefile" in d["all"],
              decision_str(d, ctx.green))
        d = planted(BY_ID["F02"]["plant"])
        want = spec_keys(f"file:{CD9C}", ctx.green)
        got = set(counted(d, ctx.green))
        check(f"one src file -> exactly its {len(want)} stamp keys", bool(want) and got == want,
              f"got {len(got)} want {len(want)}")
        lost = sorted(got)[1:]  # planted harness bug: a decision misparsed (one key lost)
        check("planted bug: a misparsed decision is caught", set(lost) != want)
        for name, rc, out, err in (
                ("keys short of the count", 0, "a" * 40 + "\n", "PROPSINCE 2 of 9 keys since abc; 1 inputs changed"),
                ("ALL line with keys on stdout", 0, "a" * 40 + "\n", "PROPSINCE ALL of 9 keys since abc; why"),
                ("no PROPSINCE line", 0, "", "")):
            try:
                parse_decision(rc, out, err)
                check(f"planted bug: parse refuses {name}", False, "parsed")
            except ValueError:
                check(f"planted bug: parse refuses {name}", True)
        rsrc = open(os.path.join(ctx.base, "tools/mmx6/refusecause.py")).read()
        build = subprocess.run([PY, "tools/mmx6/paths.py", "BUILD"], cwd=ctx.base, capture_output=True, text=True,
                               env={k: v for k, v in ENV.items() if k not in ("BUILD_ROOT", "VERSION")}).stdout.strip()
        check("refusecause --prog output is REFUSE_PARTS + suffix()/<prog>.tsv", 'PARTS = f"{BUILD}/refusecause"' in rsrc
              and 'return "".join("." + r for r in sorted(bank.REPAIR))' in rsrc
              and 'write_tsv(os.path.join(PARTS + suffix(), f"{prog}.tsv"), out)' in rsrc
              and f"{build}/refusecause" == REFUSE_PARTS, build)
        row3 = "rock_03\t0x800E99D4\tfunc_800E99D4\t-\tR2\tbody\tR2: twinform\n"
        check("refuse_ok: the after.tsv stage and cause match; a norow line does not",
              refuse_ok("refuse:rock_03:0x800E99D4:R2", row3)
              and not refuse_ok("refuse:rock_03:0x800E99D4:R2", row3.replace("R2\tbody", "R2\tnorow")))
        f13c = "main\t0x8001A3D4\tfunc_8001A3D4\t-\tR4\tnorow\tno refused registry row\n"  # T27.c3's F13c line
        check("refuse_ok: a norow line echoing the ledger stage is no reproduction",
              not refuse_ok("refuse:main:0x8001A3D4:R4", f13c)
              and refuse_ok("refuse:main:0x8001A3D4:R4", f13c.replace("norow", "body")))
        crash = "Traceback (most recent call last):\nFileNotFoundError: build/us/census/classes.jsonl\n"
        check("planted bug: a crash is not a refusal (rc!0)", not expect_ok("rc!0", 1, crash) and expect_ok("rc!0", 1, "REGISTRY FAIL"))
        d, _ = run_select(wt, None)
        check("no stamp -> ALL no stamp", d.get("all") is not None and "no stamp" in d["all"])

        status0 = git("status", "--porcelain", cwd=wt)
        for case in CASES:
            if not case["plant"]:
                continue
            snap = snapshot(wt, case["plant"])
            apply_plant(wt, case["plant"])
            moved = revert_mismatch(wt, snap)
            check(f"{case['id']} plant changes every touched path", len(moved) == len(snap), f"{len(moved)} of {len(snap)}")
            revert(wt, snap)
            check(f"{case['id']} revert restores every sha1", not revert_mismatch(wt, snap), str(revert_mismatch(wt, snap)))
        snap = snapshot(wt, BY_ID["F04"]["plant"])
        apply_plant(wt, BY_ID["F04"]["plant"])  # T27.c3: twinform's windows() must see the planted window
        spec = importlib.util.spec_from_file_location("twinform_ft", os.path.join(ctx.base, "tools/mmx6/twinform.py"))
        sys.path.insert(0, os.path.join(ctx.base, "tools/mmx6"))
        try:
            tf = importlib.util.module_from_spec(spec)
            spec.loader.exec_module(tf)
            ws = tf.windows(wt, "src/rock_53/800FA000.c")
            hc = tf.hclass("rock_53", "include/mmx6/rock_17.h")
        finally:
            sys.path.pop(0)
        revert(wt, snap)
        check("F04 plant: twinform sees a window onto the shared body; rock_17.h is foreign to rock_53",
              any(w[2] == "../shared/falsify_F04.c" for w in ws) and hc == "foreign", f"{ws} {hc}")
        snap = snapshot(wt, BY_ID["F11c"]["plant"])
        apply_plant(wt, BY_ID["F11c"]["plant"])  # T27.c3: the first block only left 19 keys in the sample
        with open(os.path.join(wt, EQ)) as f:
            eqk = re.findall(r"^[0-9a-f]{40}$", f.read(), re.M)
        revert(wt, snap)
        check("F11c plant leaves exactly the all-refused key in the sample", eqk == [KEY_REFUSED], f"{len(eqk)} keys")
        check("worktree status clean after the reverts", git("status", "--porcelain", cwd=wt) == status0)
        snap = snapshot(wt, BY_ID["F02"]["plant"])
        apply_plant(wt, BY_ID["F02"]["plant"])  # planted harness bug: the revert skipped
        check("planted bug: a skipped revert is caught", bool(revert_mismatch(wt, snap)))
        revert(wt, snap)

        paths = [p for c in CASES for p, _ in c["paths"]]
        cls = classify(ctx.ps, ctx.base, ctx.today["green"], paths)
        for case in CASES:
            for p, claim in case["paths"]:
                check(f"C0456 {case['id']} {p} is {claim}", cls[p] == claim, f"derived {cls[p]}")
        check("C0456 planted bug: a wrong claim is caught", cls[CD9C] != "trigger")
    finally:
        wt_remove(wt)
        ctx.close()
    check("main tree: worktree list and status unchanged", main_state() == before)
    print(f"SELFTEST {'FAIL ' + str(len(fails)) if fails else 'OK'}")
    return 1 if fails else 0


def main():
    if "--self-test" in sys.argv[1:2] or "--list" in sys.argv[1:2]:
        ap = argparse.ArgumentParser(prog="falsify.py")
        ap.add_argument("--self-test", action="store_true")
        ap.add_argument("--list", action="store_true")
        ap.add_argument("--scratch")
        a = ap.parse_args()
        if a.list:
            for c in CASES:
                print(f"{c['id']}\t{c['cls']}\t{c['tier']}\t{c['sel']}\t{c['why']}")
            return 0
        return self_test(a)
    ap = argparse.ArgumentParser(prog="falsify.py", description=__doc__.split("\n\n")[0])
    sub = ap.add_subparsers(dest="cmd", required=True)
    s = sub.add_parser("select")
    s.add_argument("case")
    s.add_argument("--scratch", required=True)
    s.add_argument("--green")
    s.add_argument("--out")
    r = sub.add_parser("run")
    r.add_argument("case")
    r.add_argument("--volume", required=True)
    r.add_argument("--volume2")
    r.add_argument("--scratch", required=True)
    r.add_argument("--green")
    r.add_argument("--out")
    r.add_argument("--log", help="the log column: the run.sh log name of this run")
    r.add_argument("--dry-run", action="store_true")
    sub.add_parser("triggers-check")
    a = ap.parse_args()
    return {"select": cmd_select, "run": cmd_run, "triggers-check": cmd_triggers_check}[a.cmd](a)


if __name__ == "__main__":
    sys.exit(main())
