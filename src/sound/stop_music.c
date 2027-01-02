/* 0x08141708 StopMusic */
/* Byte-identical upstream C import: c9e042201cbff2afeb0108cda849e8eb036ee382.
 * Linkage aliases only; no emitted instructions or helper implementations. */

#include "sound/sound.h"

extern u16 gCurrentMusic;
extern u8 gMusicPlayer[];
extern void MPlayStop(void *player);

void StopMusic(void)
{
    MPlayStop(gMusicPlayer);
    gCurrentMusic = NO_MUSIC;
}
