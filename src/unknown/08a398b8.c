/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08A398B8.c
 * Original SHA-256: c4d3bc125dee965d5e519dcbb135bd6dfcfda0d1ae3e1493af6abbd6e1a332cf
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct {
    u16 flags;
} Object08A398B8;

/* Table slot 0x08394054 dispatches to the installed Thumb code at 0x03006D04. */
void func_08A398B8(void *target, u8 enabled)
{
    Object08A398B8 *object = target;

    if (enabled)
        object->flags |= 4;
    else
        object->flags &= ~4;
}
