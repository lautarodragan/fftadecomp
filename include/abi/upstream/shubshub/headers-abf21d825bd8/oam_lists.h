#ifndef OAM_LISTS_H /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; include/oam_lists.h; SHA256 b7229e24ab16b77d39154ee8d584a0b935454ffc5eea4975e4e5440e45b8f957; original notices retained. */
#define OAM_LISTS_H

#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h"

typedef struct AffineMatrix {
    s16 pa, pb, pc, pd;
} AffineMatrix;

typedef unsigned long long u64;
typedef void (*BufferInitializer)(void *destination, u32 size);

extern u8 gSpriteBuffer;
extern u8 gLateSpriteBuffer;
extern s32 gFrontSpriteCounts[2];
extern s32 gUpperSpriteCounts[2];
extern s32 gSpriteCounts[2];
extern s32 gBackSpriteCounts[2];
extern u64 gFrontSprites[2][0x30];
extern u64 gUpperSprites[2][0x20];
extern u64 gSprites[2][0x80];
extern u64 gBackSprites[2][0x10];
extern u8 gSpriteMatrixUsed[2][32];
extern AffineMatrix gSpriteMatrices[2][32];
extern BufferInitializer gClearBytes[];
extern void func_0814224C(void *destination, u32 size,
                          BufferInitializer callback);

#define HIDDEN_OAM_ENTRY 0x00F800A8

static inline void HideEntries(u64 *entry, s32 count)
{
    for (; count > 0; count--)
        *entry++ = HIDDEN_OAM_ENTRY;
}

#endif
