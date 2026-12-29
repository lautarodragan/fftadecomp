/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0813ED14.c
 * Original SHA-256: 8ce0c76ada9a0654551a020aa2598bb549973d715a2ed2e03d5c99f373c99045
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */
#include "abi/upstream/shubshub/pin-ee15e505/control_flags.h"

/* Complete target: [0x0813ED14, 0x0813EDA0), 140 bytes. */
void func_0813ED14(u16 duration, u16 elapsed, u8 first_low, u8 first_high,
                   u8 last_low, u8 last_high)
{
    if (duration <= elapsed) {
        g_control_flags_03000940.bldalpha_lo = last_low;
        g_control_flags_03000940.bldalpha_hi = last_high;
    } else {
        g_control_flags_03000940.bldalpha_lo =
            first_low + (last_low - first_low) * elapsed / duration;
        g_control_flags_03000940.bldalpha_hi =
            first_high + (last_high - first_high) * elapsed / duration;
    }
}
