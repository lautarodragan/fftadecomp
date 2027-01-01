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
extern struct SystemState data_030028A0;
extern u32 PollSerialSession(void);

u32 IsBattleWorkContinuationBlocked(void) __asm__("CoreFrontier_000C72F8");
u32 IsBattleWorkContinuationBlocked(void)
{
    if (data_02015738.flags & 0x40) {
        if (data_02015738.flags & 0x80)
            return PollSerialSession() != 1;
        return 0;
    }
    if (((data_02015738.flags & 0x20) || data_02015738.count > 13) &&
        (data_030028A0.busy != 0 ||
         (data_030028A0.mode != 3 && data_030028A0.ticks > 16)))
        return 1;
    if (data_02015738.flags & 8)
        return 1;
    return 0;
}
