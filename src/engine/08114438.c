/* Complete target [0x08114438, 0x0811490E), 1238 bytes.  The two 10-byte
 * initialisers of phase 0x104 are the ROM bytes at 0x08149F4C and 0x08149F56.
 */
#include "abi/upstream/shubshub/headers-abf21d825bd8/control_flags.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/08114438.c; SHA256 d066b5e47da2a0d70041b056f3efe0bf414b0099dfc7585a5a001bfb07c47dab; original notices retained. Local adaptation: hex dump removed from a comment. */

struct Descriptor {
    u16 phase;
    u8 unknown_02[2];
    void **first;
    void **second;
};

struct InterpolationState {
    s16 current;
    s16 remaining;
    s16 error;
    s16 step;
    s16 period;
    s16 distance;
};

struct Payload {
    u16 counter;
    u8 unknown_02[6];
    void **first;
    void **second;
    void *unknown_10[2];
    void *position_child;
    void *sprite;
    void *script;
    void *auxiliary;
    /* Polled in phase 0x104 (0x08114830) and never assigned here.  The task
     * allocator zero-fills the payload (func_08005954), so func_080D4774
     * receives a null task. */
    void *unknown_28;
    void *top;
    void *bottom;
    struct InterpolationState top_width;
    struct InterpolationState bottom_width;
    struct InterpolationState top_height;
    struct InterpolationState bottom_height;
    struct InterpolationState open_width;
    struct InterpolationState open_offset;
    void *record_child;
};

/* Shake offsets {6, 3, 1, 0, 1} and {0, 1, 0, 1, 0}: the original's
 * initializer constants at their ROM addresses, copied by memcpy
 * (0x081443FC) as the original initializers are. */
extern const u16 data_08149F4C[5];
extern const u16 data_08149F56[5];

extern const u8 data_083A38A8[];
extern const u8 data_083A3960[];
extern const u8 data_0894DBDC[];
extern const u8 data_088F15DC[];
extern const u8 data_088F46CC[];
extern const u8 data_0894D69C[];
extern const u8 data_0894BF40[];
extern u16 data_03003860[];
extern u8 data_06005800[];

extern void SetSpritePaused(void *, u8);
extern void *func_080D6098(s16, s16, u16, u8, u16, void **, const void *, void *);
extern void *func_080DFD8C(const void *, u8, u16, u16, void *);
extern void *func_080DAB84(u8, u8, u8, void *);
extern void func_080D9BA8(void *, u8);
extern void *func_080D3E9C(const void *, void *);
extern void func_080E0608(struct InterpolationState *, s16, s16, s16);
extern void func_080E064C(struct InterpolationState *);
extern u8 func_080E0690(struct InterpolationState *);
extern void func_080DABC4(void *, s16, s16, s16, s16, u8);
extern void func_080DADFC(void *);
extern void func_080DAC40(void *, u16, u16, u16);
extern u16 func_080035D0(u8);
extern u16 func_080035A8(u8);
extern void func_080D3EFC(void *);
extern void func_080D49FC(u8, u8, u16, s16, s16);
extern void *func_080D4B64(u8, const void *, u16, u8);
extern void func_0800BDA4(void *, u8);
extern void func_080D7220(const void *, u8, u8, s16, s16, u16);
extern void func_080D3F84(void *, u8, u8);
extern void *func_080D4704(const void *, void *);
/* Called for the two initialisers of phase 0x104 (0x08114762, 0x08114770). */
extern void *memcpy(void *, const void *, unsigned long);
extern void func_080107D4(void *, s16, s16, s16);
/* Observed signed view of the last argument: the ROM passes current >> 3
 * without a zero extension (0x081147E8, 0x08114818).  These are the only two
 * calls of func_0811435C in the ROM. */
extern void func_0811435C(void *, s16, s16, u16, u16, s16);
extern void func_080D9B98(void *);
extern void *func_080D4774(void *);
extern void *func_080D3F08(void *);
extern void func_080D4D14(void *, u8);
extern void *func_080D3AF8(void);
extern void func_08000B20(void *, u16, u32, u16);
extern void *func_080D6134(void *);
extern void *func_080D9B64(void *);

