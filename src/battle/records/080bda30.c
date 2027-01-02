#include "abi/upstream/shubshub/headers-6765b013491ac075-raw/ffta.h" /* Source reuse: shubshub/fftadecomp a36df49823c136dff16ff4dca748caa6d83a113d, src/080BDA30.c; original notices retained, no additional license grant. Local adaptation: hex dump removed from a comment. */

typedef struct {
    u8 x;
    u8 y;
    u8 unknown_02[2];
} BattleTileBiasRecord;

extern void *CopyBytesForward(void *destination, const void *source, u32 size) __asm__("func_081443FC");

/* Complete target: [0x080BDA30, 0x080BDAFA), 202 bytes.
 */
void SortBattleTilesByAbsoluteAxisDifference(BattleTileBiasRecord *records, s32 count, u8 reference_x, u8 reference_y) __asm__("func_080BDA30");
void SortBattleTilesByAbsoluteAxisDifference(BattleTileBiasRecord *records, s32 count, u8 reference_x, u8 reference_y)
{
    s32 i;
    s32 j;
    /* The ROM computes count - 1 once, ahead of i = 0 (0x080BDA4A), and reloads
     * it from sp+0x10 for the outer bottom test (0x080BDAE4). */
    s32 last = count - 1;

    for (i = 0; i < last; i++) {
        s32 dx, dy, score;

        dx = records[i].x - (s8)reference_x;
        if (dx < 0)
            dx = -dx;
        dy = records[i].y - (s8)reference_y;
        if (dy < 0)
            dy = -dy;
        score = dx - dy;

        for (j = i + 1; j < count; j++) {
            s32 ndx, ndy, nscore;

            ndx = records[j].x - (s8)reference_x;
            if (ndx < 0)
                ndx = -ndx;
            ndy = records[j].y - (s8)reference_y;
            if (ndy < 0)
                ndy = -ndy;
            nscore = ndx - ndy;

            if (score < nscore) {
                BattleTileBiasRecord temp;

                CopyBytesForward(&temp, &records[i], sizeof(temp));
                CopyBytesForward(&records[i], &records[j], sizeof(temp));
                CopyBytesForward(&records[j], &temp, sizeof(temp));
                score = nscore;
            }
        }
    }
}
