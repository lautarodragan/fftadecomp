/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08001FEC.c
 * Original SHA-256: 2418f5ec672948485ed25c1d4241acc5fde721eb70f7aa8c683666eebc76ecbe
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

extern u8 gSpriteBuffer;
extern u8 gSprites[][1024];
extern s32 gSpriteCounts[];

extern s32 AppendSpritePartsPlain(const void *source, s32 x, s32 y, s32 depth,
                        u8 mode, u32 extra, void *buffer,
                        s32 capacity, s32 count);

/* 08001FEC..08002050: 100 bytes, 43 instructions. */
void DrawSpritePlain(const void *source, s32 x, s32 y, s32 depth,
                   u8 mode, u32 extra)
{
    u8 *current = &gSpriteBuffer;
    void *buffer = gSprites[*current];
    s32 *counts = gSpriteCounts;
    s32 previous = counts[*current];

    counts[*current] = AppendSpritePartsPlain(source, x, y, depth, mode, extra,
                                    buffer, 128, previous);
}
