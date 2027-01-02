#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit f6df61ff17768901c47265fab4b261ca541e802c; src/08046854.c; original SHA256 a474029f47d33715cb102f20ad939229b3467deacfae7aab6c4dc5829aaa9cd7; original notices retained; no additional license grant. Local adaptation: hex dump removed from a comment. */

typedef struct {
    u8 unknown_00[0x2A];
    u8 gains[16];
} Object08046854;

typedef struct {
    u8 unknown_0000[0x21B4];
    u8 slots[16][2];
} State08046854;

extern State08046854 g_state_02000000;

/* 0x08046854..0x08046910, 188 bytes.
 */
void func_08046854(Object08046854 *object, u16 *flags, u8 index, u16 mask,
                   u8 extra)
{
    u8 level = g_state_02000000.slots[index][0];
    u8 exp;
    u8 current;

    if (level > 98) {
        g_state_02000000.slots[index][1] = 0;
        return;
    }

    /* exp starts as the gain: the ROM reads the stored byte first (ldrb r1
     * at 0x080468AC), then loads the gain into r2 (0x080468B4), the register
     * that holds exp through the store at 0x080468FA, and adds stored + gain
     * (adds r1, r1, r2). */
    current = g_state_02000000.slots[index][1];
    exp = object->gains[index];
    exp = current + exp;
    if (exp > 99) {
        exp %= 100u;
        level++;
        *flags |= mask;
    }
    if (extra != 0) {
        level += extra;
        *flags |= mask;
    }
    if (level > 98) {
        level = 99;
        exp = 0;
    }
    g_state_02000000.slots[index][0] = level;
    g_state_02000000.slots[index][1] = exp;
}
