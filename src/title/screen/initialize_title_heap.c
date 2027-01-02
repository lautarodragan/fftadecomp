/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08137A9C.c
 * Original SHA-256: 6d1ef805b06a6d548aebaeab7d98feee7ecc54d0ff1da90a6b62478e0e758dc6
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef void (*RegionCallback08137A9C)(void *region, u32 size);

extern RegionCallback08137A9C gClearBytes[];
extern u8 data_0200F3C8[];
extern void *gTitleHeap;
extern void *InitializeHeap(void *region, u32 size);

/* 0x08137A9C: 52 bytes; initialize the region and retain its context. */
void InitializeTitleHeap(void)
{
    gClearBytes[0](data_0200F3C8, 0xD000);
    gTitleHeap = InitializeHeap(data_0200F3C8, 0xD000);
}
