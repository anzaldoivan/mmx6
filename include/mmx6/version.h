/* mmx6/version.h -- the build versions as ordered numbers (docs/ops/multi-version.md item 5).
 * The build passes -DVERSION=VER_<X> (Makefile CPPFLAGS, from VERSION); C compares with `#if VERSION >= VER_US`,
 * never `#ifdef VERSION_*` (tools/mmx6/stylecheck.py refuses it). Numbers leave gaps of 10 so a version measured
 * older or newer than another takes a number between or around them. */
#ifndef MMX6_VERSION_H
#define MMX6_VERSION_H

/* Measured order (3.5b T2, docs/ops/multi-version.md "Lineage and the VER_ numbers"): US is never the odd one out,
 * so JP below and EU above; tests compare VERSION with VER_US only (`<` JP, `>` EU). */
#define VER_JP 10
#define VER_US 20
#define VER_EU 30

#ifndef VERSION
#error "VERSION is undefined: the build passes -DVERSION=VER_<X> (Makefile CPPFLAGS)"
#endif

#endif
