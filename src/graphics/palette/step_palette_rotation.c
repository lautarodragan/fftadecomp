/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08146864.c
 * Original SHA-256: 4d361f421e8cb8dc7295a2064960fe266d848fbf1a7cc1a6f1332cb93a0921c6
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct {
    u16 color;
    u16 step[3];
    s8 delta[3];
    u8 unknown_0b;
} PaletteFade;

typedef struct {
    u16 frame_count;
    u16 frames_remaining;
    u16 fixed_duration;
    u16 timer;
    u16 duration_index;
    u16 duration_count;
    const u16 *durations;
    u8 shift_count;
} PaletteCycle;

typedef struct {
    u16 active;
    u16 flags;
    u16 unknown_04;
    u16 first_color;
    u16 last_color;
    u16 unknown_0a;
    PaletteCycle cycle;
} PaletteAnimation;

extern u16 gPaletteBuffer[];
extern PaletteFade gPaletteFades[];

/* Target: complete [0x08146864, 0x08146BAE), 842 bytes, 404 instructions.
 * Each tick rotates the colours first_color..last_color, with their fade
 * entries, by one place shift_count times: towards last_color when flag 2 is
 * set, towards first_color otherwise.  Both shift loops are inclusive (bhs at
 * 0x0814697C, bls at 0x08146AC6), so their last pass copies the entry just
 * outside the range, which the saved entry then replaces. */
void StepPaletteRotation(PaletteAnimation *animation)
{
    PaletteCycle *cycle = &animation->cycle;
    u16 shift;
    u16 index;
    u16 channel;
    u16 saved_color;
    PaletteFade saved;

    if (--cycle->timer == 0) {
        for (shift = 0; shift < cycle->shift_count; shift++) {
            if (animation->flags & 2) {
                saved_color = gPaletteBuffer[animation->last_color];
                saved.color = gPaletteFades[animation->last_color].color;
                for (channel = 0; channel <= 2; channel++) {
                    saved.step[channel] = gPaletteFades[animation->last_color].step[channel];
                    saved.delta[channel] = gPaletteFades[animation->last_color].delta[channel];
                }
                /* BUG: with first_color 0 this never ends: index is unsigned, so
                 * it is always >= 0 (bhs at 0x0814697C).  No effect in the ROM
                 * cycles a range that starts at 0; see docs/bugs/08146864. */
#ifdef BUGFIX
                for (index = animation->last_color; index > animation->first_color; index--) {
#else
                for (index = animation->last_color; index >= animation->first_color; index--) {
#endif
                    gPaletteBuffer[index] = gPaletteBuffer[index - 1];
                    gPaletteFades[index].color = gPaletteFades[index - 1].color;
                    for (channel = 0; channel <= 2; channel++) {
                        gPaletteFades[index].step[channel] = gPaletteFades[index - 1].step[channel];
                        gPaletteFades[index].delta[channel] = gPaletteFades[index - 1].delta[channel];
                    }
                }
                gPaletteBuffer[animation->first_color] = saved_color;
                gPaletteFades[animation->first_color].color = saved.color;
                for (channel = 0; channel <= 2; channel++) {
                    gPaletteFades[animation->first_color].step[channel] = saved.step[channel];
                    gPaletteFades[animation->first_color].delta[channel] = saved.delta[channel];
                }
            } else {
                saved_color = gPaletteBuffer[animation->first_color];
                saved.color = gPaletteFades[animation->first_color].color;
                for (channel = 0; channel <= 2; channel++) {
                    saved.step[channel] = gPaletteFades[animation->first_color].step[channel];
                    saved.delta[channel] = gPaletteFades[animation->first_color].delta[channel];
                }
                for (index = animation->first_color; index <= animation->last_color; index++) {
                    gPaletteBuffer[index] = gPaletteBuffer[index + 1];
                    gPaletteFades[index].color = gPaletteFades[index + 1].color;
                    for (channel = 0; channel <= 2; channel++) {
                        gPaletteFades[index].step[channel] = gPaletteFades[index + 1].step[channel];
                        gPaletteFades[index].delta[channel] = gPaletteFades[index + 1].delta[channel];
                    }
                }
                gPaletteBuffer[animation->last_color] = saved_color;
                gPaletteFades[animation->last_color].color = saved.color;
                for (channel = 0; channel <= 2; channel++) {
                    gPaletteFades[animation->last_color].step[channel] = saved.step[channel];
                    gPaletteFades[animation->last_color].delta[channel] = saved.delta[channel];
                }
            }
        }
        if (cycle->fixed_duration != 0) {
            cycle->timer = cycle->fixed_duration;
        } else {
            cycle->duration_index++;
            if (cycle->duration_index >= cycle->duration_count)
                cycle->duration_index = 0;
            cycle->timer = cycle->durations[cycle->duration_index];
        }
        cycle->frames_remaining--;
    }
    if (cycle->frames_remaining == 0) {
        if (animation->flags & 4)
            cycle->frames_remaining = cycle->frame_count;
        else
            animation->active = 0;
    }
}
