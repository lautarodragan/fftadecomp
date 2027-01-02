#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080CC300.c; SHA256 b978f04ded71cb920cb7185aaf6d22b8f2365f6ae7903269485f2e63a644a4c3; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

/* Complete [0x080CC300, 0x080CC348): 72 bytes, 34 instructions, one literal word.
 *
 * Compacts the 20-entry byte list at 0x02002E64 the way func_080CC2B4
 * compacts its halfword table: each zero slot takes the first non-zero
 * entry after it, and that entry is cleared.  func_080CCA54 counts the
 * non-zero entries of the same list.
 *
 * The list is a member of the state block at 0x02000000, as
 * func_0805262C reads it (g_state_02000000.values[item]); it ends where
 * the 16-byte records at 0x2E78 begin (func_080CCBC4).  The literal word
 * is g_state_02000000 + 0x2E64.  Read through a separate data_02002E64
 * symbol instead, the inner loop copies the outer loop's base register
 * where the ROM reloads the literal (62/72 bytes).
 */
typedef struct {
    u8 unknown_0000[0x2E64];
    u8 values[20];
} ValueState;

extern ValueState g_state_02000000;

void func_080CC300(void)
{
    u8 index;
    u8 next;

    for (index = 0; index < 20; index++) {
        if (g_state_02000000.values[index] == 0) {
            for (next = index + 1; next < 20; next++) {
                if (g_state_02000000.values[next] != 0) {
                    g_state_02000000.values[index] = g_state_02000000.values[next];
                    g_state_02000000.values[next] = 0;
                    break;
                }
            }
        }
    }
}
