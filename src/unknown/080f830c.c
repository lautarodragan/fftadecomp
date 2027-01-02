#define ADDRESS_0839BF2C 0x0839BF2C
#define ADDRESS_0839BFD0 0x0839BFD0
#define ADDRESS_0839BFD8 0x0839BFD8
#define ADDRESS_0839BFD4 0x0839BFD4
#define ADDRESS_088F469C 0x088F469C
#define ADDRESS_0894A0FC 0x0894A0FC
#define ADDRESS_0894AAB0 0x0894AAB0
#define ADDRESS_0894D69C 0x0894D69C
#define ADDRESS_0839BF74 0x0839BF74
#define ADDRESS_0839BFE0 0x0839BFE0
#define ADDRESS_0839BFBC 0x0839BFBC
#define ADDRESS_03000940 0x03000940
/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080F830C.c
 * Original SHA-256: 04706d4163ef81e4c3ea590c611b75b373ef909f54f6913057a591748009d7c9
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

/* Target [0x080F830C, 0x080F8608), 764 bytes.
 */

typedef struct {
    u16 phase;
    u16 unknown_02;
    void *object;
    u32 unknown_08;
    u32 flags;
    u32 unknown_10;
    s16 selector;
    u16 mode;
} Descriptor080F830C;

typedef struct {
    s16 x;
    s16 y;
    u16 unknown_04;
    u8 variant;
    u8 mode;
    u8 alternate;
    u8 ready;
    u16 unknown_0a;
    void *object;
    void *coordinate_result;
    void *source;
    void *initial_child;
    u32 unknown_1c[3];
    void *coordinate_child;
    void *effect_child;
    void *first_child;
    void *second_child;
    void *transition_child;
    void *first_object_child;
    void *second_object_child;
    void *animation_child;
    void *record_child;
} Payload080F830C;

extern void *func_080E03F8(void *, const void *, u8, u8, u32, void *);
extern void func_080D38B4(void);
extern void *func_080E05DC(void *);
extern u8 func_080D3B54(void *);
extern void *func_080DDF68(void *, void **, u16, u8, u8 *, const void *, u16, u16, void *);
extern void *func_080DBB14(void *, u8, u8, u16, void *);
extern void *func_080DFD8C(const void *, u8, u16, u16, void *);
extern void *func_080DBA5C(void *);
extern void func_080DE3BC(void *, u8);
extern void func_080DBA50(void *);
extern void *func_080DE4F4(void *, u8, u8 *, const void *, u16, u16, void *);
extern u8 func_080D8858(void *, u16);
extern void *func_080DD4A4(void *, u8);
extern void *func_080DD748(void *, s16 *, s16 *, u32);
extern void func_080D7220(const void *, u8, u8, s16, s16, u16);
extern void *func_080D4704(const void *, void *);
extern void *func_080D4724(const void *, void *, u16);
extern void *func_080D3E9C(const void *, void *);
extern void *func_080D6098(s16, s16, u16, u8, u16, void *, const void *, void *);
extern void *func_080DCFE4(void *, const void *, u8, u16, u16, void *, u16);
extern u8 func_080DE1F0(void *);
extern void *func_080D3F08(void *);
extern void *func_080D4774(void *);
extern u16 GetBackgroundDisplayBit(u8);
extern void *func_080D6134(void *);

