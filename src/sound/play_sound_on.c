/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08141570.c
 * Original SHA-256: 65a9b8820aa7e0763d33fea0c5a6b76a38a870dbbfa1faea217da36d388fffdc
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */

#include "sound/sound.h"

#include "ffta/types.h"

extern u8 gSoundPlayer1[];
extern u8 gSoundPlayer2[];
extern void MPlayStart(void *player, const void *song);

void PlaySoundOn(s32 player_number, u16 number)
{
    void *player = 0;

    if (gSoundEnabled & SOUND_EFFECTS_ENABLED) {
        switch (player_number) {
        case SOUND_PLAYER_1:
            player = gSoundPlayer1;
            break;
        case SOUND_PLAYER_2:
            player = gSoundPlayer2;
            break;
        }
        {
            const Song *songs = gSongs;

            if (player != 0)
                MPlayStart(player, songs[number].header);
        }
    }
}
