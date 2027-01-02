#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/080E61E4.c; SHA256 59003873aa96ed6d794164b89cd4028673ce79a52d30d0bc44b406be4325a72c; original notices retained. Local adaptation: hex dump removed from a comment. */
#include "abi/upstream/shubshub/headers-abf21d825bd8/control_flags.h"

/* Complete [0x080E61E4, 0x080E6590): 940 bytes, 408 instructions. */
typedef struct {
    u16 state;
    u16 unknown_02;
    void *object;
    u8 unknown_08[0xC];
    u16 index;
    u16 selector;
    u32 unknown_18;
} Command080E61E4;

typedef struct InterpolationState {
    s16 current;
    s16 remaining;
    s16 error;
    s16 step;
    s16 period;
    s16 distance;
} InterpolationState;

typedef struct {
    s16 x;
    s16 y;
    u8 index;
    u8 unknown_05[3];
    InterpolationState transition;
    void *object;
    void *actor;
    u8 unknown_1c[4];
    void *outputs[1];
    void *particle;
    void *effect_28;
    void *effect_2c;
    void *bottom;
    void *top;
    void *actor_effect;
    void *effect_3c;
} State080E61E4;

/* One row of a window task's scanline payload (func_080DABB4), in WINxH byte
 * order; the scanline manager hands the rows to HBlank DMA.  src/080D9C58.c,
 * src/080DA968.c and src/0811435C.c declare the same row type.
 *
 * volatile: each byte store through it is preceded by a load of the same
 * byte that nothing reads (0x080E6448, 0x080E6456, 0x080E6490, 0x080E6494);
 * without the qualifier agbcc drops all four. */
typedef struct __attribute__((packed)) {
    volatile u8 right : 8;
    volatile u8 left : 8;
} WindowLine;

/* A row of data_0894DF50, copied into a WindowLine byte for byte. */
typedef struct __attribute__((packed)) {
    u8 right;
    u8 left;
} Span;

/* data_0894DF50: a row count (41) and that many rows, 84 bytes up to the
 * next referenced object (0x0894DFA4).  The ROM reads the count a byte at a
 * time (0x080E62FC, 0x080E637C, 0x080E6482, 0x080E64A0). */
typedef struct __attribute__((packed)) {
    u16 count;
    Span rows[41];
} SpanTable;

extern const SpanTable data_0894DF50;
extern const u8 data_088EA2CC[];
extern const u8 data_088E9C70[];
extern const u8 data_083973A4[];
extern const u8 data_0894D7A8[];
extern const u8 data_08949538[];
extern const u8 data_083973BC[];
extern const u8 data_083973D0[];
extern const u8 data_088F46CC[];

extern void *func_080DD748(void *, s16 *, s16 *, s16 *);
extern void func_080D45D0(const void *, u8, u8, u8, u8);
extern void *func_080D6098(s16, s16, u16, u8, u16, void **, const void *, void *);
extern void *func_080D3E9C(const void *, void *);
extern void *func_080D4704(const void *, void *);
extern void *func_080DCFE4(void *, const void *, u8, u16, u16, void *, s16);
extern void *func_080DFD8C(const void *, u8, u16, u16, void *);
extern void *func_080DAB84(u8, u8, u8, void *);
extern void func_080E0608(InterpolationState *, s16, s16, s16);
extern void func_080D7220(const void *, u8, u8, s16, s16, u16);
extern u8 func_080E0690(InterpolationState *);
extern void func_080E064C(InterpolationState *);
extern void *func_080DABB4(void *);
extern void func_080D9B98(void *);
extern void func_080DAC80(void *, s16, s16, u16, u16);
extern u16 func_080035A8(u8);
extern void *func_080D6134(void *);
extern void *func_080D3F08(void *);
extern void *func_080D4774(void *);
extern void *func_080D9B64(void *);
extern void *func_080DBA5C(void *);

/* The task that 080E6590 starts for each object of its group
 * (func_08005B6C(func_080E61E4, 0x40, ...), passing the object and its
 * number).  0 takes the object's position and loads two palettes.  0x100
 * starts five effect tasks and the scanline tasks of window 1 (top) and
 * window 0 (bottom), sets the window registers, and starts a transition from
 * the table's 41 rows down to 0 in 40 steps.  0x101 takes one step per call:
 * it copies the table rows the step has passed into window 1's rows, clears
 * window 0's 41 rows and draws an ellipse as wide as the current table row
 * into them.  Once the transition has ended it clears the window enable bits
 * and waits for each task to end.  0x102 waits for the actor effect. */
