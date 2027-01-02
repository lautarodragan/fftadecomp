#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/080FA76C.c; SHA256 e056350925a6ee919736d5c8ec1060d5c6bdc2aa2306ed278b9d0fa5e75b050f; original notices retained. Local adaptation: hex dump removed from a comment. */
#include "abi/upstream/shubshub/headers-abf21d825bd8/control_flags.h"

/* Complete target [0x080FA76C, 0x080FACF8), 1420 bytes.
 */
typedef struct {
    u16 state;
    u16 unknown_02;
    void *object;
    u8 unknown_08[12];
    s16 kind;
    u16 option;
} Descriptor080FA76C;

typedef struct {
    s16 current;
    s16 remaining;
    s16 error;
    s16 step;
    s16 period;
    s16 distance;
} Interpolation080FA76C;

typedef struct {
    u8 kind;
    u8 timer;
    u8 option;
    u8 ready;
    s16 x;
    s16 y;
    void *output;
    void *coordinate_result;
    void *child;
    void *loader;
    void *object;
    void *scene;
    void *background;
    void *particle_output;
    u32 unknown_28;
    void *particle;
    void *task_a;
    void *task_b;
    u32 unknown_38;
    void *attachment;
    void *effect;
    Interpolation080FA76C fade;
} State080FA76C;

typedef struct {
    s32 texture_x;
    s32 texture_y;
    s16 screen_x;
    s16 screen_y;
    s16 scale_x;
    s16 scale_y;
    u16 angle;
} AffineSource080FA76C;

typedef struct {
    s16 pa;
    s16 pb;
    s16 pc;
    s16 pd;
    s32 x;
    s32 y;
} AffineTransform080FA76C;

extern const void *const data_0839C964[];
extern const u8 data_0839C96C[];
extern const u8 data_0839C970[];
extern const void *const data_0839C9D0[];
extern const void *const data_0839C9D8[];
extern const void *const data_0839C9E0[];
extern const u16 data_0839C9E8[];
extern const s16 data_0839C9EC[];
extern const u8 data_0839CA0C[][20];
extern const u8 data_0839CA34[];
extern const u8 data_0839CA38[];
extern const u8 data_0839CA40[];
extern const u8 data_0839CA48[];
extern const u8 data_0839CA4A[];
extern const u8 data_0894D9E4[];

extern void *func_080E03F8(void *, const void *, u8, u8, u32, void *);
extern void func_080D38B4(void);
extern void *func_080E05DC(void *);
extern u8 func_080D3B54(void *);
extern void *func_080DDF68(void *, void **, u16, u8, u8 *, const void *, u16, u16, void *);
extern void func_080D8CD4(void *);
extern u8 func_080D8B4C(void);
extern void *func_080DD4A4(void *, u8);
extern void *func_080DD748(void *, s16 *, s16 *, s16 *);
extern u8 func_080DD73C(void *);
extern void *func_080D6098(s16, s16, u16, u8, u16, void *, const void *, void *);
extern void func_080D6180(void *);
extern void *func_080D4704(const void *, void *);
extern void *func_080DFD8C(const void *, u8, u16, u16, void *);
extern void *func_080D6134(void *);
extern void *func_080D4774(void *);
extern void func_080D49FC(u8, u8, u16, s16, s16);
extern void func_0800BC90(u32, u32, u32);
extern void *func_080D4B64(u8, const void *, u16, u8);
extern void SetDisplayMode(u8);
extern u32 GetBackgroundDisplayBit(u8);
extern void BgAffineSet(const AffineSource080FA76C *, AffineTransform080FA76C *, int);
extern void SetBackgroundMatrix(const AffineTransform080FA76C *, u8);
extern void *func_080D3E9C(const void *, void *);
extern void func_080E0608(Interpolation080FA76C *, s16, s16, u16);
extern void func_080E064C(Interpolation080FA76C *);
extern u8 func_080E0690(Interpolation080FA76C *);
extern void *func_080DCFE4(void *, const void *, u8, u16, u16, void *, s16);
extern u8 func_080DE1F0(void *);
extern void *func_080D3F08(void *);
extern void *func_080D4D2C(void *, u8);
extern void *func_080DBA5C(void *);

/* The ROM carries this block five times, instruction for instruction, at
 * 0x080FA9A8, 0x080FAA22, 0x080FAA98, 0x080FAB3C and 0x080FABBA.  Each copy
 * reads kind, x, y and scale_y once, in that order, ahead of the first store
 * to the source block (0x080FAA22-0x080FAA36), and all five share the one
 * source block at sp+0x14 and the one result at sp+0x28.  The horizontal
 * scale 0x100 and the zero angle are in every copy.  func_080D6E30
 * (src/080D6E30.c) is the out-of-line relative that takes them as arguments. */
static inline void set_affine_080FA76C(u8 kind, s16 x, s16 y, s16 scale_y)
{
    AffineSource080FA76C src;
    AffineTransform080FA76C dst;

    src.texture_x = data_0839CA48[kind] << 8;
    src.texture_y = data_0839CA4A[kind] << 8;
    src.screen_x = x;
    src.screen_y = y;
    src.scale_x = 0x100;
    src.scale_y = scale_y;
    src.angle = 0;
    BgAffineSet(&src, &dst, 1);
    SetBackgroundMatrix(&dst, 2);
}

