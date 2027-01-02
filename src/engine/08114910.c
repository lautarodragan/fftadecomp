/* Complete target [0x08114910, 0x08114DBC), 1196 bytes.
 * Registered by func_08115560 with a 0x1A0-byte payload.
 */
#include "abi/upstream/shubshub/headers-abf21d825bd8/control_flags.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/08114910.c; SHA256 8477402438fdb8ed3b9bc923bd067b72294c5ff0dd8574b5df2b012701d27223; original notices retained. Local adaptation: hex dump removed from a comment. */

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
    void *object;
    void *scaled_object;
    struct InterpolationState first_x;
    struct InterpolationState second_x;
    struct InterpolationState first_y;
    struct InterpolationState second_y;
    u16 gradient[160];
    void *gradient_task;
    struct InterpolationState spin;
    void *script;
    void *record_child;
};

extern const u8 data_088F46CC[];
extern const u8 data_083A3970[];
extern const u8 data_083A3992[];
extern const u8 data_083A399C[];
/* Twenty halfwords rising from 0x100 to 0x2000, 0x083A39A6-0x083A39CD; the
 * script data_083A39CE (src/081151A0.c) follows it. */
extern const s16 data_083A39A6[];
extern const u8 data_08505FA4[];
extern u16 data_03003860[];

extern void func_080E0608(struct InterpolationState *, s16, s16, s16);
extern void func_080E064C(struct InterpolationState *);
extern u8 func_080E0690(struct InterpolationState *);
extern void func_080107D4(void *, s16, s16, s16);
extern void RemoveSprite(void *);
extern void func_080D7220(const void *, u8, u8, s16, s16, u16);
extern void *func_080D9B18(u32, void *, void *);
extern void func_080D9BA8(void *, u8);
extern void *func_080D3E9C(const void *, void *);
extern void *func_080D3F08(void *);
extern void *func_080D5CC0(const void *, u16, s16, s16, s16, u8, u8, u8);
extern void HideSpriteWhenFinished(void *);
extern void *func_080DFD8C(const void *, u8, u16, u16, void *);
extern void SetSpriteOrder(void *, s16);
extern void SetSpriteAffine(void *, u8);
extern void SetSpriteDoubleSize(void *, u8);
extern void SetSpriteScale(void *, s16, s16, u16);
extern void *func_080D3904(void);
extern void SetBackdropColors(const u16 *);
extern u16 func_080035A8(u8);
extern void *func_080D9B64(void *);

/* Builds the colour table of phase 0 again and starts the task that shows
 * it.  In this second build all six calls take a state's address straight
 * from sp (0x08114B3C-0x08114B54, 0x08114B6C-0x08114B78) and the loads go
 * through three further copies (0x08114B60-0x08114B6A); phase 0, the same
 * statements in the body, keeps one register for the calls and the loads of
 * a state (r5, r4: 0x081149A8-0x081149EA). */
static inline void *start_gradient(u16 *gradient, void *parent)
{
    struct InterpolationState red, green, blue;
    u16 i;

    func_080E0608(&red, 0, 9, 160);
    func_080E0608(&green, 0, 14, 160);
    func_080E0608(&blue, 0, 25, 160);
    for (i = 0; i < 160; i++) {
        func_080E064C(&red);
        func_080E064C(&green);
        func_080E064C(&blue);
        gradient[i] = red.current | (green.current << 5)
            | (blue.current << 10);
    }
    data_03003860[0x71] = 0;
    return func_080D9B18(0x71, gradient, parent);
}

