/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08010560.c
 * Original SHA-256: c0848fda4146beec473f5898ff9a4b9eaf7c05c42ed57d12637092b23e198599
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

/* Complete [0x08010560, 0x0801057C): 28 bytes, 13 instructions. */
u8 func_08010560(void *object)
{
    if (func_0800C614(object)->flags & 0x8000)
        return 1;
    return 0;
}
