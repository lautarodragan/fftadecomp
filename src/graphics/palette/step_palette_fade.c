/* Source provenance retained: https://github.com/shubshub/fftadecomp aac1e1343862fc1cfc96148120ca2c6e1336334b, Parked/081465E8/081465E8.c. Original notices retained; no additional license grant inferred. */
#include "ffta/types.h"

enum { PALETTE_CHANNEL_MAX = 31, PALETTE_BANK_INDEX_MASK = 0xF,
       PALETTE_SKIP_BANK_FIRST_COLOR = 0x10 };

typedef struct {
    u16 remaining;
    u8 interval;
} PaletteFadeTiming;
typedef struct {
    u16 active;
    u16 flags;
    u16 unknown_04;
    u16 first;
    u16 last;
    u16 unknown_0A;
    PaletteFadeTiming transition;
} PaletteFadeState;
typedef struct {
    u16 color;
    s16 red_accumulator;
    s16 green_accumulator;
    s16 blue_accumulator;
    s8 red_delta;
    s8 green_delta;
    s8 blue_delta;
} PaletteFadeEntry;
extern u16 gPaletteBuffer[];
extern PaletteFadeEntry gPaletteFades[];
void StepPaletteFade(PaletteFadeState *state);

void StepPaletteFade(PaletteFadeState *state)
{
    PaletteFadeTiming *transition = &state->transition;
    u8 interval = transition->interval;
    u16 index;
    if (transition->remaining == 1) {
        for (index = state->first; index <= state->last; index++)
            gPaletteBuffer[index] = gPaletteFades[index].color;
        state->active = 0;
        return;
    }
    for (index = state->first; index <= state->last; index++) {
        s16 components[3];
        u8 amount;
        s8 direction;
        u32 change;
        if ((state->flags & PALETTE_SKIP_BANK_FIRST_COLOR) &&
            !(index & PALETTE_BANK_INDEX_MASK))
            continue;
        components[0] = gPaletteBuffer[index] & 0x1F;
        components[1] = (gPaletteBuffer[index] & 0x3E0) >> 5;
        components[2] = (gPaletteBuffer[index] & 0x7C00) >> 10;
        {
        PaletteFadeEntry *entry = &gPaletteFades[index];
        s32 signed_delta;
        direction = 1;
        change = 1;
        amount = entry->red_delta;
        signed_delta = entry->red_delta;
        if (signed_delta < 0) {

            amount = -signed_delta;
            direction = -1;
            change = components[0] != 0;
        } else if (components[0] == PALETTE_CHANNEL_MAX) {
            change = 0;
        }
        }
        if (change) {
            gPaletteFades[index].red_accumulator -= (s8)amount;
            while (gPaletteFades[index].red_accumulator < 0) {
                components[0] += direction;
                gPaletteFades[index].red_accumulator += interval;
            }
        }
        {
        PaletteFadeEntry *entry = &gPaletteFades[index];
        s32 signed_delta;
        direction = 1;
        change = 1;
        amount = entry->green_delta;
        signed_delta = entry->green_delta;
        if (signed_delta < 0) {

            amount = -signed_delta;
            direction = -1;
            change = components[1] != 0;
        } else if (components[1] == PALETTE_CHANNEL_MAX) {
            change = 0;
        }
        }
        if (change) {
            gPaletteFades[index].green_accumulator -= (s8)amount;
            while (gPaletteFades[index].green_accumulator < 0) {
                components[1] += direction;
                gPaletteFades[index].green_accumulator += interval;
            }
        }
        {
        PaletteFadeEntry *entry = &gPaletteFades[index];
        s32 signed_delta;
        direction = 1;
        change = 1;
        amount = entry->blue_delta;
        signed_delta = entry->blue_delta;
        if (signed_delta < 0) {

            amount = -signed_delta;
            direction = -1;
            change = components[2] != 0;
        } else if (components[2] == PALETTE_CHANNEL_MAX) {
            change = 0;
        }
        }
        if (change) {
            gPaletteFades[index].blue_accumulator -= (s8)amount;
            while (gPaletteFades[index].blue_accumulator < 0) {
                components[2] += direction;
                gPaletteFades[index].blue_accumulator += interval;
            }
        }
        gPaletteBuffer[index] = (components[1] << 5) | components[0] |
                              (components[2] << 10);
    }
    transition->remaining--;
}
