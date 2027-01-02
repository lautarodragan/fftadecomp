/* 0x08142D34 __unpack_d */
/* 0x08143080 __adddf3 */
/* 0x081430B4 __subdf3 */
/* 0x081430F0 __muldf3 */
/* 0x0814339C __divdf3 */
/* 0x08143528 __fpcmp_parts_d */
/* 0x0814362C __cmpdf2 */
/* 0x0814365C __eqdf2 */
/* 0x081436AC __nedf2 */
/* 0x081436FC __gtdf2 */
/* 0x0814374C __gedf2 */
/* 0x0814379C __ltdf2 */
/* 0x081437EC __ledf2 */
/* 0x0814383C __floatsidf */
/* 0x081438BC __fixdfsi */
/* 0x08143930 __negdf2 */
/* 0x08143958 __make_dp */
/* 0x08143980 __truncdfsf2 */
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
