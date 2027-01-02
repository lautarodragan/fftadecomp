/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: b787571731c1d91846a29da77a5dae50e217db45
 * Original file: src/080D4038.c
 * Original SHA-256: abdbfdbe3516e4fbcbe5b75bf47e17cf954e46958f5953c7792a3d36d0c23aba
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
#include "abi/interfaces/08001fec_bindings.h"

/* Complete target: 490 bytes. */
typedef struct __attribute__((packed)) PackedCommand {
    u8 operation;
    u8 unknown01;
    u16 length;
    u16 data_offset;
} PackedCommand;

typedef struct __attribute__((packed)) PackedHalfword {
    u16 value;
} PackedHalfword;

typedef struct CommandState {
    const u8 *data;
    u16 first;
    u8 count;
    u8 unknown07[3];
    u16 current;
    u8 unknown0C[4];
    u32 result;
} CommandState;

#define READ16(p) (((const PackedHalfword *)(p))->value)

extern u32 FadePaletteToColors(u16, u16, u16, const u16 *);
extern u32 FadePaletteToGray(u16, u16, u16);
extern u32 FadePaletteToSepia(u16, u16, u16);
extern u32 FadePaletteToTint(u16, u16, u16, u16, u16, u16);
extern u32 FadePaletteToColor(u16, u16, u16, u16, u16, u16);
extern u32 FadePaletteByScale(u16, u16, u16, u16);
extern u32 FadePaletteByScales(u16, u16, u16, u16, u16, u16);
extern u32 FadePaletteToMix(u16, u16, u16, u16, u8, u8);
extern u32 FadePaletteLighter(u16, u16, u16, u8);
extern u32 FadePaletteDarker(u16, u16, u16, u8);
extern u32 StartPaletteRotation(u16, u16, u16, u16, u16);
extern u32 StartPaletteScroll(u16, u16, u16, u16, u16, const u8 *);

void func_080D4038(CommandState *state)
{
    const PackedCommand *command = (const PackedCommand *)(
        state->data + (state->current * 6 + 6));
    const u8 *parameters = state->data + command->data_offset;
    u16 first = state->first;

    switch (command->operation) {
    case 0:
        state->result = FadePaletteToColors(first, state->count,
            command->length, (const u16 *)parameters);
        break;
    case 1:
        state->result = FadePaletteToGray(first, state->count,
            command->length);
        break;
    case 2:
        state->result = FadePaletteToSepia(first, state->count,
            command->length);
        break;
    case 3:
        state->result = FadePaletteToTint(first, state->count,
            command->length, READ16(parameters),
            READ16(parameters + 2), READ16(parameters + 4));
        break;
    case 4:
        state->result = FadePaletteToColor(first, state->count,
            command->length, READ16(parameters) & 0x1F,
            (READ16(parameters) & 0x3E0) >> 5,
            (READ16(parameters) & 0x7C00) >> 10);
        break;
    case 5:
        state->result = FadePaletteByScale(first, state->count,
            command->length, READ16(parameters));
        break;
    case 6:
        state->result = FadePaletteByScales(first, state->count,
            command->length, READ16(parameters),
            READ16(parameters + 2), READ16(parameters + 4));
        break;
    case 7:
        state->result = FadePaletteToMix(first, state->count,
            command->length, READ16(parameters),
            parameters[2], parameters[3]);
        break;
    case 8:
        state->result = FadePaletteLighter(first, state->count,
            command->length, parameters[0]);
        break;
    case 9:
        state->result = FadePaletteDarker(first, state->count,
            command->length, parameters[0]);
        break;
    case 10:
        state->result = StartPaletteRotation(first, state->count, parameters[0],
            command->length, parameters[1] != 0);
        break;
    case 11:
        state->result = StartPaletteScroll(first, state->count, parameters[0],
            command->length, parameters[1] != 0, parameters + 2);
        break;
    }
}
