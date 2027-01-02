#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080DEDFC.c; SHA256 a6c4c4a1e03a72f5880b4ed7a7c189f7e29ba5be6fb1967f6b851bfe1ff796ea; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

/* Complete target [0x080DEDFC, 0x080DEF90), 404 bytes, 182 instructions.
 * These offset views do not establish original object types or extents.
 * Incoming R0 is unused; R1 and R2 carry the descriptor and payload.
 */

typedef struct {
    u8 unknown_00[0xE];
    s16 field_0E;
    s16 field_10;
} ObjectState;

typedef struct {
    s16 current;
    s16 remaining;
    s16 error;
    s16 step;
    s16 period;
    s16 distance;
} InterpolationState;

typedef struct {
    ObjectState *object;
    u8 selector;
    u8 magnitude;
    s16 cycles;
    s16 duration;
} InitialRecord;

typedef struct {
    u16 state;
    u16 unknown_02;
    InitialRecord *parameters;
    u8 unknown_08[0xC];
    u16 delay;
} Descriptor;

typedef struct {
    ObjectState *object;
    u8 toggle;
    u8 unknown_05;
    s16 component_06;
    s16 component_08;
    u8 selector;
    u8 magnitude;
    s16 cycles;
    s16 duration;
    u16 countdown;
    u8 unknown_12[2];
    InterpolationState interpolation;
} Payload;

extern s8 func_080DBC88(void *object);
extern void func_080E0608(InterpolationState *state, s16 start, s16 end,
                         s16 duration);
extern void func_080E064C(InterpolationState *state);
extern u8 func_080E0690(InterpolationState *state);
extern s32 func_08007A4C(u8 index);

u32 func_080DEDFC(void *task, Descriptor *descriptor, Payload *payload)
{
    switch (descriptor->state) {
    case 0: {
        InitialRecord *parameters = descriptor->parameters;
        payload->object = parameters->object;
        payload->selector = parameters->selector;
        payload->magnitude = parameters->magnitude;
        payload->cycles = parameters->cycles;
        payload->duration = parameters->duration;
        payload->countdown = descriptor->delay;
        break;
    }
    case 1: {
        ObjectState *object = payload->object;
        object->field_0E = 0;
        object->field_10 = 0;
        break;
    }
    case 0x100: {
        s8 value;
        if (payload->countdown != 0 && --payload->countdown != 0)
            break;
        value = func_080DBC88(payload->object);
        switch (payload->selector) {
        case 0:
            if (value == 0 || value == 2)
                payload->component_08 = payload->magnitude;
            else
                payload->component_06 = payload->magnitude;
            break;
        case 1:
            if (value == 0 || value == 2)
                payload->component_06 = payload->magnitude;
            else
                payload->component_08 = payload->magnitude;
            break;
        case 2:
            payload->component_06 = payload->magnitude;
            break;
        case 3:
            payload->component_08 = payload->magnitude;
            break;
        case 4:
            payload->component_06 = payload->magnitude;
            payload->component_08 = -payload->magnitude;
            break;
        case 5:
            payload->component_06 = payload->magnitude;
            payload->component_08 = payload->magnitude;
            break;
        }
        func_080E0608(&payload->interpolation, 0, 128, payload->duration);
        descriptor->state++;
        break;
    }
    case 0x101: {
        ObjectState *object = payload->object;
        InterpolationState *interpolation = &payload->interpolation;
        s16 first;
        s16 second;
        func_080E064C(interpolation);
        if (func_080E0690(interpolation) != 0) {
            payload->toggle = !payload->toggle;
            func_080E0608(interpolation, 0, 128, payload->duration);
            if (payload->cycles != -1 && --payload->cycles == 0) {
                object->field_0E = 0;
                object->field_10 = 0;
                descriptor->state = 2;
                break;
            }
        }
        first = ((s16)func_08007A4C(payload->interpolation.current) *
                 payload->component_06) >> 8;
        if (payload->selector == 4)
            second = -first;
        else
            second = first;
        if (payload->toggle != 0) {
            first = -first;
            second = -second;
        }
        if (object->field_0E != first || object->field_10 != second) {
            object->field_0E = first;
            object->field_10 = second;
        }
        break;
    }
    }
    return 0;
}
