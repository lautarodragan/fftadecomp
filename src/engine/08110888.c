/* Complete target [0x08110888, 0x08110FE0), 1880 bytes.
 */
#include "abi/upstream/shubshub/headers-abf21d825bd8/control_flags.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/08110888.c; SHA256 dc7dcbb3bc5a8cb4b50177dbe6f7257ac5f6e24f3df3f5651f884c927bbf9d4d; original notices retained. Local adaptation: hex dump removed from a comment. */

typedef struct {
    u16 phase;
    u8 unknown_02[2];
    u8 *status;
    void *object;
    u8 unknown_0C[8];
    u16 mode;
    u8 unknown_16[6];
} Descriptor;

typedef struct {
    s16 current;
    s16 remaining;
    s16 error;
    s16 step;
    s16 period;
    s16 distance;
} InterpolationState;

typedef struct {
    u8 unknown_00[4];
    s32 y;
    u8 unknown_08[4];
    u16 unknown_0C;
    u8 unknown_0E[6];
} Line;

typedef struct __attribute__((packed)) {
    u16 count;
    u16 values[1];
} LineTable;

typedef struct {
    u8 mode;
    u8 unknown_01;
    s16 x;
    s16 y;
    u8 unknown_06[2];
    s16 scroll;
    u8 unknown_0A[2];
    u8 *status;
    InterpolationState radius;
    void *effect;
    void *actors;
    void *script;
    void *objects[3];
    /* All three are polled in phase 0x103 (0x08110BA0-0x08110BA6); the first
     * is never assigned here. */
    void *texts[3];
    u16 gradient[160];
    u8 unknown_180[2];
    u16 saved_colors[95];
    u8 unknown_240[0xC4];
    void *window;
    void *lines;
    void *gradient_task;
    void *object;
    void *opening_record;
    void *object_record;
    void *fade;
} Payload;

extern const u8 data_088F46CC[];
extern const u8 data_0894A60C[];
extern const u8 data_083A2EDC[];
extern const u8 data_083A2F00[];
extern const u8 data_083A2F08[];
/* Ninety-six halfwords, 0x083A2F18-0x083A2FD7; func_081104DC's table
 * data_083A2FD8 follows it. */
extern const s16 data_083A2F18[];
extern const u8 data_08501C58[];
extern const u8 data_0894D970[];
extern const u8 data_0894D994[];
/* A count of 96 and its 96 halfwords, 0x0894E8A4-0x0894E965, read a byte at a
 * time (0x08110B04-0x08110B0A, 0x08110B20-0x08110B26). */
extern const LineTable data_0894E8A4;
extern u8 data_03003862[];

typedef u32 (*TaskCallback)(void *task, void *descriptor, void *payload);
extern u32 func_081102F4(void *task, void *descriptor, void *payload);
extern u32 func_081104DC(void *task, void *descriptor, void *payload);
extern void *func_08005B6C(TaskCallback callback, u16 payload_size,
                           void *descriptor, void *parent);
extern void func_080D7220(const void *, u8, u8, s16, s16, u16);
extern void *func_080DAB84(u8, u8, u8, void *);
extern void func_080DAC40(void *, s16, s16, u16);
extern void func_080DADFC(void *);
extern void func_080D9BA8(void *, u8);
extern u16 func_080035D0(u8);
extern u16 func_080035A8(u8);
extern void *func_080D4704(const void *, void *);
extern void func_080D47C8(void *, u16);
extern void func_080E0608(InterpolationState *, s16, s16, s16);
extern void func_080E064C(InterpolationState *);
extern u8 func_080E0690(InterpolationState *);
extern void *func_080D3EC0(const void *, u16, void *);
extern void *func_080D3E9C(const void *, void *);
extern void *func_080D3F08(void *);
extern void *func_080DFD8C(const void *, u8, u16, u16, void *);
extern void func_080DBED4(u8, u8, void *, void *);
extern void *func_080E051C(void *);
extern void *func_080D99C0(u8, u32, u32, u16, u16, u16, u16, u16, void *);
extern Line *func_080D9A14(void *);
extern void *func_080D9B64(void *);
extern u8 func_080D48DC(void **, u16);
extern void func_0814186C(const void *source, void *destination, u32 control);
extern void *func_080D3904(void);
extern const u8 *GetBackdropSource(s16);
extern void *func_080D9B18(u32, void *, void *);
extern void *func_080D5CC0(const void *, u16, s16, s16, u16, u8, u8, u32);
extern u8 func_080D5F24(void **, u16);
extern void func_08115ACC(void *);
extern void *func_080DFD68(int, int, void *);
extern void *func_080DFED8(void *);

