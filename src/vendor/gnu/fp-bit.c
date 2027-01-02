/* 0x08143A84 __unpack_f */
/* 0x08143C84 __addsf3 */
/* 0x08143CB4 __subsf3 */
/* 0x08143CEC __mulsf3 */
/* 0x08143E54 __divsf3 */
/* 0x08143F44 __fpcmp_parts_f */
/* 0x0814402C __cmpsf2 */
/* 0x08144058 __eqsf2 */
/* 0x081440A4 __nesf2 */
/* 0x081440F0 __gtsf2 */
/* 0x081441D4 __lesf2 */
/* 0x08144220 __floatsisf */
/* 0x08144280 __fixsfsi */
/* 0x081442EC __negsf2 */
/* 0x08144314 __make_fp */
/* 0x0814432C __extendsfdf2 */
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
