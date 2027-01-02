#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/0802A6A0.c; SHA256 cdc295b413e39f25c07c967e786f2e5bd05d9a31b1640237196dd677f5f81362; original notices retained. Local adaptation: hex dump removed from a comment. */

/* Complete [0x0802A6A0, 0x0802AB4C): 1196 bytes, 524 instructions, with the
 * nine-word jump table at 0x0802A6C8 and seven literal pools.
 *
 * The two-digit number picker whose window sibling 0802A5CC opens: up/down
 * step the value by 1 (or by 10 while the tens digit is selected) between 1
 * and the maximum, left/right toggle the selected digit, the two digits are
 * redrawn every frame and a bobbing cursor sprite sits under the selected one.
 */

typedef struct {
    u8 unknown_00[0x10];
    u8 x;
    u8 y;
    u8 width;
    u8 height;
    u8 unknown_14[0x18];
} Window0802A6A0;

/* The tile panel the digits are drawn into: func_0802AB64 reads its buffer
 * at +0x0C and its palette byte at +0x1F. */
typedef struct {
    u8 unknown_00[0x0C];
    u16 *buffer;
    u8 unknown_10[0x0C];
    u16 tile;
    u8 unknown_1E;
    u8 palette;
    u8 unknown_20[0x0C];
} Panel0802A6A0;

typedef struct {
    Window0802A6A0 window;
    Panel0802A6A0 panel;
    u8 unknown_58[0x1C];
    void *text;
    u8 timer;
    s8 value;
    s8 max;
    u8 unknown_7B;
    u8 digit;
    u8 unknown_7D;
    u16 base_tile;
    u8 phase;
} Picker0802A6A0;

typedef struct {
    u16 unknown_00;
    u16 pressed;
    u16 repeat;
} Input0802A6A0;

typedef struct {
    u8 unknown_00[0x10];
    u8 *tiles;
} TileState0802A6A0;

extern Input0802A6A0 data_03000000;
extern TileState0802A6A0 data_030008B0;
extern const u8 data_083916B8[];
extern u8 func_08017180(void *window);
extern void func_08017508(void *window, u8 appearance);
extern void func_080023D0(void *input);
extern void func_08141540(u32 sound);
extern void func_0802979C(void *context, void *tiles, u32 number,
                          u32 digits, u32 style);
extern void func_0802AB64(Panel0802A6A0 *panel, u16 index, u16 value,
                          u8 offset, u8 count, u16 tag, u8 flag);
extern void func_0802AC14(void *window, u16 *source, u8 x, u8 y, u8 height);
extern void func_08001CF0(const void *source, s32 x, s32 y, u8 mode,
                          u8 first_flag, u8 second_flag, u8 third_flag,
                          u8 fourth_flag, u32 value, u8 count, u32 extra);
extern void func_0802A370(u8 x, u8 y, u8 width, u8 height);

