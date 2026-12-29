/* libgcc dp-bit.o (IEEE double emulation), [0x08142BE8, 0x081439C8).
 * GNU libgcc source reuse: pret/agbcc da598c1d918402c42c0c0d7128ba14567f3175e9,
 * libgcc/Makefile target dp-bit.o; original FSF notices and the libgcc
 * linking exception are retained in the included source.
 * The original toolchain built this library object with old_agbcc (the
 * same pinned agbcc tree, `make old`, -DOLD_COMPILER) at -O2, as one
 * compilation unit; the game links it with -mthumb-interwork.  All 20
 * functions match only that build.
 * Adaptation: the NaN storage is external (IWRAM 0x03005E50). */
#define FLOAT_BIT_ORDER_MISMATCH
#define FLOAT_WORD_ORDER_MISMATCH
#define FP_BIT_NAN_STORAGE gDpBitNan
#include "abi/vendor/gnu/agbcc-da598c1d9184/fp-bit-base.c"
