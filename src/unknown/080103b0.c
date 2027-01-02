/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080103B0.c
 * Original SHA-256: 20a0ee94300cb39ffc707d850712733f2e728b0f4d1bf65bdbe41a58e5171725
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct RenderState {
    s16 x;
    s16 y;
    u8 unknown_04[4];
    u8 ranges[0x280];
    u16 first;
    u16 second;
} RenderState;

extern RenderState *func_0800C614(void *object);
extern void func_08010058(void *object, u16 first, u8 count,
                         u8 start, u8 end);
extern void func_0800F770(s32 x, s32 y, u32 first, u32 second,
                         void *ranges, u32 mode);

static inline void render_object(void *object)
{
    RenderState *state = func_0800C614(object);

    func_08010058(object, 0, 160, 245, 250);
    func_0800F770(state->x, state->y, state->first, state->second,
                  state->ranges, 1);
}

/* Complete [0x080103B0, 0x0801040C): 92 bytes, 39 reachable Thumb instructions.
 */
void func_080103B0(void *object, u16 value)
{
    func_0800C614(object)->second = value;
    render_object(object);
}