u32 func_08114910(void *task, struct Descriptor *descriptor,
                  struct Payload *payload)
{
    switch (descriptor->phase) {
    case 0: {
        struct InterpolationState red, green, blue;
        u16 i;

        payload->first = descriptor->first;
        payload->second = descriptor->second;
        func_080E0608(&red, 0, 9, 160);
        func_080E0608(&green, 0, 14, 160);
        func_080E0608(&blue, 0, 25, 160);
        for (i = 0; i < 160; i++) {
            func_080E064C(&red);
            func_080E064C(&green);
            func_080E064C(&blue);
            payload->gradient[i] = red.current | (green.current << 5)
                | (blue.current << 10);
        }
        break;
    }
    case 0x100: {
        u16 x, y, z;

        GetSpritePosition(*payload->first, &x, &y, &z);
        func_080E0608(&payload->first_x, x, x + 112, 20);
        func_080E0608(&payload->first_y, y, y + 56, 20);
        func_080E0608(&payload->second_x, 240, 352, 20);
        func_080E0608(&payload->second_y, 160, 216, 20);
        g_control_flags_03000940.win0h_hi = 0;
        g_control_flags_03000940.win0h_lo = 120;
        g_control_flags_03000940.win0v_hi = 0;
        g_control_flags_03000940.win0v_lo = 160;
        g_control_flags_03000940.winin_lo = 0x2f;
        g_control_flags_03000940.winout_lo = 0x3f;
        g_control_flags_03000940.display |= 0x2000;
        descriptor->phase++;
        break;
    }
    case 0x101:
        func_080E064C(&payload->first_x);
        func_080E064C(&payload->second_x);
        func_080E064C(&payload->first_y);
        func_080E064C(&payload->second_y);
        func_080107D4(*payload->first, payload->first_x.current,
                      payload->first_y.current, 0);
        func_080107D4(*payload->second, payload->second_x.current,
                      payload->second_y.current, 0);
        if (func_080E0690(&payload->first_x)) {
            void *gradient_task;

            g_control_flags_03000940.display &= 0xdfff;
            RemoveSprite(*payload->first);
            *payload->first = 0;
            RemoveSprite(*payload->second);
            *payload->second = 0;
            func_080D7220(data_088F46CC, 1, 3, 0, 0, 0);
            data_03003860[0x71] = 0x65c9;
            gradient_task = start_gradient(payload->gradient, task);
            /* The task is stored after this call (0x08114BB4-0x08114BC2). */
            func_080D9BA8(gradient_task, 1);
            payload->gradient_task = gradient_task;
            payload->script = func_080D3E9C(data_083A3992, task);
            payload->counter = 50;
            descriptor->phase++;
        }
        break;
    case 0x102:
        if (payload->counter && --payload->counter)
            break;
        payload->script = func_080D3F08(payload->script);
        if (payload->script)
            break;
        g_control_flags_03000940.bldcnt_lo = 0;
        descriptor->phase++;
        break;
    case 0x103:
        payload->object = func_080D5CC0(data_08505FA4, 2, 120, 80, 0x388, 9,
                                        0, 0);
        HideSpriteWhenFinished(payload->object);
        payload->record_child = func_080DFD8C(data_083A3970, 1, 4, 0, task);
        payload->counter = 50;
        descriptor->phase++;
        break;
    case 0x104:
        if (--payload->counter)
            break;
        payload->scaled_object = func_080D5CC0(data_08505FA4, 3, 120, 80,
                                               0x388, 9, 0, 0);
        SetSpriteOrder(payload->scaled_object, -1);
        SetSpriteAffine(payload->scaled_object, 1);
        SetSpriteDoubleSize(payload->scaled_object, 1);
        func_080E0608(&payload->spin, 0, 128, 20);
        descriptor->phase++;
        break;
    case 0x105:
        func_080E064C(&payload->spin);
        payload->counter++;
        /* BUG: the counter is stepped (0x08114CEC-0x08114CF2) before it
         * indexes the 20-entry table (0x08114CF8-0x08114D00), so the 20th
         * and last call reads index 20: 0x00BF at 0x083A39CE, the first
         * halfword of the script data_083A39CE.  SetSpriteScale only stores
         * it, and the object is unlinked later in the same call
         * (0x08114D1E), so nothing is drawn from it.  Entry 0 (0x0100) is
         * the scale the object already has from the creation template
         * data_08149828, so the table is otherwise used in full.
         * docs/bugs/08114910/ has the case. */
#ifdef BUGFIX
        if (payload->counter < 20)
#endif
        SetSpriteScale(payload->scaled_object, data_083A39A6[payload->counter],
                      data_083A39A6[payload->counter],
                      payload->spin.current << 8);
        if (payload->counter > 19) {
            RemoveSprite(payload->object);
            payload->object = 0;
            RemoveSprite(payload->scaled_object);
            payload->scaled_object = 0;
            payload->counter = 10;
            descriptor->phase++;
        }
        break;
    case 0x106:
        if (payload->counter && --payload->counter)
            break;
        SetBackdropColors((const u16 *)func_080D3904() + 96);
        payload->script = func_080D3E9C(data_083A399C, task);
        descriptor->phase++;
        break;
    case 0x107:
        payload->script = func_080D3F08(payload->script);
        if (payload->script)
            break;
        g_control_flags_03000940.display &= ~func_080035A8(3);
        descriptor->phase++;
        break;
    case 0x108:
        payload->gradient_task = func_080D9B64(payload->gradient_task);
        if (payload->gradient_task)
            break;
        descriptor->phase = 2;
        break;
    }
    return 0;
}
