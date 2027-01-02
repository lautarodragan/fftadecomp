/* 0x081414F0 IsMusicEnabled */
#include "ffta/types.h"
#include "sound/sound.h"


/* Bit 0 of the gate byte at 0x020084D8 (SetSoundEnabled stores it). */
u32 IsMusicEnabled(void)
{
    return gSoundEnabled & MUSIC_ENABLED;
}
