/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08141500.c
 * Original SHA-256: 90b01ff01833bc5a1ad5da82b8f6741103d8036a917be18278de41a2b46cc850
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "ffta/types.h"
#include "sound/sound.h"


/* 0x08141500..0x08141514: 20 complete bytes.
 */
u8 AreSoundEffectsEnabled(void)
{
    return gSoundEnabled & SOUND_EFFECTS_ENABLED;
}