u32 func_080E61E4(void *task, Command080E61E4 *command, State080E61E4 *state)
{
    switch (command->state) {
    case 0:
        state->object = command->object;
        state->index = command->index;
        state->actor = func_080DD748(state->object, &state->x, &state->y, 0);
        func_080D45D0(data_088EA2CC, 6, 0, 0, 1);
        func_080D45D0(data_088E9C70, 7, 0, 0, 1);
        break;
    case 0x100: {
        const SpanTable *table;
        u16 mode;

        state->particle = func_080D6098(state->x, state->y, 0, 1, 1,
            state->outputs, data_083973A4, task);
        state->effect_28 = func_080D3E9C(data_0894D7A8, task);
        state->effect_2c = func_080D4704(data_08949538, task);
        if (state->index & 1)
            mode = 4;
        else
            mode = 2;
        state->actor_effect = func_080DCFE4(state->object, data_083973BC, 12,
            0x32, mode, task, 0x32);
        if (state->index & 1)
            mode = 0x10;
        else
            mode = 8;
        state->effect_3c = func_080DFD8C(data_083973D0, 1, mode | 4, 0, task);
        table = &data_0894DF50;
        state->top = func_080DAB84(1, 0, 0xff, task);
        state->bottom = func_080DAB84(0, 0, 0, task);
        func_080E0608(&state->transition, table->count, 0, 0x28);
        g_control_flags_03000940.win0v_lo = 0xff;
        g_control_flags_03000940.win1v_lo = 0xff;
        func_080D7220(data_088F46CC, 0, 2, 0, 0, 0);
        func_080D7220(data_088F46CC, 1, 3, 0, 0, 0);
        g_control_flags_03000940.win0h_hi = 0;
        g_control_flags_03000940.win0h_lo = 0;
        g_control_flags_03000940.win1h_hi = 0;
        g_control_flags_03000940.win1h_lo = 0xf0;
        g_control_flags_03000940.win0v_hi = state->y - 0x20;
        g_control_flags_03000940.win0v_lo = state->y - 0x20 + table->count;
        g_control_flags_03000940.win1v_hi = 0;
        g_control_flags_03000940.win1v_lo = 0xa0;
        g_control_flags_03000940.display |= 0x2000;
        g_control_flags_03000940.display |= 0x4000;
        command->state++;
        break;
    }
    case 0x101: {
        WindowLine *lines;
        const SpanTable *table;
        u8 end;
        u8 i;
        s16 radius;
        u8 height;
        u8 row;

        if (!func_080E0690(&state->transition)) {
            table = &data_0894DF50;
            end = state->transition.current;
            func_080E064C(&state->transition);
            lines = func_080DABB4(state->top);
            radius = table->rows[state->transition.current].left
                - table->rows[state->transition.current].right;
            radius >>= 1;
            lines += state->y - 0x20;
            lines += state->transition.current;
            for (i = state->transition.current; i < end; i++) {
                lines->right = state->x - 0x14 + table->rows[i].right;
                lines->left = state->x - 0x14 + table->rows[i].left;
                lines++;
            }
            func_080D9B98(state->top);
            lines = func_080DABB4(state->bottom);
            lines += state->y - 0x20;
            for (i = 0; i < table->count; i++) {
                lines->left = 0;
                lines->right = 0;
                lines++;
            }
            if (!func_080E0690(&state->transition)) {
                height = radius >> 2;
                height += height >> 1;
                row = state->y - 0x20 + state->transition.current;
                row++;
                func_080DAC80(state->bottom, state->x, row, radius, height);
                func_080D9B98(state->bottom);
            }
        } else {
            g_control_flags_03000940.display &= ~func_080035A8(2);
            g_control_flags_03000940.display &= 0xdfff;
            state->particle = func_080D6134(state->particle);
            if (state->particle)
                break;
            state->effect_28 = func_080D3F08(state->effect_28);
            if (state->effect_28)
                break;
            g_control_flags_03000940.display &= ~func_080035A8(3);
            g_control_flags_03000940.display &= 0xbfff;
            state->effect_2c = func_080D4774(state->effect_2c);
            if (state->effect_2c)
                break;
            state->bottom = func_080D9B64(state->bottom);
            if (state->bottom)
                break;
            state->top = func_080D9B64(state->top);
            if (state->top)
                break;
            command->state++;
        }
        break;
    }
    case 0x102:
        state->actor_effect = func_080DBA5C(state->actor_effect);
        if (!state->actor_effect)
            command->state = 2;
        break;
    }
    return 0;
}
