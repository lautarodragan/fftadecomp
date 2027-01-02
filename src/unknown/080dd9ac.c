#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080DD9AC.c; SHA256 0a58a6f0720ee392223d86480298f256942dae4669f799b74206e94e3b0b064f; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

/* 0x080DD9AC: complete [0x080DD9AC, 0x080DDA92), 230 bytes, no literal pool.
 * The two zero bytes that follow are alignment outside the function.
 */
/* The object, as src/080DD900.c declares it. */
typedef struct {
    u8 unknown_00[0x1F];
    s8 value;
} Object080DD900;

typedef struct {
    u8 kind;
    s8 value;
    u16 action;
    u16 option;
    s16 delay;
} SequenceRecord;

typedef struct {
    u16 state;
    u8 unknown_02[2];
    Object080DD900 *object;
    const SequenceRecord *sequence;
    u8 unknown_0C[8];
    u16 count;
    s16 delay;
} SequenceDescriptor;

/* The 12-byte payload func_080DE0E0 asks the scheduler for. */
typedef struct {
    Object080DD900 *object;
    s16 delay;
    u8 index;
    u8 count;
    const SequenceRecord *sequence;
} SequencePayload;

extern void func_080DE12C(void *object, u16 action, s8 value);
extern void func_080DE168(void *object, u16 action, u16 option, s8 value);
extern u8 func_080DE1F0(void *object);

u32 func_080DD9AC(void *task, SequenceDescriptor *descriptor,
                  SequencePayload *payload)
{
    s8 value;

    switch (descriptor->state) {
    case 0:
        payload->object = descriptor->object;
        payload->sequence = descriptor->sequence;
        payload->count = descriptor->count;
        payload->delay = descriptor->delay;
        break;
    case 1:
        break;
    case 0x100:
        if (payload->delay == -1) {
            if (!func_080DE1F0(payload->object))
                break;
        } else if (payload->delay != 0) {
            payload->delay--;
            break;
        }
        value = payload->sequence[payload->index].value;
        if (value == -1)
            value = payload->object->value;
        if (payload->sequence[payload->index].kind == 0)
            func_080DE12C(payload->object,
                          payload->sequence[payload->index].action, value);
        else
            func_080DE168(payload->object,
                          payload->sequence[payload->index].action,
                          payload->sequence[payload->index].option, value);
        payload->delay = payload->sequence[payload->index].delay;
        if (++payload->index == payload->count)
            descriptor->state++;
        break;
    case 0x101:
        if (payload->delay == -1) {
            if (!func_080DE1F0(payload->object))
                break;
        } else if (payload->delay != 0) {
            payload->delay--;
            break;
        }
        descriptor->state = 2;
        break;
    }
    return 0;
}
