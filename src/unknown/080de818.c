/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 11946243ba373da48154ed04cb3bb31e52dad97b
 * Original file: src/080DE818.c
 * Original SHA-256: e35307ae5094e9a7e06f4fe9d518d9bc4a9da75c4a1a2bc13c72017be4895934
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef struct {
    u16 state;
    u16 unknown_02;
    void *object;
    u8 unknown_08[12];
    u16 delay;
} TaskDescriptor080DE818;

typedef struct {
    u16 phase_countdown;
    u16 initial_countdown;
    u8 previous_slot;
    u8 unknown_05[35];
    void *effect;
    void *object;
} TaskPayload080DE818;

extern u8 func_080DBC58(void *object, u8 value);
extern void *FadePaletteToWhite(u16 first, u16 count, u16 duration);
extern void *FreeFinishedPaletteEffect(void *effect);
extern u16 func_080DD6F4(void *object);
extern void func_080DE10C(void *object, u16 action);
extern void *FadePaletteToColors(u16 first, u16 count, u16 duration, const u16 *colors);
extern s8 func_080DBC88(void *object);
extern void func_080DE33C(void *object, s8 value, u8 option);
extern u8 func_080DBC18(void *object, u8 value);

extern const u16 gSpritePalette[][16];

static inline u8 normal_kind(u16 value)
{
    if (value == 8 || value == 15)
        return 0;
    return 1;
}

/* 0x080DE818 - 256 bytes.
 */
u32 func_080DE818(void *task, TaskDescriptor080DE818 *event,
                  TaskPayload080DE818 *state)
{

    switch (event->state) {
    case 0:
        state->object = event->object;
        state->initial_countdown = event->delay + 1;
        break;
    case 0x100:
        if (--state->initial_countdown == 0) {
            state->previous_slot = func_080DBC58(state->object, 12);
            state->effect = FadePaletteToWhite(0x1C0, 16, 12);
            event->state++;
        }
        break;
    case 0x101:
        state->effect = FreeFinishedPaletteEffect(state->effect);
        if (state->effect == 0) {
            u16 action = 12;

            if (!normal_kind(func_080DD6F4(state->object)))
                action = 0x44;
            func_080DE10C(state->object, action);
            state->phase_countdown = 6;
            state->effect = FadePaletteToColors(0x1C0, 16, 12,
                gSpritePalette[state->previous_slot]);
            event->state++;
        }
        break;
    case 0x102:
        if (state->phase_countdown != 0) {
            if (--state->phase_countdown != 0)
                break;
            {
                s8 selection = func_080DBC88(state->object);
                func_080DE33C(state->object, selection, 0);
            }
        }
        state->effect = FreeFinishedPaletteEffect(state->effect);
        if (state->effect == 0) {
            func_080DBC18(state->object, state->previous_slot);
            event->state = 2;
        }
        break;
    }
    return 0;
}
