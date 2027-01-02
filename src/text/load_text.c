/* 0x08013E9C LoadText */
#include "ffta/unsigned_types.h"
extern u32 DecodeRecordPayload(void *, const void *);
extern u16 ExpandCompactText(void *, const void *);
extern u16 ExpandText(void *, const void *);

u16 LoadText(void *destination, const u8 *bank,
    void *scratch, u16 index, u8 *out_a, u8 *out_b)
{
    const u8 *cursor = bank + index * 2;
    const u8 *entry = bank + *(const u16 *)cursor;
    u32 alternate;
    u32 compressed;
    u16 result;

    if (out_b)
        *out_b = (*(const u16 *)entry & 240) >> 4;
    if (out_a)
        *out_a = 0;
    alternate = *(const u16 *)entry & 1;
    compressed = (*(const u16 *)entry & 2) >> 1;
    cursor = entry + 2;
    if (compressed) {
        DecodeRecordPayload(scratch, cursor);
        cursor = scratch;
    }
    if (alternate)
        result = ExpandCompactText(destination, cursor);
    else
        result = ExpandText(destination, cursor);
    if (!compressed && result > 511)
        result -= 512;
    return result;
}