u32 func_080FA76C(void *owner, Descriptor080FA76C *desc, State080FA76C *state)
{
    u8 count;

    switch (desc->state) {
    case 0:
        state->kind = 0;
        if (desc->kind == 0xB8)
            state->kind = 1;
        state->option = desc->option;
        state->object = desc->object;
        count = data_0839C96C[state->kind];
        if (state->option)
            count = 0;
        state->loader = func_080E03F8(state->object,
            data_0839C964[state->kind], count, 0, 0, owner);
        break;
    case 1:
        func_080D38B4();
        break;
    case 0x100:
        state->loader = func_080E05DC(state->loader);
        if (state->loader)
            break;
        if (func_080D3B54(state->object)) {
            desc->state = 2;
            break;
        }
        state->scene = func_080DDF68(state->object, &state->output, 0x8007, 1,
            &state->ready, data_0839CA34, 5, 0, owner);
        desc->state++;
        break;
    case 0x101:
        if (state->ready) {
            func_080D8CD4(state->object);
            desc->state++;
        }
        break;
    case 0x102:
        if (func_080D8B4C())
            break;
        state->child = func_080DD4A4(state->object, 0);
        state->coordinate_result = func_080DD748(state->child, &state->x,
            &state->y, 0);
        if (func_080DD73C(state->output))
            state->y -= 8;
        state->particle = func_080D6098(state->x, state->y - 0x40, 0, 1, 1,
            &state->particle_output, data_0839C9D0[state->kind], owner);
        func_080D6180(state->particle);
        state->task_b = func_080D4704(data_0839C9D8[state->kind], owner);
        state->effect = func_080DFD8C(data_0839CA38, 1, 4, 0, owner);
        desc->state++;
        break;
    case 0x103:
        state->particle = func_080D6134(state->particle);
        if (state->particle)
            break;
        state->task_b = func_080D4774(state->task_b);
        if (state->task_b)
            break;
        func_080D49FC(0, 2, 1, state->x, state->y - 0x40);
        func_0800BC90(0, 0, 2);
        state->background = func_080D4B64(0, data_0839C9E0[state->kind],
            data_0839C9E8[state->kind], 6);
        SetDisplayMode(1);
        {
            u32 mask = GetBackgroundDisplayBit(2);
            u16 flags = gDisplayRegisters.display;
            flags |= mask;
            gDisplayRegisters.display = flags;
        }
        set_affine_080FA76C(state->kind, state->x, state->y - 0x40, 0x100);
        state->task_a = func_080D3E9C(data_0894D9E4, owner);
        state->timer = 30;
        desc->state++;
        break;
    case 0x104:
        if (--state->timer)
            break;
        desc->state++;
        /* fall through: 0x080FAA20 runs on into 0x080FAA22 */
    case 0x105:
        set_affine_080FA76C(state->kind, state->x, state->y - 0x40,
            data_0839C9EC[state->timer]);
        if (++state->timer >= 15)
            desc->state++;
        break;
    case 0x106:
        set_affine_080FA76C(state->kind, state->x, state->y - 0x40,
            -data_0839C9EC[state->timer - 1]);
        if (--state->timer == 0) {
            state->timer = 24;
            desc->state++;
        }
        break;
    case 0x107:
        if (--state->timer)
            break;
        func_080E0608(&state->fade, 0, -8, 4);
        desc->state++;
        break;
    case 0x108:
        func_080E064C(&state->fade);
        set_affine_080FA76C(state->kind, state->x,
            state->y - 0x40 + state->fade.current, -0x100);
        if (func_080E0690(&state->fade)) {
            func_080E0608(&state->fade, -8, 32, 10);
            desc->state++;
        }
        break;
    case 0x109:
        func_080E064C(&state->fade);
        set_affine_080FA76C(state->kind, state->x,
            state->y - 0x40 + state->fade.current, -0x100);
        if (func_080E0690(&state->fade))
            desc->state++;
        break;
    case 0x10A:
        state->particle = func_080D6098(state->x, state->y, 0, 1, 2,
            &state->particle_output, data_0839C970, owner);
        state->attachment = func_080DCFE4(state->child,
            data_0839CA0C[state->kind], 12, 22, 4, owner, 22);
        state->effect = func_080DFD8C(data_0839CA40, 1, 4, 0, owner);
        desc->state++;
        break;
    case 0x10B:
        if (!func_080DE1F0(state->output))
            break;
        state->task_a = func_080D3F08(state->task_a);
        if (state->task_a)
            break;
        state->background = func_080D4D2C(state->background, 0);
        if (state->background)
            break;
        gDisplayRegisters.display &= ~GetBackgroundDisplayBit(2);
        SetDisplayMode(0);
        state->particle = func_080D6134(state->particle);
        if (state->particle)
            break;
        state->attachment = func_080DBA5C(state->attachment);
        if (state->attachment)
            break;
        desc->state = 2;
        break;
    }
    return 0;
}
