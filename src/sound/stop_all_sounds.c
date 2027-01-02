/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08141620.c
 * Original SHA-256: aae5230b4eb258e8f17d1c72e5c5d51e982dfc4d13430f07462e1ff735ad3cf0
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "ffta/types.h"
#include "sound/sound.h"

extern u8 gSoundPlayer1[];
extern u8 gSoundPlayer2[];
extern void MPlayStop(void *player);

void StopAllSounds(void)
{
    if (gSoundEnabled & SOUND_EFFECTS_ENABLED) {
        MPlayStop(gSoundPlayer1);
        MPlayStop(gSoundPlayer2);
    }
}