u32 func_08114438(void *task, struct Descriptor *descriptor,
                  struct Payload *payload)
{
    switch (descriptor->phase) {
    case 0:
        payload->first = descriptor->first;
        payload->second = descriptor->second;
        SetSpritePaused(*payload->first, 1);
        break;
    case 1:
        break;
    case 0x100:
        payload->position_child = func_080D6098(120, 96, 0, 1, 2,
            payload->unknown_10, data_083A38A8, task);
        payload->record_child = func_080DFD8C(data_083A3960, 2, 4, 0, task);
        payload->counter = 90;
        descriptor->phase++;
        break;
    case 0x101:
        if (--payload->counter)
            break;
        payload->top = func_080DAB84(1, 0, 0, task);
        payload->bottom = func_080DAB84(0, 0, 0, task);
        func_080D9BA8(payload->top, 1);
        func_080D9BA8(payload->bottom, 1);
        g_control_flags_03000940.winin_lo = 0x3f;
        g_control_flags_03000940.winin_hi = 0x3f;
        g_control_flags_03000940.winout_lo = 0x1f;
        g_control_flags_03000940.win0h_hi = 0;
        g_control_flags_03000940.win0h_lo = 0;
        g_control_flags_03000940.win0v_hi = 0;
        g_control_flags_03000940.win0v_lo = 0xff;
        g_control_flags_03000940.win1h_hi = 0;
        g_control_flags_03000940.win1h_lo = 0;
        g_control_flags_03000940.win1v_hi = 0;
        g_control_flags_03000940.win1v_lo = 0xff;
        g_control_flags_03000940.display |= 0x6000;
        payload->script = func_080D3E9C(data_0894DBDC, task);
        func_080E0608(&payload->open_offset, 12, 0, 4);
        func_080E0608(&payload->open_width, 40, 12, 4);
        descriptor->phase++;
        break;
    case 0x102:
        func_080DABC4(payload->top, 232 - payload->open_offset.current, 0,
                      72 - payload->open_offset.current, 160, 0);
        func_080DABC4(payload->top, payload->open_offset.current + 232, 0,
                      payload->open_offset.current + 72, 160, 1);
        func_080DADFC(payload->bottom);
        func_080DAC40(payload->bottom, 160, 72, payload->open_width.current);
        func_080E064C(&payload->open_offset);
        func_080E064C(&payload->open_width);
        if (++payload->counter > 5) {
            g_control_flags_03000940.winin_lo = 0x3f & ~func_080035D0(3);
            g_control_flags_03000940.winin_hi = 0x3f;
            g_control_flags_03000940.winout_lo = 0x3f & ~func_080035D0(3);
            func_080DADFC(payload->top);
            func_080DADFC(payload->bottom);
            func_080D3EFC(payload->script);
            payload->script = 0;
            g_control_flags_03000940.bldcnt_lo = 0;
            descriptor->phase++;
        }
        break;
    case 0x103:
        func_080D49FC(0, 2, 0, 170, 74);
        payload->sprite = func_080D4B64(0, data_088F15DC, 0x381, 6);
        func_0800BDA4(payload->sprite, 1);
        g_control_flags_03000940.display |= func_080035A8(2);
        func_080E0608(&payload->top_width, 5, 40, 20);
        func_080E0608(&payload->top_height, 10, 80, 20);
        func_080E0608(&payload->bottom_width, 4, 40, 12);
        func_080E0608(&payload->bottom_height, 8, 80, 12);
        func_080D7220(data_088F46CC, 1, 3, 0, 0, 0);
        data_03003860[0x71] = 0x7fff;
        payload->script = func_080D3E9C(data_0894D69C, task);
        func_080D3F84(payload->script, 12, 0xff);
        payload->auxiliary = func_080D4704(data_0894BF40, task);
        payload->counter = 0;
        descriptor->phase++;
        break;
    case 0x104: {
        u16 x_offsets[5];
        u16 y_offsets[5];

        memcpy(x_offsets, data_08149F4C, sizeof(x_offsets));
        memcpy(y_offsets, data_08149F56, sizeof(y_offsets));
        if (payload->counter < 5) {
            u16 x, y, z;

            GetSpritePosition(*payload->first, &x, &y, &z);
            x += x_offsets[payload->counter];
            y += y_offsets[payload->counter];
            func_080107D4(*payload->first, x, y, z);
        }
        payload->counter++;
        func_080E064C(&payload->top_width);
        func_080E064C(&payload->top_height);
        func_0811435C(payload->top, 160, 72, payload->top_width.current,
                      payload->top_height.current,
                      payload->top_height.current >> 3);
        if (payload->counter > 7) {
            func_080E064C(&payload->bottom_width);
            func_080E064C(&payload->bottom_height);
            func_0811435C(payload->bottom, 159, 71,
                          payload->bottom_width.current,
                          payload->bottom_height.current,
                          payload->bottom_height.current >> 3);
        }
        func_080D9B98(payload->top);
        func_080D9B98(payload->bottom);
        payload->unknown_28 = func_080D4774(payload->unknown_28);
        if (payload->unknown_28)
            break;
        if (func_080E0690(&payload->top_width)) {
            g_control_flags_03000940.display &= ~func_080035A8(3);
            g_control_flags_03000940.display &= 0x9fff;
            descriptor->phase++;
        }
        break;
    }
    case 0x105:
        payload->script = func_080D3F08(payload->script);
        if (payload->script)
            break;
        payload->auxiliary = func_080D4774(payload->auxiliary);
        if (payload->auxiliary)
            break;
        func_080D4D14(payload->sprite, 0);
        payload->sprite = 0;
        g_control_flags_03000940.display &= ~func_080035A8(2);
        g_control_flags_03000940.bldcnt_lo = 0;
        func_08000B20(func_080D3AF8(), 0x7380, (u32)data_06005800, 0x400);
        descriptor->phase++;
        break;
    case 0x106:
        payload->position_child = func_080D6134(payload->position_child);
        if (payload->position_child)
            break;
        payload->top = func_080D9B64(payload->top);
        if (payload->top)
            break;
        payload->bottom = func_080D9B64(payload->bottom);
        if (payload->bottom)
            break;
        descriptor->phase = 2;
        break;
    }
    return 0;
}
