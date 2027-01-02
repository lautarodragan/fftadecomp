/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08122C6C.c
 * Original SHA-256: 6ca3b5fb1bd163ecbb96b577861a56c97ff36611412a55dd0f43795d398901f1
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/control_flags.h"

/* 08122C6C..08122CA8 (60 bytes) */
int SceneCommandEndBlend(void)
{
    gDisplayRegisters.bldcnt_lo = (gDisplayRegisters.bldcnt_hi = 0);
    gDisplayRegisters.bldalpha_lo = (gDisplayRegisters.bldalpha_hi = 0);
    return 0x100;
}
