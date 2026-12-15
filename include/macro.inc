# macro.inc -- label macros for splat 0.50.0 asm output (asm/us/<bin>/*.s), hand-edited.

# Evaluated once, as splat's own macro.inc: an overlay .s gets it from the Makefile's prefix and from its own
# `.include` (T21.c6).
.ifndef _MACRO_INC_GUARD
.internal _MACRO_INC_GUARD
.set _MACRO_INC_GUARD, 1

.macro glabel label
    .global \label
    .type \label, @function
    \label:
.endm

.macro endlabel label
    .size \label, . - \label
.endm

# Global, as splat's own macro.inc (written by `make split`): a standalone rodata piece (e.g. data/10068.rodata.s,
# jtbl_80010068) names a C unit's jump-table labels across objects; a local jlabel failed the link after `mx.sh sync`
# restored this file and a unit rebuilt (T21.c6).
.macro jlabel label
    .global \label
    \label:
.endm

.macro dlabel label
    .global \label
    \label:
.endm

.macro enddlabel label
    .size \label, . - \label
.endm

.macro nonmatching label, size=1
    .global \label\().NON_MATCHING
    .type \label\().NON_MATCHING, @object
    .size \label\().NON_MATCHING, \size
    \label\().NON_MATCHING:
.endm

.macro alabel label
    .global \label
    \label:
.endm

.endif