/* The centre is read before the window is made (0x08110946-0x0811094C, ahead
 * of the call at 0x08110956) and the window is stored after the last register
 * write (0x081109B4-0x081109BA). */
static inline void *open_window(s16 x, s16 y, void *parent)
{
    void *window = func_080DAB84(0, 0, 0, parent);

    func_080DAC40(window, x, y, 144);
    func_080D9BA8(window, 1);
    g_control_flags_03000940.winin_lo = 0x3F & ~func_080035D0(2);
    g_control_flags_03000940.winout_lo = 0x3F;
    g_control_flags_03000940.win0h_hi = 0;
    g_control_flags_03000940.win0h_lo = 0;
    g_control_flags_03000940.win0v_hi = 0;
    g_control_flags_03000940.win0v_lo = 255;
    g_control_flags_03000940.display |= 0x2000;
    return window;
}

/* The task takes the parent's register (0x08110AC2) and is stored after
 * func_080D9BA8 (0x08110B46-0x08110B56).  The table's address is loaded ahead
 * of the first loop, which does not read the table (0x08110ACA). */
static inline void *open_lines(void *parent)
{
    void *task = func_080D99C0(2, 48 << 8, 48 << 8, 120, 80, 0x100, 0x100, 0,
                               parent);
    Line *lines = func_080D9A14(task);
    const LineTable *table = &data_0894E8A4;
    s32 y;
    u16 i;
    u16 j;

    for (i = 0; i < 32; i++)
        lines[i].y = 0;
    y = 80 << 8;
    for (j = 0; j < table->count; j++) {
        lines[i].y = y;
        lines[i].unknown_0C = table->values[j];
        y += 0x100;
        i++;
    }
    for (; i < 160; i++)
        lines[i].y = 0;
    func_080D9BA8(task, 1);
    return task;
}

/* Named, shaped and split as the start_gradient of src/08114910.c (the caller
 * enables the task and stores it), with one state and a colour table in
 * place of three ramps.  The gradient's address is formed before
 * GetBackdropSource is called (0x08110BD8-0x08110BE0). */
static inline void *start_gradient(u16 *gradient, void *parent)
{
    const u16 *colors = (const u16 *)GetBackdropSource(-1);
    InterpolationState index;
    u16 i;

    func_080E0608(&index, 0, 160, 96);
    for (i = 0; i < 96; i++) {
        gradient[i + 32] = colors[index.current];
        func_080E064C(&index);
    }
    return func_080D9B18(16, gradient, parent);
}

/* Six copies: 0x08110C32, 0x08110C90, 0x08110D08, 0x08110D70 and 0x08110E20
 * with the payload's scroll, 0x08110E7C with 0, whose increment is still
 * computed (0x08110EBC-0x08110EC6).  Each reads the task and then the scroll
 * before func_080D9A14 is called (0x08110C90-0x08110C9C), forms the base
 * ahead of the counter (0x08110CA2-0x08110CA8) and steps the scroll as an s16
 * (0x08110CD2-0x08110CDC). */
static inline s16 scroll_lines(void *task, s16 scroll)
{
    Line *lines = func_080D9A14(task);
    s32 y = (scroll + 80) << 8;
    u16 i;

    for (i = 0; i < 96; i++)
        lines[i + 32].y = y + data_083A2F18[i];
    scroll++;
    return scroll;
}

