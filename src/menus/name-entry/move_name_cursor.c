/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0812A91C.c
 * Original SHA-256: 8e6731fd3e242eb956ba74839ef706544bc18430a9a6ae2dd6626e873e7791c1
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct {
    u8 unknown_00[0x2F6];
    s8 selector;
    u8 unknown_2F7[0x310 - 0x2F7];
    s8 index;
    s8 position;
    u8 unknown_312[0x327 - 0x312];
    u8 timer;
} CursorState;

typedef struct {
    u16 held;
    u16 unknown_02;
    u16 pressed;
} InputState __asm__("gKeys");

extern InputState gKeys;
extern const u8 data_083A8320[];
extern const u8 gListHandImage[];

void CancelKeyRepeat(void *input);
void PlaySound(u32 sound);
void DrawFrontSprite(const void *image, s32 x, s32 y, u32 a3,
                   u32 a4, u32 a5, u32 a6, u32 a7, u32 a8,
                   u32 a9, u32 a10);
void TypeNameLetter(CursorState *state);

/* Complete target: [0x0812A91C, 0x0812AAC8), 428 bytes. */
void MoveNameCursor(CursorState *state)
{
    u16 up = gKeys.pressed & 0x40;
    u16 left;
    u8 x;
    u8 y;

    if (up) {
        CancelKeyRepeat(&gKeys);
        PlaySound(108);
        state->position--;
        if (state->position < 0)
            state->position = 5;
    } else if (gKeys.pressed & 0x80) {
        CancelKeyRepeat(&gKeys);
        PlaySound(108);
        state->position++;
        if (state->position > 5)
            state->position = 0;
    }

    left = gKeys.pressed & 0x20;
    if (left) {
        CancelKeyRepeat(&gKeys);
        PlaySound(108);
        state->index--;
        if (state->index < 0)
            state->index = data_083A8320[state->position + state->selector * 6] - 1;
    } else if (gKeys.pressed & 0x10) {
        CancelKeyRepeat(&gKeys);
        PlaySound(108);
        state->index++;
        if (state->index >= data_083A8320[state->position + state->selector * 6])
            state->index = 0;
    }

    if (state->index >= data_083A8320[state->position + state->selector * 6])
        state->index = data_083A8320[state->position + state->selector * 6] - 1;

    x = (u8)state->index * 16;
    y = (u8)state->position * 16 + 36;
    state->timer += 6;
    DrawFrontSprite(gListHandImage, x - ((state->timer & 0x7F) >> 5), y,
                   0, 0, 0, 0, 0, 0, 0, 0);
    TypeNameLetter(state);
}
