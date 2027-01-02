/* 0x081416DC PlayMusic */
#include "sound/sound.h"

extern u16 gCurrentMusic;
extern void m4aSongNumStart(u16 number);

void PlayMusic(u32 number_word)
{
    u16 number = number_word;

    if (gSoundEnabled & MUSIC_ENABLED) {
        m4aSongNumStart(number);
        gCurrentMusic = number;
    }
}
