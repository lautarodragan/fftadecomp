#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080CBCE0.c; SHA256 f0e5becb3783812afe433e5b786a7a5eccbe745fc4f340ce6bf4c98b59861b42; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

/* Complete [0x080CBCE0, 0x080CBD34): 84 bytes, 39 instructions, including
 * the literal pool.
 *
 * Compacts the five-entry halfword table at 0x02001F30 the way
 * CompactLawCards compacts the 20-entry table at 0x02001F3C: each zero slot
 * takes the first non-zero entry after it, and that entry is cleared.  It
 * then returns func_080CC7CC's count of the non-zero entries, narrowed to a
 * byte.
 *
 * The slot address is taken at the top of the inner loop body, as in
 * CompactLawCards: the ROM forms it in the inner loop's preheader from the
 * inner loop's own load of the table address (r4), not from the outer one
 * (r7).  Indexing the slot inside the `if` reuses the outer base instead and
 * compiles to 88 bytes.
 */
extern u16 data_02001F30[];
extern u32 func_080CC7CC(void);

u8 func_080CBCE0(void)
{
    u8 index;
    u8 next;

    for (index = 0; index < 5; index++) {
        if (data_02001F30[index] == 0) {
            for (next = index + 1; next < 5; next++) {
                u16 *slot = &data_02001F30[index];

                if (data_02001F30[next] != 0) {
                    *slot = data_02001F30[next];
                    data_02001F30[next] = 0;
                    break;
                }
            }
        }
    }
    return func_080CC7CC();
}
