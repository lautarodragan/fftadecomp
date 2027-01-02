/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0813EC74.c
 * Original SHA-256: 8e3d503d7e9babd704d18789bc0980e5efde2c4469337ad42f728aeebc141719
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/control_flags.h"

void BlendIn(u16 first, u16 second)
{
    if (first >= second) {
        gDisplayRegisters.bldalpha_lo = 16;
        gDisplayRegisters.bldalpha_hi = 0;
    } else {
        gDisplayRegisters.bldalpha_lo = (second * 16) / first;
        gDisplayRegisters.bldalpha_hi =
            16 - gDisplayRegisters.bldalpha_lo;
    }
}
