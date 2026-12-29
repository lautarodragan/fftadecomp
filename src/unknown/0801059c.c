/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0801059C.c
 * Original SHA-256: ea3c489223640d70934190149d592546a1f6c62786ede98a5ab3c1c1742fdbf2
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct {
    u8 unknown_00[6];
    u16 flags;
} ObjectState;

extern ObjectState *func_0800C614(void *object);

/* Complete [0x0801059C, 0x080105B8): 28 bytes, 13 instructions. */
u8 func_0801059C(void *object)
{
    if (func_0800C614(object)->flags & 0x8000)
        return 1;
    return 0;
}
