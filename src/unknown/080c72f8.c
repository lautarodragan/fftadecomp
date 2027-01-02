#include "ffta/unsigned_types.h"

struct InputState {
    u8 unknown_00[0xac];
    u8 count;
    u8 unknown_ad;
    u8 flags;
};
struct SystemState {
    u8 unknown_00[2];
    u8 mode;
    u8 unknown_03[0x11d];
    u16 busy;
    u16 ticks;
};

extern struct InputState data_02015738;
extern struct SystemState gLink;
extern u32 IsCableAlive(void);

u32 IsBattleWorkContinuationBlocked(void) __asm__("CoreFrontier_000C72F8");
u32 IsBattleWorkContinuationBlocked(void)
{
    if (data_02015738.flags & 0x40) {
        if (data_02015738.flags & 0x80)
            return IsCableAlive() != 1;
        return 0;
    }
    if (((data_02015738.flags & 0x20) || data_02015738.count > 13) &&
        (gLink.busy != 0 ||
         (gLink.mode != 3 && gLink.ticks > 16)))
        return 1;
    if (data_02015738.flags & 8)
        return 1;
    return 0;
}
