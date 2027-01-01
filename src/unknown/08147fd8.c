typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;

extern u32 CreateNativeRangeRequest(u16 first, u16 last, u16 identifier, u32 flags, u16 extra);

u32 CreateBattleRangeRequest(u16 first, u16 span, s16 identifier, u16 extra, u16 selector) __asm__("CoreFrontier_00147FD8");
u32 CreateBattleRangeRequest(u16 first, u16 span, s16 identifier, u16 extra, u16 selector)
{
    u16 last = first + span - 1;
    u32 flags;

    if (last > 511)
        last = 511;
    flags = 2;
    do { if (selector == 0)
        flags = 1;
    if (identifier == -1)
        flags |= 4; } while (0);
    return CreateNativeRangeRequest(first, last, identifier, flags, extra);
}
