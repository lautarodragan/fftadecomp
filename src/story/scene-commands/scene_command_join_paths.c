/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08123564.c
 * Original SHA-256: 3385da78be7de0f62b5ca8d79fdb8ab0cb5c7b2412320249faa27b72b2de6860
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

void JoinScenePaths(u8 column, u8 row, u8 value);

u32 SceneCommandJoinPaths(void *context, const u8 *script)
{
    JoinScenePaths(script[1] & 0xF, script[1] >> 4, script[2]);
    return 0x110;
}
