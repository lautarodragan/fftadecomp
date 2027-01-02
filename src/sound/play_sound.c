/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08141540.c
 * Original SHA-256: c164a1a3f5b7ad033de556ddf8b95d920f6222d3ffcf868eb7d72ba4f595f07d
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 * Local adaptation: hex dump removed from a comment.
 */

#include "sound/sound.h"

extern u8 gSoundPlayer2[];
extern void MPlayStart(void *player, const void *song);

/* Cuts off the sound that is playing there. */
void PlaySound(u16 number)
{
    if (gSoundEnabled & SOUND_EFFECTS_ENABLED) {
        void *player = gSoundPlayer2;
        const Song *songs = gSongs;

        MPlayStart(player, songs[number].header);
    }
}
