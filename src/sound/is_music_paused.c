/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08141838.c
 * Original SHA-256: e67afaaf04c24d50390c2e10abee5fce0742d7fae41d9760a8516b45c6df2ea1
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "ffta/types.h"
#include "sound/sound.h"

typedef struct {
    u32 unknown_00;
    u32 status;
} MusicPlayer;

extern MusicPlayer gMusicPlayer;

u8 IsMusicPaused(void)
{
    if (!(gSoundEnabled & MUSIC_ENABLED))
        return 0;
    return gMusicPlayer.status >> 31;
}
