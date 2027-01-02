/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/080DD580.c
 * Original SHA-256: 0ab5c983ceb066a4232038c624f7a4a5b697cd42ac4c110f6f56f05cc45a6758
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 * Local adaptation: hex dump removed from a comment.
 */
/* 0x080DD580. */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct {
    u8 unknown_00[0x0C];
    u16 flags;
} State080DD580;

static inline u8 object_enabled_flag(const State080DD580 *object)
{
    return (object->flags >> 7) & 1;
}

u8 func_080DD580(const State080DD580 *object)
{
    /* No instruction shows the sign of this flag; the bytes need it read into
       a narrow signed local before the comparison. */
    s8 temp = object_enabled_flag(object);

    u8 result = 0;
    if (temp == 1)
        result = 1;
    return result;
}
