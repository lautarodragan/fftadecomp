/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08121C98.c
 * Original SHA-256: 9e03989a2d1e205eead70422d76b5fac3e5e4ae5995d50b7840d16dd372cd75b
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_00[8];
} Entry08121C98;

typedef struct {
    u8 unknown_000[0x8D8];
    Entry08121C98 entries[256];
} State08121C98;

extern State08121C98 *gStoryScene;

/* 0x08121C98..0x08121CB4. */
Entry08121C98 *GetScenePaletteSlot(u8 index)
{
    return &gStoryScene->entries[index];
}
