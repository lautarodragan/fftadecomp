/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0801ADE0.c
 * Original SHA-256: 6f53067e21ca0fb0ea225b7568dfa5db853f85978b5fcb47b638d89325f2b874
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

extern Table gVBlankRoutine2;

/* Complete [0x0801ADE0, 0x0801ADF4): 20 bytes, 6 instructions. */
void RemoveMapVBlankCallback(void)
{
    RemoveRoutine(&gVBlankRoutine2, 0);
}
