/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/080F29B4.c
 * Original SHA-256: 13a7362fce6ea14a160310bb00b41295c3a5b41120b265e02b7a14ba95e64a29
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * Local adaptation: hex dump removed from a comment.
 */
/* Complete target [0x080F29B4, 0x080F2CDC): 808 bytes, 360 instructions,
 * including the literal pools.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"
#include "abi/upstream/shubshub/pin-ee15e505/control_flags.h"

typedef struct {
    u16 state;
    u16 unknown_02;
    void *unknown_04;
} Event080F29B4;

typedef struct {
    s16 current;
    s16 remaining;
    s16 error;
    s16 step;
    s16 period;
    s16 distance;
} Interpolation080F29B4;

typedef struct {
    s32 x;
    s32 y;
    u8 unknown_08[4];
    u16 unknown_0C;
    u8 unknown_0E[6];
} Line080F29B4;

typedef struct __attribute__((packed)) {
    u16 count;
    u16 values[1];
} LineTable080F29B4;

typedef struct {
    s16 x;
    s16 y;
    u8 unknown_04[2];
    s16 scroll_x;
    s16 scroll_y;
    u8 unknown_0A[2];
    void *outputs[3];
    void *particle;
    void *sequence;
    void *animation;
    void *window;
    void *lines;
    void *unknown_2C;
    u8 unknown_30[4];
    Interpolation080F29B4 width;
    Interpolation080F29B4 height;
} State080F29B4;

extern const u8 data_0839A838[];
extern const u8 data_088F58D4[];
extern const LineTable080F29B4 data_0894EA0C;
extern const u8 data_0894D69C[];
extern const u8 data_0894B580[];

extern void *func_080D6098(s16 x, s16 y, u16 depth, u8 mode, u16 count,
                           void **outputs, const void *entries, void *parent);
extern void func_080D73AC(const void *position, u8 bank, u8 layer, s16 x,
                          s16 y, u8 wrap);
extern void *func_080DAB84(u8 first, u8 second, u8 third, void *parent);
extern u16 func_080035D0(u8 index);
extern u16 func_080035A8(u8 index);
extern void *func_080D99C0(u8 channel, u32 first, u32 second, u16 value0,
                           u16 value1, u16 value2, u16 value3, u16 value4,
                           void *parent);
extern Line080F29B4 *func_080D9A14(void *task);
extern void func_080D9BA8(void *task, u8 enabled);
extern void func_08003620(u8 value);
extern void func_080E0608(Interpolation080F29B4 *state, s16 start, s16 end,
                          s16 duration);
extern void func_080E064C(Interpolation080F29B4 *state);
extern u8 func_080E0690(Interpolation080F29B4 *state);
extern void *func_080D3E9C(const void *sequence, void *parent);
extern void *func_080D4704(const void *value, void *parent);
extern void func_080DAA10(void *task, u16 x, u16 y, u16 width, u16 height);
extern void func_080D9B98(void *task);
extern void *func_080D4774(void *task);
extern void *func_080D3F08(void *object);
extern void *func_080D6134(void *task);
extern void *func_080D9B64(void *task);

/* The steps of advance_scanlines in src/080F9524.c, for scanlines 56 to 159
 * and with i << 8 in place of its offset table.  The ROM has this body twice,
 * at 0x080F2B60-0x080F2BC4 (phase 0x101) and 0x080F2C02-0x080F2C56 (phase
 * 0x102), each forming the task, &scroll_x and &scroll_y before the test. */
static inline void scroll_lines(void *task, s16 *x, s16 *y)
{
    if (task) {
        Line080F29B4 *lines = func_080D9A14(task);
        s32 line_x = (*x >> 2) << 8;
        s32 line_y = (*y >> 1) << 8;
        u16 i;

        for (i = 0; i < 104; i++) {
            lines[i + 56].x = line_x;
            lines[i + 56].y = line_y + (i << 8);
        }
        (*x)--;
        (*y)--;
    }
}

/* The steps of create_scanlines in src/080F9524.c: the line task for a
 * window that reaches 40 pixels left and right of (120, 108) and 52 above and
 * below it, its per-line parameters from the table, then the task is enabled
 * and BG mode 1 selected. */
static inline void *open_lines(void *owner)
{
    void *task = func_080D99C0(2, 40 << 8, 52 << 8, 120, 108, 0x100, 0x100,
                               0, owner);
    Line080F29B4 *lines = func_080D9A14(task);
    const LineTable080F29B4 *table = &data_0894EA0C;
    u16 i;

    for (i = 0; i < table->count; i++)
        lines[i + 56].unknown_0C = table->values[i];
    func_080D9BA8(task, 1);
    func_08003620(1);
    return task;
}

/* Draws the window's four sides around (120, 108); width and height are half
 * its size (src/080DAA10.c).  They have the type of Interpolation080F29B4's
 * `current`. */
static inline void draw_window(State080F29B4 *s, s16 width, s16 height)
{
    func_080DAA10(s->window, 120, 108, width, height);
    func_080D9B98(s->window);
}

u32 func_080F29B4(void *owner, Event080F29B4 *event, State080F29B4 *s)
{
    switch (event->state) {
    case 0:
        s->unknown_2C = event->unknown_04;
        s->x = 120;
        s->y = 56;
        break;
    case 0x100: {
        void *window;

        s->particle = func_080D6098(s->x, s->y, 0, 1, 3, s->outputs,
                                    data_0839A838, owner);
        func_080D73AC(data_088F58D4, 0, 2, 0, 0, 1);
        window = func_080DAB84(0, 0, 0, owner);
        g_control_flags_03000940.winin_lo = 0x3F;
        g_control_flags_03000940.winout_lo = 0x3F & ~func_080035D0(2);
        g_control_flags_03000940.win0h_hi = 0;
        g_control_flags_03000940.win0h_lo = 0;
        g_control_flags_03000940.win0v_hi = 0;
        g_control_flags_03000940.win0v_lo = 255;
        g_control_flags_03000940.display |= 0x2000;
        s->window = window;
        s->lines = open_lines(owner);
        func_080E0608(&s->width, 0, 40, 24);
        func_080E0608(&s->height, 0, 52, 24);
        s->sequence = func_080D3E9C(data_0894D69C, owner);
        s->animation = func_080D4704(data_0894B580, owner);
        event->state++;
        break;
    }
    case 0x101:
        scroll_lines(s->lines, &s->scroll_x, &s->scroll_y);
        func_080E064C(&s->width);
        func_080E064C(&s->height);
        draw_window(s, s->width.current, s->height.current);
        if (func_080E0690(&s->width))
            event->state++;
        break;
    case 0x102:
        scroll_lines(s->lines, &s->scroll_x, &s->scroll_y);
        if ((s->animation = func_080D4774(s->animation)))
            break;
        if ((s->sequence = func_080D3F08(s->sequence)))
            break;
        if ((s->particle = func_080D6134(s->particle)))
            break;
        if ((s->window = func_080D9B64(s->window)))
            break;
        if ((s->lines = func_080D9B64(s->lines)))
            break;
        g_control_flags_03000940.display &= ~func_080035A8(2);
        func_08003620(0);
        g_control_flags_03000940.display &= ~0x2000;
        event->state = 2;
        break;
    }
    return 0;
}