u32 func_08110888(void *task, Descriptor *descriptor, Payload *payload)
{
    switch (descriptor->phase) {
    case 0:
        payload->mode = descriptor->mode;
        payload->status = descriptor->status;
        payload->object = descriptor->object;
        *payload->status = 0;
        payload->x = 120;
        payload->y = 80;
        func_080D7220(data_088F46CC, 0, 2, 0, 0, 0);
        payload->window = open_window(payload->x, payload->y, task);
        payload->texts[1] = func_080D4704(data_0894A60C, task);
        func_080D47C8(payload->texts[1], 0x100);
        payload->texts[2] = func_080D4704(data_0894A60C, task);
        func_080D47C8(payload->texts[2], 0x1D0);
        func_080E0608(&payload->radius, 144, 48, 60);
        payload->script = func_080D3EC0(data_083A2EDC, 30, task);
        payload->opening_record = func_080DFD8C(data_083A2F00, 1, 4, 0, task);
        break;
    /* No test of 1 is left, as it goes where the default goes, but the
     * compares split at 0x103 (0x0811089C), the middle of twelve cases; eleven
     * split at 0x104. */
    case 1:
        break;
    case 0x100:
        func_080E064C(&payload->radius);
        func_080DADFC(payload->window);
        func_080DAC40(payload->window, payload->x, payload->y,
                      payload->radius.current);
        if (func_080E0690(&payload->radius)) {
            /* The ROM passes this descriptor without initialising it. */
            Descriptor effect;

            func_080DBED4(0, 0, 0, 0);
            payload->effect = func_08005B6C(func_081102F4, 0x600, &effect,
                                            task);
            descriptor->phase++;
        }
        break;
    case 0x101:
        payload->effect = func_080E051C(payload->effect);
        if (payload->effect)
            break;
        payload->script = func_080D3F08(payload->script);
        if (payload->script)
            break;
        payload->lines = open_lines(task);
        descriptor->phase++;
        break;
    case 0x102:
        g_control_flags_03000940.win0h_hi = 0;
        g_control_flags_03000940.win0h_lo = 0;
        g_control_flags_03000940.winout_lo = func_080035D0(2) | 0x30;
        payload->window = func_080D9B64(payload->window);
        if (payload->window)
            break;
        descriptor->phase++;
        break;
    case 0x103: {
        void *gradient_task;

        if (!func_080D48DC(payload->texts, 3))
            break;
        payload->script = func_080D3E9C(data_0894D970, task);
        func_0814186C(data_03003862, payload->saved_colors, 95);
        func_0814186C(func_080D3904(), data_03003862, 95);
        gradient_task = start_gradient(payload->gradient, task);
        /* The task is stored after this call (0x08110C22-0x08110C30). */
        func_080D9BA8(gradient_task, 1);
        payload->gradient_task = gradient_task;
        payload->scroll = scroll_lines(payload->lines, payload->scroll);
        descriptor->phase++;
        break;
    }
    case 0x104:
        payload->scroll = scroll_lines(payload->lines, payload->scroll);
        payload->script = func_080D3F08(payload->script);
        if (payload->script)
            break;
        payload->script = func_080D3E9C(data_0894D994, task);
        *payload->status = 3;
        descriptor->phase++;
        break;
    case 0x105:
        payload->scroll = scroll_lines(payload->lines, payload->scroll);
        if (*payload->status != 4)
            break;
        descriptor->phase++;
        break;
    case 0x106: {
        u8 i;

        payload->scroll = scroll_lines(payload->lines, payload->scroll);
        if (*payload->status != 5)
            break;
        for (i = 0; i < 3; i++)
            payload->objects[i] = func_080D5CC0(data_08501C58, i, 120, 80,
                                                0x344, 7, 0, 0);
        payload->object_record = func_080DFD8C(data_083A2F08, 1, 4, 0, task);
        descriptor->phase++;
        break;
    }
    case 0x107:
        payload->scroll = scroll_lines(payload->lines, payload->scroll);
        payload->script = func_080D3F08(payload->script);
        if (payload->script)
            break;
        payload->scroll = scroll_lines(payload->lines, 0);
        if (!func_080D5F24(payload->objects, 3))
            break;
        if (*payload->status != 6)
            break;
        g_control_flags_03000940.display &= ~func_080035A8(2);
        payload->lines = func_080D9B64(payload->lines);
        if (payload->lines)
            break;
        payload->gradient_task = func_080D9B64(payload->gradient_task);
        if (payload->gradient_task)
            break;
        {
            Descriptor actors;

            actors.status = payload->status;
            payload->actors = func_08005B6C(func_081104DC, 0x35C, &actors,
                                            task);
        }
        descriptor->phase++;
        break;
    case 0x108:
        payload->lines = func_080D9B64(payload->lines);
        if (payload->lines)
            break;
        payload->gradient_task = func_080D9B64(payload->gradient_task);
        if (payload->gradient_task)
            break;
        descriptor->phase++;
        break;
    case 0x109:
        if (*payload->status == 7) {
            func_08115ACC(payload->object);
            func_0814186C(payload->saved_colors, data_03003862, 95);
            payload->fade = func_080DFD68(0, 30, task);
            *payload->status = 8;
        }
        payload->actors = func_080E051C(payload->actors);
        if (payload->actors)
            break;
        payload->fade = func_080DFED8(payload->fade);
        if (payload->fade)
            break;
        descriptor->phase = 2;
        break;
    }
    return 0;
}
