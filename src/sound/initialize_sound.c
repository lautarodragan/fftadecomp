/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 11946243ba373da48154ed04cb3bb31e52dad97b
 * Original file: src/081414BC.c
 * Original SHA-256: f464a2b485351349c91ba922c1ac854ad24770c791a92f06f82f8324e62ae6a6
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
#include "ffta/types.h"
#include "sound/sound.h"
#include "libraries/audio/dma.h"

extern u16 gCurrentMusic;
extern void m4aSoundInit(void);
extern void m4aSoundMode(u32 mode);

void InitializeSound(void)
{
    gSoundEnabled = 0xFF;
    gCurrentMusic = 0xFFFF;
    m4aSoundInit();
    m4aSoundMode(0x95C880);
    m4aSoundVSyncOff();
}
