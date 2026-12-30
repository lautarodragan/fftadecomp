#include "ffta/unsigned_types.h"
extern u8 EwramSceneState[];
extern const u8 *LookupSceneScriptRecord(u32);
extern u32 UnsignedRemainder(u32,u32);

u32 RemapSceneTextVariant(u32 incoming) __asm__("Remaining38_00009A90");
u32 RemapSceneTextVariant(u32 incoming)
{
    u32 code = (u16)incoming;
    u32 original = code;
    register u8 *root __asm__("r5");
    u32 offset;
    const u8 *record;
    u32 address;
    u32 low_mask = 255;
    if ((code & low_mask) > 239) {
        u32 difference = code - 240;
        register u32 return_mask __asm__("r1") = 255;
        return difference & return_mask;
    }
    root = EwramSceneState;
    offset = 0x2192;
    address = (u32)root + offset;
    record = LookupSceneScriptRecord(*(u16 *)address);
    if (record[2] == 61) {
        register u32 count __asm__("r1");
        register u32 remainder __asm__("r1");
        u32 byte_offset;
        offset = 0x3C2A;
        address = (u32)root + offset;
        count = *(u8 *)address;
        if (count != 0) {
            register u32 decremented __asm__("r0") = count - 1;
            count = (u16)decremented;
        }
        remainder = (u16)UnsignedRemainder(count,10);
        byte_offset = 24 * remainder;
        return (u16)(code + byte_offset);
    }
    return original;
}
