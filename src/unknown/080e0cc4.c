/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080E0CC4.c
 * Original SHA-256: fee523cba11b32711587c781bff376742b0cdd7e65f164a76079f79f47520ded
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
/* Target 0x080E0CC4, 468 bytes.
 */

#include "abi/upstream/shubshub/control_flags.h"

typedef struct InterpolationState {
    s16 current;
    s16 remaining;
    s16 error;
    s16 step;
    s16 period;
    s16 distance;
} InterpolationState;

typedef struct TransitionDescriptor {
    u16 phase;
    u16 unknown_02;
    void *object;
    u8 unknown_08[0xC];
    u16 selector;
} TransitionDescriptor;

typedef struct TransitionPayload {
    u16 countdown;
    u8 selector;
    u8 unknown_03;
    s16 x;
    s16 y;
    void *object;
    InterpolationState first;
    InterpolationState second;
    void *first_task;
    void *second_task;
} TransitionPayload;

void func_080DBDC8(void *object, s16 *x, s16 *y);
void func_080E0608(InterpolationState *state, s16 start, s16 end, s16 duration);
void func_080E064C(InterpolationState *state);
u8 func_080E0690(InterpolationState *state);
void *func_080DAB84(u8 first, u8 second, u8 third, void *parent);
void func_080D9BA8(void *task, u8 selector);
void func_080DAC40(void *task, s16 x, s16 y, u16 value);
void *func_080D9B64(void *task);

u32 func_080E0CC4(void *task, void *descriptor_pointer, void *payload_pointer)
{
    TransitionDescriptor *descriptor = descriptor_pointer;
    TransitionPayload *payload = payload_pointer;

    switch (descriptor->phase) {
    case 0:
        payload->selector = descriptor->selector;
        payload->object = descriptor->object;
        func_080DBDC8(payload->object, &payload->x, &payload->y);
        payload->y -= 40;
        payload->countdown = 34;
        break;
    case 0x100:
        payload->countdown--;
        if (payload->countdown == 0) {
            g_control_flags_03000940.bldcnt_lo = 0xBF;
            g_control_flags_03000940.bldy_lo = 0x0C;
            g_control_flags_03000940.winin_lo = 0x1F;
            g_control_flags_03000940.winin_hi = 0x3F;
            g_control_flags_03000940.winout_lo = 0x1F;
            g_control_flags_03000940.win0h_hi = 0;
            g_control_flags_03000940.win0h_lo = 0;
            g_control_flags_03000940.win0v_hi = 0;
            g_control_flags_03000940.win0v_lo = 0xFF;
            g_control_flags_03000940.win1h_hi = 0;
            g_control_flags_03000940.win1h_lo = 0;
            g_control_flags_03000940.win1v_hi = 0;
            g_control_flags_03000940.win1v_lo = 0xFF;
            g_control_flags_03000940.display |= 0x6000;
            func_080E0608(&payload->first, 0, 80, 36);
            func_080E0608(&payload->second, 0, 80, 28);
            payload->countdown = 8;
            payload->first_task = func_080DAB84(1, 0, 0, task);
            payload->second_task = func_080DAB84(0, 0, 0, task);
            func_080D9BA8(payload->first_task, 1);
            func_080D9BA8(payload->second_task, 1);
            descriptor->phase++;
        }
        break;
    case 0x101:
        func_080E064C(&payload->first);
        func_080DAC40(payload->first_task, payload->x, payload->y, payload->first.current);
        if (payload->countdown != 0) {
            payload->countdown--;
            break;
        }
        func_080E064C(&payload->second);
        func_080DAC40(payload->second_task, payload->x, payload->y, payload->second.current);
        if (func_080E0690(&payload->first) && func_080E0690(&payload->second)) {
            g_control_flags_03000940.bldcnt_lo = 0;
            g_control_flags_03000940.display &= 0x9FFF;
            descriptor->phase++;
        }
        break;
    case 0x102:
        payload->first_task = func_080D9B64(payload->first_task);
        if (payload->first_task == 0) {
            payload->second_task = func_080D9B64(payload->second_task);
            if (payload->second_task == 0)
                descriptor->phase = 2;
        }
        break;
    }
    return 0;
}
