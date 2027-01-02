/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080BC40C.c
 * Original SHA-256: ccca44afb85f8db6fc94bd38f730ed80c20045acdd9ff3dc19c18fccd8be9b18
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u32 value;
    void *task;
    u16 current;
    u16 count;
    u16 history[34];
} State080BC40C;

extern void func_080D376C(void);
extern u8 func_080D37F8(void);
extern u8 func_080D39B0(void);
extern void *func_080D3508(u16 action, void *resource, u32 value);
extern u8 func_080D3878(const void *task);
extern void func_080D3864(void *task);
extern void func_080D37AC(void);
extern u8 func_080D37C4(void);

/* Complete [0x080BC40C, 0x080BC4BA), 174 bytes.
 */
u32 func_080BC40C(State080BC40C *state)
{
    switch (state->current) {
    case 0:
        func_080D376C();
        state->current = 1;
        break;
    case 1:
        if (!func_080D37F8())
            break;
        if (!func_080D39B0())
            break;
        goto advance;
    case 2:
        state->task = func_080D3508(0x169, 0, state->value);
        state->current = 3;
        break;
    case 3:
        if (!func_080D3878(state->task))
            break;
        func_080D3864(state->task);
        goto advance;
    case 4:
        func_080D37AC();
        state->current = 5;
        break;
    case 5:
        if (!func_080D37C4())
            break;
    advance:
        state->current = state->history[--state->count];
        break;
    case 6:
        return 0;
    }
    return 1;
}