u32 func_080F830C(void *task, Descriptor080F830C *descriptor,
                  Payload080F830C *payload)
{
    u8 mode;
    u16 code;
    u8 count;
    void *object;

    switch (descriptor->phase) {
    case 0:
        payload->mode = descriptor->mode;
        payload->source = descriptor->object;
        payload->variant = 0;
        if (descriptor->selector == 0x11a) {
            payload->variant = 1;
            if (descriptor->flags & 2)
                payload->alternate = 1;
        }
        mode = 6;
        if (payload->mode != 0)
            mode = 0;
        payload->initial_child = func_080E03F8(payload->source,
            (const void *)ADDRESS_0839BF2C, mode, 0, 0, task);
        break;
    case 1:
        func_080D38B4();
        break;
    case 0x100:
        payload->initial_child = func_080E05DC(payload->initial_child);
        if (payload->initial_child != 0)
            break;
        if (func_080D3B54(payload->source)) {
            descriptor->phase = 2;
            break;
        }
        code = 40;
        if (payload->variant == 1) {
            if (payload->alternate == 0)
                code = 88;
            else
                code = 52;
        }
        payload->animation_child = func_080DDF68(payload->source,
            &payload->object, code, 1, &payload->ready,
            (const void *)ADDRESS_0839BFD0, 0, 0, task);
        descriptor->phase++;
        break;
    case 0x101:
        if (payload->ready == 0)
            break;
        payload->transition_child = func_080DBB14(payload->object, 1, 12, 0, task);
        if (payload->variant == 1)
            payload->record_child = func_080DFD8C((const void *)ADDRESS_0839BFD8,
                1, 4, 0, task);
        descriptor->phase++;
        break;
    case 0x102:
        payload->transition_child = func_080DBA5C(payload->transition_child);
        if (payload->transition_child != 0)
            break;
        func_080DE3BC(payload->object, 0);
        func_080DBA50(payload->animation_child);
        payload->animation_child = func_080DE4F4(payload->object, 1,
            &payload->ready, (const void *)ADDRESS_0839BFD4, 0, 0, task);
        descriptor->phase++;
        break;
    case 0x103:
        if (payload->ready == 0)
            break;
        count = func_080D8858(payload->source, 0);
        if (count == 0) {
            descriptor->phase = 2;
            break;
        }
        object = func_080DD4A4(payload->source, 0);
        payload->coordinate_result = func_080DD748(object,
            &payload->x, &payload->y, 0);
        func_080D7220((const void *)ADDRESS_088F469C, 0, 2,
            payload->x, (s16)(payload->y - 4), 0);
        payload->first_child = func_080D4704((const void *)ADDRESS_0894A0FC, task);
        payload->second_child = func_080D4724((const void *)ADDRESS_0894AAB0, task, 10);
        payload->effect_child = func_080D3E9C((const void *)ADDRESS_0894D69C, task);
        payload->coordinate_child = func_080D6098(payload->x, payload->y,
            0, 1, 3, payload->unknown_1c, (const void *)ADDRESS_0839BF74, task);
        payload->record_child = func_080DFD8C((const void *)ADDRESS_0839BFE0,
            1, 4, 0, task);
        payload->first_object_child = func_080DCFE4(object,
            (const void *)ADDRESS_0839BFBC, 12, 24, 4, task, 24);
        if (count == 2) {
            object = func_080DD4A4(payload->source, 1);
            payload->second_object_child = func_080DCFE4(object,
                (const void *)ADDRESS_0839BFBC, 12, 74, 10, task, 74);
        }
        descriptor->phase++;
        break;
    case 0x104:
        if (func_080DE1F0(payload->object) == 0)
            break;
        payload->effect_child = func_080D3F08(payload->effect_child);
        if (payload->effect_child != 0)
            break;
        payload->first_child = func_080D4774(payload->first_child);
        if (payload->first_child != 0)
            break;
        *(u16 *)ADDRESS_03000940 &= ~GetBackgroundDisplayBit(2);
        payload->second_child = func_080D4774(payload->second_child);
        if (payload->second_child != 0)
            break;
        payload->coordinate_child = func_080D6134(payload->coordinate_child);
        if (payload->coordinate_child != 0)
            break;
        payload->first_object_child = func_080DBA5C(payload->first_object_child);
        if (payload->first_object_child != 0)
            break;
        payload->second_object_child = func_080DBA5C(payload->second_object_child);
        if (payload->second_object_child == 0)
            descriptor->phase = 2;
        break;
    }
    return 0;
}