u8 func_0802A6A0(Picker0802A6A0 *state)
{
    u16 palette[2];
    u8 *tiles;
    u16 *buffer;

    switch (state->phase) {
    case 0:
        if (!func_08017180(&state->window))
            break;
        state->panel.palette = 12;
        state->panel.buffer[1] = state->base_tile | 0xB000;
        state->panel.buffer[state->window.width + 1] =
            (state->base_tile + 1) | 0xB000;
        func_0802AB64(&state->panel, 2, state->panel.tile, state->window.width,
                      2, state->panel.palette, 1);
        func_0802AC14(&state->window, state->panel.buffer, state->window.x,
                      state->window.y, state->window.height);
        state->timer = 0;
        state->phase = 1;
        break;
    case 1: {
        /* Read with ldrb at 0x0802A770, unlike the ldrsb reads of the
           field itself. */
        u8 old = state->value;

        if (data_03000000.repeat & 0x40) {
            func_080023D0(&data_03000000);
            if (state->digit & 1)
                state->value += 10;
            else
                state->value += 1;
            if (state->max < state->value)
                state->value = state->max;
        } else if (data_03000000.repeat & 0x80) {
            func_080023D0(&data_03000000);
            if (state->digit & 1)
                state->value -= 10;
            else
                state->value -= 1;
            if (state->value < 1)
                state->value = 1;
        }
        if (old != state->value)
            func_08141540(0x6D);
        if (data_03000000.repeat & 0x30) {
            func_080023D0(&data_03000000);
            state->digit++;
            func_08141540(0x6D);
        }
        /* Both digits keep palette 11; each arm stores its own digit's
           entry first (0x0802A84C and 0x0802A8A4). */
        /* value is s8, so each quotient and remainder is narrowed back to s8
           (lsls/asrs #24 after the runtime calls, 0x0802A860 onwards). */
        tiles = data_030008B0.tiles + state->panel.tile * 32;
        if (state->digit & 1) {
            palette[0] = 11;
            palette[1] = 11;
            func_0802979C(state->text, tiles, state->value / 10, 1, 0);
            func_0802979C(state->text, tiles + 0x40, state->value % 10, 1, 5);
        } else {
            palette[1] = 11;
            palette[0] = 11;
            func_0802979C(state->text, tiles, state->value / 10, 1, 5);
            func_0802979C(state->text, tiles + 0x40, state->value % 10, 1, 0);
        }
        buffer = state->panel.buffer;
        buffer[2] = (buffer[2] & 0xFFF) | (palette[0] << 12);
        buffer[state->window.width + 2] =
            (buffer[state->window.width + 2] & 0xFFF) | (palette[0] << 12);
        buffer[3] = (buffer[3] & 0xFFF) | (palette[1] << 12);
        buffer[state->window.width + 3] =
            (buffer[state->window.width + 3] & 0xFFF) | (palette[1] << 12);
        func_0802AC14(&state->window, buffer, state->window.x,
                      state->window.y, state->window.height);
        state->timer += 10;
        /* The cursor sits under the selected digit: column 3 for the tens,
           4 for the ones (mvns/ands #1 at 0x0802A962). */
        func_08001CF0(data_083916B8,
                      (state->window.x + 3 + (~state->digit & 1)) * 8,
                      (state->window.y + 3) * 8 - ((state->timer & 0x7F) >> 4),
                      0, 0, 0, 1, 0, 0, 0, 0);
        break;
    }
    case 2:
        tiles = data_030008B0.tiles + state->panel.tile * 32;
        buffer = state->panel.buffer;
        palette[0] = 11;
        palette[1] = 11;
        func_0802979C(state->text, tiles, state->value / 10, 1, 5);
        func_0802979C(state->text, tiles + 0x40, state->value % 10, 1, 5);
        buffer[2] = (buffer[2] & 0xFFF) | (palette[0] << 12);
        buffer[state->window.width + 2] =
            (buffer[state->window.width + 2] & 0xFFF) | (palette[0] << 12);
        buffer[3] = (buffer[3] & 0xFFF) | (palette[1] << 12);
        buffer[state->window.width + 3] =
            (buffer[state->window.width + 3] & 0xFFF) | (palette[1] << 12);
        func_0802AC14(&state->window, state->panel.buffer, state->window.x,
                      state->window.y, state->window.height);
        func_08001CF0(data_083916B8,
                      (state->window.x + 3 + (~state->digit & 1)) * 8,
                      (state->window.y + 2) * 8, 0, 0, 0, 1, 0, 0, 0, 0);
        state->phase = 3;
        break;
    case 3:
        func_08001CF0(data_083916B8,
                      (state->window.x + 3 + (~state->digit & 1)) * 8,
                      (state->window.y + 2) * 8, 0, 0, 0, 1, 0, 0, 0, 0);
        break;
    /* The bodies run 4, 6, 5, 7 in the ROM (0x0802AAE0, 0x0802AAF0,
       0x0802AB12, 0x0802AB22). */
    case 4:
        func_08017508(&state->window, 0x10);
        state->phase = 6;
        break;
    case 6:
        if (func_08017180(&state->window)) {
            state->phase = 8;
            func_0802A370(0, 0, 0, 0);
        }
        break;
    case 5:
        func_08017508(&state->window, 0x10);
        state->phase = 7;
        break;
    case 7:
        if (func_08017180(&state->window))
            state->phase = 8;
        break;
    case 8:
        /* The table has nine entries, bounded by cmp #8 at 0x0802A6B2. */
        break;
    }
    return state->phase;
}
