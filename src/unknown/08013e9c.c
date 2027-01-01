#include "ffta/unsigned_types.h"
extern u32 DecodeRecordPayload(void *, const void *);
extern u16 ExpandRecordA(void *, const void *);
extern u16 ExpandRecordB(void *, const void *);

u16 SceneTaskDependency_00013E9C(void *destination, const u8 *bank,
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
        result = ExpandRecordA(destination, cursor);
    else
        result = ExpandRecordB(destination, cursor);
    if (!compressed && result > 511)
        result -= 512;
    return result;
}
