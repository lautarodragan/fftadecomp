/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08A39884.c
 * Original SHA-256: 491f1db7933e56d09286e7fc9505d7d4872ac701d69f29e3826ccf916dfe5819
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

/* Installed at 0x03006CD0. Table slot 0x08394048 dispatches this callback. */
typedef struct {
    u16 flags;
} Object08A39884;

void func_08A39884(Object08A39884 *object, u8 clear)
{
    if (clear)
        object->flags &= ~8;
    else
        object->flags |= 8;
}
