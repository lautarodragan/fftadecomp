#define ADDRESS_02015738 0x02015738
#define ADDRESS_030028A0 0x030028a0

#include "ffta/unsigned_types.h"
extern u32 PollSerialSession(void);


u32 IsBattleWorkContinuationBlocked(void) __asm__("CoreFrontier_000C72F8");
u32 IsBattleWorkContinuationBlocked(void)
{
    register u8 *region __asm__("r1") = (u8 *)ADDRESS_02015738;
    u32 flags;
    u32 masked_flags;
    register u8 *flags_address __asm__("r0");
    flags = region[174];
    if ((flags & 64) != 0) {
        masked_flags = 128;
        masked_flags &= flags;
        if (masked_flags != 0)
            return PollSerialSession() != 1;
        return 0;
    }
    masked_flags = 32;
    masked_flags &= flags;
    if (masked_flags != 0 || region[172] > 13) {
        u8 *serial_state = (u8 *)ADDRESS_030028A0;
        u32 counter_offset;
        /* Keep the native serial-state base separate from its 288/290 offsets. */
        __asm__("" : "+r"(serial_state));
        counter_offset = 288;
        /* RTL otherwise forms two constants. Retain the observed shared offset
         * as a defined value, then advance it by two for the second halfword. */
        if (*(u16 *)(serial_state + counter_offset) != 0)
            return 1;
        if (serial_state[2] != 3) {
            u16 *counter_address;
            counter_offset += 2;
            counter_address = (u16 *)(serial_state + counter_offset);
            if (*counter_address > 16)
                return 1;
        }
    }
    flags_address = region + 174;
    if ((*flags_address & 8) != 0)
        return 1;
    return 0;
}
