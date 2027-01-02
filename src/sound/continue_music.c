/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08141728.c
 * Original SHA-256: 5c2382b81ad2bbb8f35ac10a7624a50c7245efc6d4294d2684d857b6c6c6a3aa
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "ffta/types.h"
#include "sound/sound.h"

extern void m4aSongNumContinue(u16 value);

void ContinueMusic(u16 value)
{
    if (gSoundEnabled & MUSIC_ENABLED) {
        m4aSongNumContinue(value);
    }
}
