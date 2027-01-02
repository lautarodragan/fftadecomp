/* 0x08000670 InitializeKeyRepeat */
#include "engine/keys.h"

/* This object is compiled without optimization, and the original has bit-field
 * accesses here. */
struct KeyRepeatSettings {
    u8 unknown_00[7];
    u8 flags : 8;
    u16 repeat_mask : 16;
    u8 first_delay : 8;
    u8 next_delay : 8;
};
extern volatile struct KeyRepeatSettings gKeyRepeat __asm__("gKeys");

void InitializeKeyRepeat(void)
{
    gKeyRepeat.flags = KEYS_REPEAT;
    gKeyRepeat.repeat_mask = KEY_DIRECTIONS;
    gKeyRepeat.first_delay = 15;
    gKeyRepeat.next_delay = 4;
}
