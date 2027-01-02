/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0812352C.c
 * Original SHA-256: e336315ba43fec9ee577c5380030cd64dd2483609de4f788deb5052827c65a37
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

/* Complete [0x0812352C, 0x08123564): 56 bytes, 25 instructions plus the
 * 0x115 return literal.  Decodes the inclusive nibble range in script[2]
 * and passes its start and length to StartFollowPath. */

void StartFollowPath(void *owner, u8 first, u8 second, u8 count, u8 third,
                   u8 mode);

u32 SceneCommandFollowPaths(void *context, const u8 *script)
{
    s8 start = script[2] & 0xF;
    s8 end = script[2] >> 4;

    StartFollowPath(context, script[1], start, end - start + 1, script[3], 0);
    return 0x115;
}
