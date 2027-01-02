/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08123580.c
 * Original SHA-256: 19f38acf90ca12b3c1087b5a453b69b67804a1e9b023cb10ac863e2200da9bf9
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

void StartFollowStoredPath(void *context, u32 selector, u32 value,
                  u32 low_nibble, u32 high_nibble);

u32 SceneCommandFollowStoredPath(void *context, const u8 *script)
{
    StartFollowStoredPath(context, script[1], script[2], script[4] & 15,
                  script[4] >> 4);
    return 0x115;
}
