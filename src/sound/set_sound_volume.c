/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/081415C0.c
 * Original SHA-256: 7f847fc8fb80fc39f991aff3f2d3bad5cb71d8928b2bedb995fe01167c8829ab
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "ffta/types.h"
#include "sound/sound.h"

extern u8 gSoundPlayer1[];
extern u8 gSoundPlayer2[];
extern void m4aMPlayVolumeControl(void *, u16, u16);

void SetSoundVolume(u16 selector, float volume)
{
    void *player = 0;

    if (gSoundEnabled & SOUND_EFFECTS_ENABLED) {
        switch (selector) {
        case SOUND_PLAYER_1:
            player = gSoundPlayer1;
            break;
        case SOUND_PLAYER_2:
            player = gSoundPlayer2;
            break;
        }
        if (player != 0)
            m4aMPlayVolumeControl(player, 0xFFFF, (u16)(volume * 256.0f));
    }
}
