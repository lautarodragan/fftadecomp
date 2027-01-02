#define ADDRESS_02040000 0x02040000
/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0813C064.c
 * Original SHA-256: 2d1dcd08742fb3bd9c5a933c5f16751ac85073641f018021b5d3ae2185d387cc
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef void (*BufferInitializer0813C064)(void *destination, u32 size);

extern u8 data_0200F3C4[];
extern void *gOpeningHeap;
extern BufferInitializer0813C064 const gClearBytes[];
extern u8 *InitializeHeap(u8 *memory, u32 size);

void InitializeOpeningHeap(void)
{
    u32 start = (u32)data_0200F3C4;
    u32 size;
    u8 *heap;

    if (start & 3) {
        start &= ~3;
        start += 4;
    }
    size = ADDRESS_02040000 - start;
    gClearBytes[0]((void *)start, size);
    heap = InitializeHeap((u8 *)start, size);
    gOpeningHeap = heap;
}
