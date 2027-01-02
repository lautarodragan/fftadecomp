#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/081265B8.c; SHA256 6f81ed6626f140d6687fdb0f2d14a1176b2837fcafddc722cf8c4a39520bf11e; original notices retained. */

// Complete [0x081265B8, 0x08126764): 428 bytes, 173 instructions,
// including five literal pools.

typedef struct {
    void *object;
    u8 unknown_04[0x1A];
    u8 palette;
} Subject;

typedef struct {
    Subject *subject;
    u8 duration;
    u8 palette;
    u8 from;
    u8 to;
    u16 colors[16];
} PaletteState;

typedef struct {
    u8 unknown_00;
    u8 palette;
    u8 unknown_02[6];
} PaletteSlot;

typedef struct PaletteTransition PaletteTransition;
typedef void (*BufferCopier)(void *destination, const void *source, u32 size);

extern BufferCopier gCopyBytes[];
extern u16 gSpritePalette[];
extern u16 func_08022238(void *object, u8 *output);
extern PaletteSlot *GetScenePaletteSlot(u8 index);
extern void FillColors(u16 *destination, u16 value, u16 count);
extern void ScaleColors(const u16 *source, u16 *destination, u16 count,
                          u16 level);
extern PaletteTransition *FadePaletteToBlack(u16 start, u16 count, u16 duration);
extern PaletteTransition *FadePaletteToWhite(u16 start, u16 count, u16 duration);
extern PaletteTransition *FadePaletteToColors(u16 start, u16 count, u16 duration,
                                        const u16 *source);

/* An inlined copy of the claim loop in StartStoneColors (src/08126764.c): the
 * ROM repeats it instruction for instruction at 0x081265C8-0x081265F6 and
 * 0x08126774-0x081267A2. */
static inline u8 ClaimPalette(u8 previous)
{
    s32 i;

    for (i = 0; i <= 6; i++) {
        PaletteSlot *slot = GetScenePaletteSlot(i);

        if (slot->palette) {
            if (slot->palette == previous)
                return slot->palette;
        } else {
            slot->palette = 12 - i;
            return slot->palette;
        }
    }
    return 12;
}

PaletteTransition *StartUnitColorFade(PaletteState *state)
{
    u8 output;
    u8 source;

    func_08022238(state->subject->object, &output);
    state->palette = ClaimPalette(state->subject->palette);
    source = output;

    if (state->from == 0 && state->to == 100) {
        u16 *target = &gSpritePalette[state->palette * 16];
        gCopyBytes[0](state->colors, &gSpritePalette[source * 16],
                         sizeof(state->colors));
        FillColors(target, 0, 16);
        return FadePaletteToColors(state->palette * 16 + 0x100, 16, state->duration,
                             state->colors);
    } else if (state->from == 100 && state->to == 0) {
        gCopyBytes[0](&gSpritePalette[state->palette * 16],
                         &gSpritePalette[source * 16], sizeof(state->colors));
        return FadePaletteToBlack(state->palette * 16 + 0x100, 16, state->duration);
    } else if (state->from == 100 && state->to == 200) {
        gCopyBytes[0](&gSpritePalette[state->palette * 16],
                         &gSpritePalette[source * 16], sizeof(state->colors));
        return FadePaletteToWhite(state->palette * 16 + 0x100, 16, state->duration);
    } else if (state->from == 200 && state->to == 100) {
        u16 *target = &gSpritePalette[state->palette * 16];
        gCopyBytes[0](state->colors, &gSpritePalette[source * 16],
                         sizeof(state->colors));
        FillColors(target, 0x7FFF, 16);
        return FadePaletteToColors(state->palette * 16 + 0x100, 16, state->duration,
                             state->colors);
    } else {
        /* Unsigned quotients: bl __udivsi3 (func_08142AB0) at 0x081266C4
         * and 0x081266E2. */
        ScaleColors(&gSpritePalette[source * 16],
                      &gSpritePalette[state->palette * 16], 16,
                      (state->from << 8) / 100u);
        ScaleColors(&gSpritePalette[source * 16], state->colors, 16,
                      (state->to << 8) / 100u);
        return FadePaletteToColors(state->palette * 16 + 0x100, 16, state->duration,
                             state->colors);
    }
}
