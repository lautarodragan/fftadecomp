/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08141780.c
 * Original SHA-256: 4b60595b70bfd865e41a4e6b8a4885a91d24e9e4515d5b1de9f50802fcd1a406
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "ffta/types.h"
#include "sound/sound.h"

extern u8 gMusicPlayer[];
extern void m4aMPlayVolumeControl(void *, u16, u16);

void SetMusicVolume(float volume)
{
    if (volume < 0.0156)
        volume = 0.0156f;

    if (gSoundEnabled & MUSIC_ENABLED) {
        u16 scaled = (u32)(volume * 256.0f);

        m4aMPlayVolumeControl(gMusicPlayer, 0xFFFF, scaled ? scaled : 1);
    }
}
