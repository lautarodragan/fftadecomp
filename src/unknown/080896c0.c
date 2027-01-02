/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: c803ae6c4b19755e65d4b2e8202e99b71973da43
 * Original file: src/080896C0.c
 * Original SHA-256: 523cebf991edc1cae495d6dc49cc12593e450f6ac802f071e27a81a6629d3743
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "ffta.h"

extern u8 data_08393D44[];
extern s32 func_081426B8(s32 numerator, s32 divisor);

/* Complete [0x080896C0, 0x08089748): 136 bytes, 65 instructions.
 */
void func_080896C0(void *buffer, u16 first, u16 second, u16 third)
{
    s32 denominator = first;
    u16 *output = buffer;
    const u8 *tiles;
    u32 tile;
    u16 value;
    u16 index;
    u16 base;
    u16 i;

    if (second == 0)
        value = 0;
    else if (first <= second)
        value = 28;
    else
        value = func_081426B8(second * 27, denominator) + 1U;

    index = value * 7;
    base = 0xE000;
    if (third == 0)
        base = 0xD000;

    *output++ = base + 0x58;
    i = 0;
    tiles = data_08393D44;
    tile = base + 0x58;
    for (; i < 7; i++, index++) {
        *output++ = *(const u8 *)(index + (u32)tiles) + tile;
    }
    *output = base + 0x458;
}
