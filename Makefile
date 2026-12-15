# make-format.snippet.mk — appended to the project's Makefile by decomp-architect (install.py S9).
# `make format` rewrites every C source and header under src/ with the tracked .clang-format; `make format-check`
# is the same run in dry mode with warnings as errors (a CI-able check, no game bytes needed). Dotfiles under src/
# are excluded so a tool's live probe file is never formatted into the tree.

.PHONY: format format-check split build build-bins clean extract fleet-all check check-all scratch-check ghidra-import ghidra-import-overlays ghidra-export ghidra-roundtrip ghidra-mirror ghidra-mcp-start ghidra-mcp-stop redux-smoke redux-loads loadmap boundaries toolchain-check health tools-health fleet fleet-quick expected probe-ladder dumps strings-check badges

# Extractor (tools/mmx6/, stdlib only). CUE defaults to the container's disc volume (us; other versions read
# config/<v>/cue.txt, see extract below); on the Mac pass CUE=<path>.
PYTHON ?= python3
CUE ?= /disc/Mega Man X6 (USA) (v1.1).cue
SCRATCH_CAP_GB ?= 25
SCRATCH_WARN_GB ?= 20
# Toolchain pins (container; docs/ops/mmx6-hosts.md Pins): `make toolchain-check` fails on drift.
SPLAT_PIN ?= 0.50.0
BINUTILS_PIN ?= 2.42
CPP_PIN ?= 12.4.0
# Candidate cc1 set (decompals/old-gcc 0.17 + 0.9 for plain 2.7.2) at /opt/cc/<name>/cc1; maspsx pinned by commit.
OLDGCC_PIN ?= 0.17
CC1_SET ?= 2.7.2 2.7.2-psx 2.7.2-cdk 2.6.3-psx 2.8.0-psx 2.8.1-psx 2.91.66-psx 2.95.2-psx
MASPSX_PIN ?= 7686f845a181700534c83c0419183e38aeb3e49c
# Decompile scaffold and differ (/opt/m2c, /opt/asm-differ), pinned by commit.
M2C_PIN ?= 708d2d2cb2698f091a92492b328f73b24209f72d
ASMDIFFER_PIN ?= 0dd09af8f8008f1f880327cf0aca3b26d2562ea2
# Permuter (/opt/decomp-permuter), pinned by commit; run through tools/mmx6/permute.py.
PERMUTER_PIN ?= 059609d4aec73eb0650726772954e1ad575825f8
# cc1 2.95.2-psx source at /opt/gcc-2.95.2-src (docs/ops/compiler-pin.md ## Source): GNU tarball sha256, staged-tree
# digest, old-gcc patch count.
GCCSRC_SHA ?= 064e1cb06ea5d2f4a07ec46c1c64d771f74d04f404b6a6766bca2477f7d72482
GCCSRC_TREE ?= 8d8a1a5be69d98ae9921359eb356de36d7689f37c854bef29c6f77737e59781e
GCCSRC_PATCHES ?= 3

