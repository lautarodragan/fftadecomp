/* 0x08141748 FadeOutMusic */
#include "sound/sound.h"

extern u16 gCurrentMusic;
extern u8 gMusicPlayer[];
extern void m4aMPlayFadeOut(void *player, u32 speed);

/* The higher the speed value, the longer it takes. */
void FadeOutMusic(u32 speed_word)
{
    u16 speed = speed_word;

    if (gSoundEnabled & MUSIC_ENABLED) {
        m4aMPlayFadeOut(gMusicPlayer, speed);
        gCurrentMusic = NO_MUSIC;
    }
}
