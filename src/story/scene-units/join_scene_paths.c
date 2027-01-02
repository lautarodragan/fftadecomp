/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/081257D0.c
 * Original SHA-256: c144a82810b0f04d7935c09203241f0a3b5887cf854224ff9c042063d000ceaf
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef struct {
    u8 x;
    u8 y;
    u8 map_value;
    u8 unknown_03;
} CoordinateEntry081257D0;

typedef struct {
    CoordinateEntry081257D0 entries[32];
    s32 count;
} CoordinateList081257D0;

typedef void (*ClearBuffer081257D0)(void *destination, u32 size);
typedef void (*CopyBuffer081257D0)(void *destination, const void *source, u32 size);

extern ClearBuffer081257D0 const gClearBytes[];
extern CopyBuffer081257D0 const gCopyBytes[];
extern void *AllocateForScene(u32 size);
extern void FreeForScene(void *object);
extern CoordinateList081257D0 *GetScenePath(u8 selector);

/* Complete [0x081257D0, 0x08125884): 180 bytes, 77 instructions. */
void JoinScenePaths(u8 first_selector, u8 second_selector, u8 destination_selector)
{
    CoordinateList081257D0 *temporary = AllocateForScene(sizeof(*temporary));
    CoordinateList081257D0 *first;
    CoordinateList081257D0 *second;
    u16 first_size;

    gClearBytes[0](temporary, sizeof(*temporary));
    first = GetScenePath(first_selector);
    second = GetScenePath(second_selector);
    temporary->count = first->count + second->count - 1;
    first_size = (first->count - 1) * sizeof(first->entries[0]);
    {
        CopyBuffer081257D0 const *copy = gCopyBytes;

        copy[0](temporary, first, first_size);
        copy[0]((u8 *)temporary + first_size, second,
                (u16)(second->count * sizeof(second->entries[0])));
        first = GetScenePath(destination_selector);
        copy[0](first, temporary, sizeof(*temporary));
    }
    FreeForScene(temporary);
}