# The version axis (3.3 T37, docs/ops/multi-version.md items 3, 7, 8): VERSION selects the build target (us only
# today), BUILD_ROOT moves every build output (a self-test ladder builds in its own tree). Outputs go under
# B = $(BUILD_ROOT)/$(VERSION)/, the medium's files under extracted/$(VERSION)/, asm-differ's baseline under
# expected/$(VERSION)/. Both exported, so tools (tools/mmx6/paths.py, same defaults) and sub-makes agree.
VERSION ?= us
BUILD_ROOT ?= build
export VERSION BUILD_ROOT
B := $(BUILD_ROOT)/$(VERSION)
EXTRACTED := extracted/$(VERSION)
EXPECTED := expected/$(VERSION)
# Address-bound config (yamls, symbols, carves, registry, loadmap, boundaries, ...) per version (3.3 T37.c3); shared
# config (names, units, layout, triples, check.*.sha, medium.sha1, ...) stays in config/.
CONFIG_V := config/$(VERSION)
# The version registry, config/versions.tsv (`version serial triple`; serial joins config/discs.tsv, whose fixed
# header psxd_publish.py owns): a VERSION with no row stops make before any rule runs. VERSION_UC names the build's
# version for C (`-DVERSION=VER_<UC>`, include/mmx6/version.h).
VERSION_ROW := $(shell awk -F'\t' -v v='$(VERSION)' '!/^\#/ && $$1 == v { print $$2, $$3 }' config/versions.tsv)
ifeq ($(VERSION_ROW),)
$(error VERSION '$(VERSION)' has no row in config/versions.tsv (the version registry))
endif
VERSION_TRIPLE := $(word 2,$(VERSION_ROW))
# The main program's key is `main` (3.3 T38; was its disc file name): src/main/, $(ASM)/main/, $(CONFIG_V)/main.yaml.
# MAIN_EXE = its disc file name (the serial's executable in config/discs.tsv), the name of the final binary $(B)/<exe>
# and of config/check.<exe>.sha; tools/mmx6/paths.py derives it the same way (the one mapping).
MAIN := main
MAIN_EXE := $(shell awk -F'\t' -v s='$(word 1,$(VERSION_ROW))' '!/^\#/ && $$2 == s { print $$3 }' config/discs.tsv)
ifeq ($(MAIN_EXE),)
$(error VERSION '$(VERSION)': its serial has no executable in config/discs.tsv)
endif
# splat's output per version (3.3 T38): INCLUDE_ASM folders are version-neutral (`<bin>/nonmatchings/<tu>`), gas finds
# them through -I$(ASM).
ASM := asm/$(VERSION)
export MAIN MAIN_EXE
VERSION_UC := $(shell echo '$(VERSION)' | tr a-z A-Z)
# Every version fleet-all gates, one per step.
VERSIONS ?= us
# Every registry row, the versions check-all hashes (EU and JP never run the fleet, so VERSIONS stays us).
REGISTRY_VERSIONS := $(shell awk -F'\t' '!/^\#/ && NF >= 3 && $$1 != "version" { print $$1 }' config/versions.tsv)

# us: CUE (above) and config/medium.sha1. Any other version (3.5b T1): its cue path from $(CONFIG_V)/cue.txt (a CUE
# on the command line or in the environment still overrides), its medium from $(CONFIG_V)/medium.sha1; a missing
# file stops extract, never the US CUE default.
extract:
ifeq ($(VERSION),us)
	$(PYTHON) tools/mmx6/extract.py --cue "$(CUE)" --out $(EXTRACTED) --manifest manifest/$(VERSION).jsonl --medium config/medium.sha1
else
	@test -f $(CONFIG_V)/medium.sha1 || { echo "extract: VERSION $(VERSION) has no $(CONFIG_V)/medium.sha1"; exit 1; }
	@cue='$(CUE)'; if [ '$(origin CUE)' = file ]; then \
	  test -f $(CONFIG_V)/cue.txt || { echo "extract: VERSION $(VERSION) has no $(CONFIG_V)/cue.txt"; exit 1; }; \
	  cue="$$(head -n 1 $(CONFIG_V)/cue.txt)"; fi; \
	echo "$(PYTHON) tools/mmx6/extract.py --cue \"$$cue\" --out $(EXTRACTED) --manifest manifest/$(VERSION).jsonl --medium $(CONFIG_V)/medium.sha1"; \
	$(PYTHON) tools/mmx6/extract.py --cue "$$cue" --out $(EXTRACTED) --manifest manifest/$(VERSION).jsonl --medium $(CONFIG_V)/medium.sha1
endif

