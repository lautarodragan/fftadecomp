/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0814164C.c
 * Original SHA-256: 235d56ddbc524d7fb60815023324ca206ccf48e4964f7a6085820b2a2a18261a
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "ffta/types.h"
#include "sound/sound.h"

extern u8 gSoundPlayer1[];
extern u8 gSoundPlayer2[];
extern void MPlayStop(void *);

void StopSound(u16 channel)
{
    void *sound = 0;

    if (gSoundEnabled & 2) {
        switch (channel) {
        case SOUND_PLAYER_1:
            sound = gSoundPlayer1;
            break;
        case SOUND_PLAYER_2:
            sound = gSoundPlayer2;
            break;
        }
        if (sound != 0)
            MPlayStop(sound);
    }
}
