/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/080004B0.c
 * Original SHA-256: b4e526795004e597d3c354300ff7f961248b5cde11595c9529ad7ab9c7bc9b2a
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */

#include "engine/routines.h"

extern u16 gVBlankCount;

extern void m4aSoundVSync(void);
extern void BeginVBlankTransfers(void);
extern void StopHBlankDmasForVBlank(void);
extern void RunDmaQueue(void);
extern void RunVBlankRoutines(void);
extern void UploadDisplayRegisters(void);
extern void UploadPalette(void);
extern void UploadSprites(void);
extern void UpdateHBlankDmas(void);
extern void ResetOnRequest(void);
extern void CountPlayTime(void);
extern void EndVBlankTransfers(void);
extern void m4aSoundMain(void);
extern void UpdatePaletteEffects(void);

/* The V-blank interrupt. When the main loop is late (working is still 1), display
 * registers, palette and palette effects wait for the next one. */
void OnVBlank(void)
{
    m4aSoundVSync();
    BeginVBlankTransfers();
    StopHBlankDmasForVBlank();
    RunDmaQueue();
    RunVBlankRoutines();
    if ((u16)gMainRoutines.working == 0) {
        UploadDisplayRegisters();
        UploadPalette();
    }
    UploadSprites();
    UpdateHBlankDmas();
    ResetOnRequest();
    gVBlankCount++;
    CountPlayTime();
    EndVBlankTransfers();
    m4aSoundMain();
    if ((u16)gMainRoutines.working == 0)
        UpdatePaletteEffects();
    gMainRoutines.working = 1;
}