# All-asm build (container): `make split build` → splat config/us/<bin>.yaml → $(ASM)/<bin>/, assemble every .s, link
# with the splat ld script, objcopy → $(B)/$(MAIN_EXE) (bin main) or $(B)/rock/NN.bin (bin rock_NN), then the hash gate
# $(CHECK_DIR)/check.<bin>.sha (its paths spell build/; CHECK maps that prefix to $(B)/, the files stay as they are).
# BINS = every config/us/*.yaml. `clean` removes $(B) only: never extracted/ or $(ASM).
BINS ?= $(patsubst $(CONFIG_V)/%.yaml,%,$(wildcard $(CONFIG_V)/*.yaml))
EXE_BINS := $(filter-out rock_%,$(BINS))
ROCK_BINS := $(filter rock_%,$(BINS))
BIN_OUTS := $(patsubst $(MAIN),$(B)/$(MAIN_EXE),$(EXE_BINS)) $(patsubst rock_%,$(B)/rock/%.bin,$(ROCK_BINS))
# The check lists per version (3.5b T1): us keeps config/check.<prog>.sha (psxd_publish.py globs config/check.*.sha,
# so no other version's list may land there); any other version's are $(CONFIG_V)/check.<prog>.sha.
CHECK_DIR := $(if $(filter us,$(VERSION)),config,$(CONFIG_V))
CHECK = sed 's|  build/|  $(B)/|' $(CHECK_DIR)/check.$(1).sha | sha1sum -c -
AS_SHIM ?=
AS := $(AS_SHIM) mipsel-linux-gnu-as
LD := mipsel-linux-gnu-ld
OBJCOPY := mipsel-linux-gnu-objcopy
NM := mipsel-linux-gnu-nm
ASFLAGS := -EL -march=r3000 -mtune=r3000 -mabi=32 -no-pad-sections -G0 -Iinclude -I$(ASM)
# Overlays are one asm TU each, so their data words reach gas as instructions; rabbitizer's R3000GTE category
# decodes some as MIPS II/III ops (dsll32, tge, ll, sync, sdc1 ...) that -march=r3000 rejects. r4000 only widens
# the accepted set: same encodings under `.set noreorder`, and the sha1 gate checks every overlay byte (T5.c1).
# -mno-fix-loongson3-llsc: this binutils build otherwise inserts a `sync` before every `ll` (rock_03 +0xE488).
$(B)/$(ASM)/rock_%.o: ASFLAGS := $(subst -march=r3000,-march=r4000,$(ASFLAGS)) -mno-fix-loongson3-llsc
# C compiler triple: one row of config/triples.txt (`<name> | cc1: ... | cflags: ... | maspsx: ...`) sets CC1,
# CFLAGS, MASPSX_FLAGS; an unknown TRIPLE stops make before any rule runs.
# The pin (phase 1.4 T7, docs/ops/compiler-pin.md); was gcc2.7.2-aspsx2.86 (T6.1), gcc2.7.2-aspsx2.56 before
# (row collapsed in T6.1: aspsx 2.56-2.86 one -G0 class).
# The literal stays (bank, cards, draw, harness, plateau, repro and contract.sh read `TRIPLE ?= <name>`); a default
# that differs from the registry row's triple stops make. TRIPLE=<t> on the command line (the ladder) still selects.
TRIPLE ?= gcc2.95.2-psx-aspsx2.86
ifeq ($(origin TRIPLE),file)
ifneq ($(TRIPLE),$(VERSION_TRIPLE))
$(error TRIPLE ?= $(TRIPLE) differs from the $(VERSION) row of config/versions.tsv ($(VERSION_TRIPLE)))
endif
endif
TRIPLE_ROW = $(strip $(shell awk -F'|' -v t='$(1)' -v k='$(2): ' '{ n = $$1; gsub(/^ +| +$$/, "", n) } \
  n == t { for (i = 2; i <= NF; i++) { f = $$i; gsub(/^ +| +$$/, "", f); if (index(f, k) == 1) print substr(f, length(k) + 1) } }' \
  config/triples.txt))
TRIPLE_FIELD = $(call TRIPLE_ROW,$(TRIPLE),$(1))
CC1 := $(call TRIPLE_FIELD,cc1)
CFLAGS := $(call TRIPLE_FIELD,cflags)
MASPSX_FLAGS := $(call TRIPLE_FIELD,maspsx)
ifeq ($(CC1),)
$(error TRIPLE '$(TRIPLE)' has no row in config/triples.txt)
endif
CPP := mipsel-linux-gnu-cpp
# -nostdinc: cpp 12 otherwise injects stdc-predef.h, whose line markers old cc1 warns on ("unrecognized text").
CPPFLAGS := -nostdinc -undef -D__GNUC__=2 -DPSX -DVERSION=VER_$(VERSION_UC) -Iinclude
MASPSX := maspsx
# Per-unit triple (3.5b T7.c1, docs/ops/compiler-pin.md ## Per-unit triple (3.5b T7)): the objects UNIT_TRIPLE_OBJS
# compile under config/triples.txt row UNIT_TRIPLE, not the pin, then POST_MASPSX applies the ASPSX forms maspsx lacks
# (tools/mmx6/aspsx_post.py). Keyed on the object path through $(B) (C0505). JP main's JP-only unit func_jp_80012190
# (head and tail; US and EU never list them): gcc 2.7.2-psx stores through `lui $at` (C0626), the pin never does.
POST_MASPSX :=
UNIT_TRIPLE := gcc2.7.2-psx-aspsx2.86
UNIT_TRIPLE_OBJS := $(B)/src/main/func_jp_80012190.c.o $(B)/src/main/func_jp_80012190_tail.c.o
$(UNIT_TRIPLE_OBJS): CC1 := $(call TRIPLE_ROW,$(UNIT_TRIPLE),cc1)
$(UNIT_TRIPLE_OBJS): CFLAGS := $(call TRIPLE_ROW,$(UNIT_TRIPLE),cflags)
$(UNIT_TRIPLE_OBJS): MASPSX_FLAGS := $(call TRIPLE_ROW,$(UNIT_TRIPLE),maspsx)
$(UNIT_TRIPLE_OBJS): POST_MASPSX := | $(PYTHON) tools/mmx6/aspsx_post.py

# One stamp per binary, so `make -jN split` runs the splat processes in parallel.
# splat through tools/mmx6/splat_closure.py: a C unit's INCLUDE_ASM lines (and its defined names) are read over its
# #include "*.c" closure, so an L-B role file's INCLUDE_ASM gets its nonmatchings .s (2.4 T15.c1).
split: $(foreach b,$(BINS),$(B)/split/$(b).stamp)

$(B)/split/%.stamp: $(CONFIG_V)/%.yaml $(CONFIG_V)/symbols.%.txt
	$(PYTHON) tools/mmx6/splat_closure.py split $(CONFIG_V)/$*.yaml
	@mkdir -p $(dir $@) && touch $@

# A failed hash check deletes $(B)/<bin>, so a rerun cannot pass on a stale red output.
.DELETE_ON_ERROR:
# Objects reached only through pattern rules stay on disk (no intermediate cleanup), so reruns are incremental.
.SECONDARY:

# Sub-make after split, so the .s list is read once `split` has written it (also when both are goals under -j).
build: split
	$(MAKE) build-bins

build-bins: $(BIN_OUTS)

# Objects of one binary: every .s and every bin subsegment (asset .bin) splat wrote under $(ASM)/<bin>/, except
# $(ASM)/<bin>/nonmatchings/ (INCLUDE_ASM pulls those into their C unit), and exactly the C units config/c_units.txt
# lists for <bin> (src/<bin>/<tu>.c); other .c files under src/<bin>/ are role files a unit #includes (2.4 T4).
# A version's own C units (a shared unit carved for that version only) join from $(CONFIG_V)/c_units.manual.txt (3.5b T5).
O_FILES = $(patsubst %,$(B)/%.o,$(shell find $(ASM)/$(1) -path $(ASM)/$(1)/nonmatchings -prune -o \
  \( -name '*.s' -o -name '*.bin' \) -print 2>/dev/null) \
  $(patsubst %,src/$(1)/%.c,$(shell awk -v p='$(1)' '$$1 == p { print $$2 }' config/c_units.txt \
  $(wildcard $(CONFIG_V)/c_units.manual.txt))))

# An overlay's data words reach gas as code, so they reference D_<addr>/func_<addr> names splat counts as defined
# (inside the segment) but never labels, or j/jal targets outside RAM it never lists: $(B)/<bin>.provide.ld
# PROVIDEs every still-undefined such name at the address its name spells (exact; the sha1 gate checks the bytes).
# A C-side `D_<addr>_<suffix>` (a link-only second name for the same address, e.g. a flat view of a 2-D array
# a TU already declares, T33.c2) is PROVIDEd the same way.
# A named exe symbol (rename.py, T9.c1) is PROVIDEd at the address config/us/symbols.main.txt gives it, so overlay
# code that calls it by name links (C0251); same address as its func_/D_ spelling, byte-neutral.
# A named overlay-local symbol in config/us/symbols.<bin>.txt is PROVIDEd the same way, so its C name links (T2.c1, 2.4).
# $(CONFIG_V)/identity.main.txt and identity.<bin>.txt (symport, 3.5b T3/T4) join them; a name with a config row gets
# that address only (on EU a moved name's row differs from its spelling), its spelled address only when it has none.
# A version's splat names its auto symbols `D_<v>_<addr>`/`func_<v>_<addr>` (symport's symbol_name_format, 3.5b
# T4.c3), PROVIDEd the same way at the address they spell; no US-spelled name is ever defined by a version's asm.
# With SDK set (mk/sdk.mk), SDK_DROP_<bin> asm objects leave the link, SDK_OBJS_<bin> join it and SDK_LD_<bin> replaces
# the splat script; unset, all three are empty and the rule is the all-asm one.
.SECONDEXPANSION:
$(B)/%.elf: $$(filter-out $$(SDK_DROP_$$*),$$(call O_FILES,$$*)) $$(SDK_OBJS_$$*) $(B)/%.ld
	{ echo '/* generated by make: PROVIDE(<name> = <addr>) for undefined D_/func_ refs and named exe symbols */'; \
	  $(NM) -u $(filter %.o,$^) > $(B)/$*.undef.txt; \
	  awk -v u=$(B)/$*.undef.txt 'FILENAME != u { if ($$2 == "=" && $$3 ~ /^0x[0-9A-Fa-f]+;/) a[$$1] = substr($$3, 1, length($$3) - 1); next } \
	    $$1 != "U" { next } ($$2 in a) { print "PROVIDE(" $$2 " = " a[$$2] ");"; next } \
	    { n = $$2; if (n ~ /^D_/) s = substr(n, 3); else if (n ~ /^func_/) s = substr(n, 6); else next; if (s ~ /^(eu|jp)_/) s = substr(s, 4); h = substr(s, 1, 8); t = substr(s, 9); \
	      if (length(h) == 8 && h !~ /[^0-9A-F]/ && (t == "" || t ~ /^_[A-Za-z0-9_]*$$/)) print "PROVIDE(" n " = 0x" h ");" }' \
	    $(CONFIG_V)/symbols.main.txt $(wildcard $(CONFIG_V)/symbols.$*.txt) \
	    $(wildcard $(CONFIG_V)/identity.main.txt $(CONFIG_V)/identity.$*.txt) $(B)/$*.undef.txt | sort -u; \
	} > $(B)/$*.provide.ld
	$(LD) -o $@ -Map $(B)/$*.map -T $(or $(SDK_LD_$*),$(B)/$*.ld) \
	  -T $(B)/undefined_syms_auto.$*.txt -T $(B)/undefined_funcs_auto.$*.txt -T $(B)/$*.provide.ld \
	  --no-check-sections

$(B)/$(MAIN_EXE): $(B)/$(MAIN).elf
	$(OBJCOPY) -O binary $< $@
	$(call CHECK,$(MAIN_EXE))

$(B)/rock/%.bin: $(B)/rock_%.elf
	@mkdir -p $(dir $@)
	$(OBJCOPY) -O binary $< $@
	$(call CHECK,rock_$*)

$(B)/%.s.o: %.s include/macro.inc
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) -o $@ $<

# An overlay data word decodes as MIPS `ll`, which splat's GTE `ll` macro (include/gte_macros.inc, written by
# splat split) shadows: overlay sources get macro.inc first, then that macro is purged (assembler lines are +2).
$(B)/$(ASM)/rock_%.s.o: $(ASM)/rock_%.s include/macro.inc
	@mkdir -p $(dir $@)
	{ printf '.include "macro.inc"\n.purgem ll\n'; cat $<; } | $(AS) $(ASFLAGS) -o $@ --

# A bin subsegment (an overlay's 1-3 byte tail) as raw .data bytes.
$(B)/%.bin.o: %.bin
	@mkdir -p $(dir $@)
	printf '.section .data\n.incbin "%s"\n' $< | $(AS) $(ASFLAGS) -o $@ --

# A C unit: cpp | cc1 | maspsx | as (exe ASFLAGS). bash with pipefail, so a failing stage fails the rule (sh is dash).
# Per-unit cc1 flags: CFLAGS_<tu>, set target-specific by config/us/carve.<prog>.mk (tools/mmx6/carve.py opt carves).
# Per-unit triple: UNIT_TRIPLE_OBJS (above) set CC1, CFLAGS, MASPSX_FLAGS and a POST_MASPSX pass (empty elsewhere).
# cpp writes $(B)/<unit>.c.d (every file the unit #includes, -MP phony targets for each), included below, so a
# touched body or role file rebuilds its unit (C0232; 2.4 T4). The .d output does not change the preprocessed text.
$(B)/%.c.o: SHELL := /bin/bash
$(B)/%.c.o: .SHELLFLAGS := -o pipefail -c
$(B)/%.c.o: %.c include/common.h include/mmx6/types.h include/macro.inc
	@mkdir -p $(dir $@)
	$(CPP) $(CPPFLAGS) -MMD -MP -MT $@ -MF $(B)/$*.c.d $< | $(CC1) $(or $(CFLAGS_$(notdir $*)),$(CFLAGS)) | $(MASPSX) $(MASPSX_FLAGS) $(POST_MASPSX) | $(AS) $(ASFLAGS) -o $@ --

-include $(wildcard $(CONFIG_V)/carve.*.mk)
-include $(shell find $(B)/src -name '*.c.d' 2>/dev/null)
include mk/sdk.mk

# An overlay C unit (T5.c1) INCLUDE_ASMs the same data-as-code words: the overlay ASFLAGS above, and
# -DMMX6_OVERLAY makes include/common.h purge the GTE `ll` macro.
$(B)/src/rock_%.c.o: ASFLAGS := $(subst -march=r3000,-march=r4000,$(ASFLAGS)) -mno-fix-loongson3-llsc
$(B)/src/rock_%.c.o: CPPFLAGS += -DMMX6_OVERLAY

clean:
	rm -rf $(B)

# Every forced lib edge of config/us/boundaries.txt is a subsegment edge of its config/us/<bin>.yaml (container), then the
# tools-health chain (mk/tools-health.mk: each phase tool's --self-test and real run).
health:
	$(PYTHON) tools/mmx6/boundcheck.py
	$(MAKE) -s tools-health

include mk/tools-health.mk

# The clean fleet verification (container): last line `FLEET <ok> of <n>`, rc 0 only when every binary is green.
fleet:
	@MAKE="$(MAKE)" bash tools/mmx6/fleet.sh

# The quick fleet (container; never the gate): fleet.sh --quick, health cut to boundcheck + th-corpus th-ledger
# th-cookbook; last line `FLEET <ok> of <n> (quick)`.
fleet-quick:
	@MAKE="$(MAKE)" bash tools/mmx6/fleet.sh --quick

# Every version of VERSIONS, one fleet per step (rc 1 at the first red version; each its own `FLEET <ok> of <n>`).
fleet-all:
	@for v in $(VERSIONS); do echo "fleet-all: VERSION=$$v"; $(MAKE) --no-print-directory VERSION=$$v fleet || exit 1; done

# The hash gate alone (no clean, extract or build): every $(CHECK_DIR)/check.*.sha against $(B)/; `check: <prog> FAIL`
# per red list, last line `check: <k> of <n> green`, rc 0 only when k = n > 0. A version with no lists fails.
check:
	@set -- $(sort $(wildcard $(CHECK_DIR)/check.*.sha)); \
	if [ $$# -eq 0 ]; then echo "check: VERSION $(VERSION) has no check lists ($(CHECK_DIR))"; exit 1; fi; \
	n=0; k=0; for f in "$$@"; do n=$$((n+1)); p=$${f##*/check.}; p=$${p%.sha}; \
	  if sed 's|  build/|  $(B)/|' "$$f" | sha1sum -c --status - 2>/dev/null; then k=$$((k+1)); \
	  else echo "check: $$p FAIL"; fi; done; \
	echo "check: $$k of $$n green"; [ $$k -eq $$n ]

# One `check` per config/versions.tsv row (mmx5-dev mk/fleet.mk:82-85); the foreach expands at make time, so
# `make -n check-all` names every version. Last line `check-all: <k> of <n> versions green (<list>)`, rc 0 only when all are.
check-all:
	@n=$(words $(REGISTRY_VERSIONS)); k=0; i=0; g=; echo "PROGRESS: versions 0/$$n"; \
	$(foreach v,$(REGISTRY_VERSIONS),if $(MAKE) --no-print-directory check VERSION=$(v); then k=$$((k+1)); g="$$g, $(v)"; else echo "check-all: $(v) FAIL"; fi; i=$$((i+1)); echo "PROGRESS: versions $$i/$$n"; ) \
	echo "check-all: $$k of $$n versions green ($${g#, })"; [ $$k -eq $$n ]

# asm-differ baseline: $(EXPECTED)/<path under $(B)> of every build output.
expected: build
	rm -rf $(EXPECTED) && mkdir -p $(EXPECTED) && cp -R $(B)/. $(EXPECTED)/

# The triple ladder (container): every config/probes.txt row under every config/triples.txt row; rc 0 only on a
# unique `PIN <triple> <k> of <k>`.
probe-ladder:
	$(PYTHON) tools/mmx6/probe.py --ladder

# Per-pass cc1 dumps of one C unit (container; tools/mmx6/dumps.py splices the C rule's dry-run recipe, adds -da):
# `make dumps PROG=<prog> TU=<tu>` -> $(B)/dumps/<prog>/<tu>/<tu>.<suffix>, `.text` checked against the built object.
dumps:
	$(PYTHON) tools/mmx6/dumps.py --tu $(PROG)/$(TU)

toolchain-check:
	sh tools/mmx6/toolchain_check.sh "$(SPLAT_PIN)" "$(BINUTILS_PIN)" "$(CPP_PIN)" "$(CC1_SET)" "$(MASPSX_PIN)" \
	  "$(M2C_PIN)" "$(ASMDIFFER_PIN)" "$(GCCSRC_SHA)" "$(GCCSRC_TREE)" "$(GCCSRC_PATCHES)" "$(PERMUTER_PIN)"

scratch-check:
	$(PYTHON) tools/mmx6/scratch.py --root .run --cap-gb $(SCRATCH_CAP_GB) --warn-gb $(SCRATCH_WARN_GB)

# Static oracle (Mac-only, docs/ops/oracles.md): headless Ghidra + psx_ldr import of the exe into ghidra/mmx6.
GHIDRA_HOME ?= $(HOME)/ghidra_12.1.3_PUBLIC

ghidra-import:
	GHIDRA_HOME="$(GHIDRA_HOME)" bash tools/mmx6/ghidra/import.sh --program $(MAIN_EXE)

# Every `code` member of config/us/loadmap.txt as raw program rock_NN at its loadmap base (one JVM per base group).
ghidra-import-overlays:
	GHIDRA_HOME="$(GHIDRA_HOME)" bash tools/mmx6/ghidra/import.sh --member all

# Annotation export (read-only) to config/ghidra/<program>.jsonl, and its round trip into .run/ghidra/rebuild/;
# both cover main + every code member of config/us/loadmap.txt.
ghidra-export:
	GHIDRA_HOME="$(GHIDRA_HOME)" bash tools/mmx6/ghidra/export.sh --all

ghidra-roundtrip:
	GHIDRA_HOME="$(GHIDRA_HOME)" bash tools/mmx6/ghidra/roundtrip.sh

# Symbol mirror: renames + alias plate comments into ghidra/mmx6 (backup first), then export --all.
ghidra-mirror:
	GHIDRA_HOME="$(GHIDRA_HOME)" bash tools/mmx6/ghidra/mirror.sh

# GhidrAssistMCP server (headless, detached) on ghidra/mmx6; stop saves, releases the lock, proves a read-only reopen.
ghidra-mcp-start:
	GHIDRA_HOME="$(GHIDRA_HOME)" bash tools/mmx6/ghidra/mcp_start.sh

ghidra-mcp-stop:
	GHIDRA_HOME="$(GHIDRA_HOME)" bash tools/mmx6/ghidra/mcp_stop.sh

# Runtime oracle (Mac-only, docs/ops/oracles.md): PCSX-Redux headless + repo Lua. REDUX_CUE is the host disc
# path (not CUE, whose default is the container's). Smoke: RAM dumps at 3 moments → .run/redux/smoke/.
REDUX ?= $(HOME)/Applications/PCSX-Redux.app/Contents/MacOS/PCSX-Redux
BIOS ?= /Users/ThinkPad/GameInputs/megaman-x6/SCPH1001.BIN
REDUX_CUE ?= /Users/ThinkPad/GameInputs/megaman-x6/Mega Man X6 (USA) (v1.1).cue

redux-smoke:
	REDUX="$(REDUX)" BIOS="$(BIOS)" REDUX_CUE="$(REDUX_CUE)" bash tools/mmx6/redux/run.sh tools/mmx6/redux/smoke.lua --timeout 240

# Overlay load captures: loads.lua once per pad schedule tools/mmx6/redux/inputs/*.lua → .run/redux/loads/<run>.jsonl.
redux-loads:
	for f in tools/mmx6/redux/inputs/*.lua; do \
	  MMX6_INPUTS="$$PWD/$$f" REDUX="$(REDUX)" BIOS="$(BIOS)" REDUX_CUE="$(REDUX_CUE)" \
	    bash tools/mmx6/redux/run.sh tools/mmx6/redux/loads.lua --timeout 600 || exit 1; \
	done

# Member -> base map (Mac-only: exe + members + captures + smoke dumps) → config/us/loadmap.txt; rc 1 on a failed control.
loadmap:
	$(PYTHON) tools/mmx6/loadmap.py --out $(CONFIG_V)/loadmap.txt

# Forced boundaries (jump tables, PsyQ objects, -O0 candidates, missed func starts) per program → config/us/boundaries.txt.
boundaries:
	$(PYTHON) tools/mmx6/boundaries.py --out $(CONFIG_V)/boundaries.txt --psyq-dir "$(GHIDRA_HOME)/Ghidra/Extensions/ghidra_psx_ldr/data/psyq"

# M16 game-string gate (docs/strings.md): glossed short strings only, no dialogue in tracked files.
strings-check:
	$(PYTHON) tools/mmx6/gamestr.py check

# README badges (docs/badges/*.json, shields.io endpoints): named functions, finished files and functions, debt,
# data in C (refreshes config/us/data_bytes.tsv from $(B)/*.map: run after a build, in the container).
badges:
	$(PYTHON) tools/mmx6/badges.py --maps

format:
	find src -type f \( -name '*.c' -o -name '*.h' \) -not -name '.*' -print0 | xargs -0 -r clang-format -i --style=file

format-check:
	find src -type f \( -name '*.c' -o -name '*.h' \) -not -name '.*' -print0 | xargs -0 -r clang-format --dry-run --Werror --style=file
