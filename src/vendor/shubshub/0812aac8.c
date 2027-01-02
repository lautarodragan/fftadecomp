#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h" /* Imported shubshub/fftadecomp f6df61ff17768901c47265fab4b261ca541e802c src/0812AAC8.c; original notices retained; no additional license grant. */

// Complete target: [0x0812AAC8, 0x0812AC08), 320 bytes.

typedef struct {
    u8 unknown_000[0x2F6];
    u8 record;
    u8 unknown_2F7[0x310 - 0x2F7];
    u8 index;
    u8 group;
    u8 name[20];
    u8 length;
} NameEntry;

typedef struct {
    u16 held;
    u16 unknown_02;
    u16 pressed;
} InputState;

extern InputState gKeys;

extern void CancelKeyRepeat(InputState *input);
extern void PlaySound(u32 sound);
extern void CpuSet(const void *source, void *destination, u32 control);
extern u16 func_0812B538(NameEntry *state, u8 record, u8 index, u8 group);
extern u16 func_0812B184(NameEntry *state);
extern void func_0812AE8C(NameEntry *state);

void func_0812AAC8(NameEntry *state)
{
    u8 saved[20];

    if (gKeys.pressed & 1) {
        u16 glyph;

        CancelKeyRepeat(&gKeys);
        PlaySound(0x64);
        CpuSet(state->name, saved, 10);
        glyph = func_0812B538(state, state->record, state->index, state->group);
        state->name[state->length * 2] = glyph >> 8;
        state->name[state->length * 2 + 1] = glyph;
        state->length++;
        glyph = func_0812B184(state);
        state->length--;
        if (glyph > 0x57)
            CpuSet(saved, state->name, 10);
        else if (state->length < 8)
            state->length++;
        func_0812AE8C(state);
    } else if (gKeys.pressed & 2) {
        CancelKeyRepeat(&gKeys);
        PlaySound(0x68);
        if (state->length == 8
            && (state->name[state->length * 2] != 0x40
                || state->name[state->length * 2 + 1] != 0x73)) {
            state->name[state->length * 2] = 0x40;
            state->name[state->length * 2 + 1] = 0x73;
        } else {
            if (state->length != 0)
                state->length--;
            state->name[state->length * 2] = 0x40;
            state->name[state->length * 2 + 1] = 0x73;
        }
        func_0812AE8C(state);
    }
}
