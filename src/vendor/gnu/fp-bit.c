/* libgcc fp-bit.o (IEEE single emulation), [0x081439C8, 0x0814435C).
 * GNU libgcc source reuse: pret/agbcc da598c1d918402c42c0c0d7128ba14567f3175e9,
 * libgcc/Makefile target fp-bit.o; original FSF notices and the libgcc
 * linking exception are retained in the included source.
 * Built like dp-bit.o: old_agbcc -O2, one compilation unit, interworking.
 * Adaptation: the NaN storage is external (IWRAM 0x03005E68). */
#define FLOAT
#define FLOAT_BIT_ORDER_MISMATCH
#define FP_BIT_NAN_STORAGE gFpBitNan
#include "abi/vendor/gnu/agbcc-da598c1d9184/fp-bit-base.c"
