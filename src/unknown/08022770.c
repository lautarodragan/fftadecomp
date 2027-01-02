/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08022770.c
 * Original SHA-256: d7ca8e37afcd6a589a909e04642c8b6241eec539a35c9d597a4fcecfead3cba3
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef void (*BufferInitializer)(void *destination, u32 size);

typedef struct {
    u32 unknown_00;
    u8 *cursor;
    u32 unknown_08;
    u32 size;
} BufferContext;

extern BufferInitializer const gClearBytes[];

/* 08022770..08022794: 36 bytes. */
u32 func_08022770(BufferContext *context)
{
    gClearBytes[0](context->cursor, context->size);
    context->cursor += context->size;
    return 0;
}
