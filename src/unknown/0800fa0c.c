#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/0800FA0C.c; SHA256 a22349ce8f1ed94c2e2a192a5d1f25f3f51d87f3909278cfa099982ccbbae553; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

/* Complete [0x0800FA0C, 0x0800FAA8), 156 bytes, 68 instructions.
 */

typedef struct {
    u16 left;
    u16 right;
} Scanline;

typedef struct {
    s16 x;
    s16 y;
    u8 type;
    u8 unknown_05;
    u16 flags;
    Scanline lines[160];
    u16 radius;
} RenderState;

typedef struct ScanlineTask ScanlineTask;

extern void func_0800F93C(RenderState *state, u16 *destination);
extern ScanlineTask *func_0800C3CC(
    void (*callback)(RenderState *, u16 *), u16 payload_bytes,
    u16 element_size, u16 *destination);
extern RenderState *func_0800C614(ScanlineTask *task);
extern void func_08010058(void *object, u16 first, u8 count,
                         u8 start, u8 end);
extern void func_0800E718(s16 x, s16 y, u16 radius, Scanline *lines,
                         u8 clip);

static inline void render_object(ScanlineTask *task)
{
    RenderState *state = func_0800C614(task);

    func_08010058(task, 0, 160, 245, 250);
    func_0800E718(state->x, state->y, state->radius, state->lines, 1);
}

ScanlineTask *func_0800FA0C(u8 window, u16 x, u16 y, u16 radius)
{
    ScanlineTask *task = func_0800C3CC(func_0800F93C, 0x298, 2,
                                    (u16 *)0x04000040 + window);
    RenderState *state = func_0800C614(task);

    state->x = x;
    state->y = y;
    state->type = 1;
    state->radius = radius;
    render_object(task);
    return task;
}
