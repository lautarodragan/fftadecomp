#include "abi/upstream/shubshub/control_flags.h"

extern s32 DivideDisplayOffset(s32, s32);

#define SHADOW g_control_flags_03000940

static inline s16 InterpolateOffset(s16 start, s16 end, u16 elapsed, u16 duration)
{
    if (elapsed < duration)
        return start + DivideDisplayOffset((end - start) * elapsed, duration);
    return end;
}

u32 InterpolateDisplayOffsetPair(u8 mode, u16 duration, u16 elapsed,
                                 u16 startA, u16 startB, u16 endA, u16 endB)
    __asm__("CoreRegistered40_0013DD58");

u32 InterpolateDisplayOffsetPair(u8 mode, u16 duration, u16 elapsed,
                                 u16 startA, u16 startB, u16 endA, u16 endB)
{
    u16 horizontal;
    u16 vertical;

    if (duration <= elapsed)
        return 0;
    horizontal = InterpolateOffset(startA, endA, elapsed, duration);
    vertical = InterpolateOffset(startB, endB, elapsed, duration);
    switch (mode) {
    case 0:
        SHADOW.bg0hofs = horizontal;
        SHADOW.bg0vofs = vertical;
        break;
    case 1:
        SHADOW.bg1hofs = horizontal;
        SHADOW.bg1vofs = vertical;
        break;
    case 2:
        SHADOW.bg2hofs = horizontal;
        SHADOW.bg2vofs = vertical;
        break;
    case 3:
        SHADOW.bg3hofs = horizontal;
        SHADOW.bg3vofs = vertical;
        break;
    }
    return 1;
}
