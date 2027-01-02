#define ADDRESS_08399C78 0x08399C78
#define ADDRESS_08399CB4 0x08399CB4
#define ADDRESS_088F469C 0x088F469C
#define ADDRESS_089493BC 0x089493BC
#define ADDRESS_0894B078 0x0894B078
#define ADDRESS_0894D69C 0x0894D69C
#define ADDRESS_08399D28 0x08399D28
#define ADDRESS_08399CFC 0x08399CFC
#define ADDRESS_08399D14 0x08399D14
/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080F01E0.c
 * Original SHA-256: 2963fcde491a87e705b1b797cdfcac4f59bfe72fd9aa957004a822bdb0a18b6b
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;

typedef struct {
    u16 phase;
    u16 unknown_02;
    void *primary;
    u8 unknown_08[14];
    u16 flag;
} Descriptor080F01E0;

typedef struct {
    u16 countdown;
    u8 flag;
    u8 unknown_03;
    s16 x;
    s16 y;
    void *entity;
    void *auxiliary;
    u8 unknown_10[12];
    void *effect;
    void *first_child;
    void *second_child;
    u32 unknown_28;
    void *optional_effect;
    void *resource_child;
    void *stage;
    void *primary;
    void *animation;
    void *result;
} Payload080F01E0;

extern u16 gDisplayRegisters;
extern u32 GetBackgroundDisplayBit(u8 index);
extern void func_080D38B4(void);
extern void *func_080DD4A4(void *primary, u8 index);
extern void *func_080E03F8(void *primary, const void *data, u8 mode,
                          u8 action, void *argument, void *parent);
extern void *func_080E05DC(void *task);
extern u8 func_080D8858(void *primary, u16 flags);
extern void *func_080DD748(void *entity, s16 *x, s16 *y, u32 mode);
extern void *func_080D6098(s16 x, s16 y, u16 third, u8 mode, u16 count,
                          void *output, const void *data, void *parent);
extern void func_080D7220(const void *resource, u8 index, u8 layer,
                          s16 x, s16 y, u16 flags);
extern void *func_080D4704(const void *resource, void *parent);
extern void *func_080D3E9C(const void *resource, void *parent);
extern void *func_080DFD8C(const void *data, u8 mode, u16 third,
                          u16 fourth, void *parent);
extern u8 func_080DD580(void *entity);
extern void *func_080DCFE4(void *entity, const void *data, u8 third,
                          u16 fourth, u16 fifth, void *parent, u16 seventh);
extern void *func_080D3F08(void *task);
extern void *func_080D4774(void *task);
extern void *func_080D6134(void *task);
extern void *func_080DBA5C(void *task);

/* Target: complete [0x080F01E0, 0x080F03D0), 496 bytes.
 */
u32 func_080F01E0(void *task, Descriptor080F01E0 *descriptor,
                  Payload080F01E0 *payload)
{
    u8 mode;

    switch (descriptor->phase) {
    case 0:
        payload->flag = descriptor->flag;
        payload->primary = descriptor->primary;
        payload->entity = func_080DD4A4(payload->primary, 0);
        mode = 5;
        if (payload->flag)
            mode = 0;
        payload->stage = func_080E03F8(payload->primary,
            (const void *)ADDRESS_08399C78, mode, 1, 0, task);
        break;
    case 1:
        func_080D38B4();
        break;
    case 0x100:
        payload->stage = func_080E05DC(payload->stage);
        if (payload->stage)
            break;
        if (!func_080D8858(payload->primary, 0)) {
            descriptor->phase = 2;
            break;
        }
        payload->auxiliary = func_080DD748(payload->entity,
                                          &payload->x, &payload->y, 0);
        payload->effect = func_080D6098(payload->x, payload->y, 0, 1, 3,
            payload->unknown_10, (const void *)ADDRESS_08399CB4, task);
        func_080D7220((const void *)ADDRESS_088F469C, 0, 2,
                      payload->x, (s16)(payload->y - 8), 0);
        payload->first_child = func_080D4704((const void *)ADDRESS_089493BC, task);
        payload->second_child = func_080D4704((const void *)ADDRESS_0894B078, task);
        payload->resource_child = func_080D3E9C((const void *)ADDRESS_0894D69C, task);
        payload->result = func_080DFD8C((const void *)ADDRESS_08399D28, 2, 4, 0, task);
        payload->countdown = 100;
        descriptor->phase++;
        break;
    case 0x101:
        payload->countdown--;
        if (payload->countdown)
            break;
        if (func_080DD580(payload->entity))
            payload->optional_effect = func_080D6098(payload->x, payload->y,
                0, 1, 1, &payload->unknown_28, (const void *)ADDRESS_08399CFC, task);
        payload->animation = func_080DCFE4(payload->entity,
            (const void *)ADDRESS_08399D14, 12, 10, 2, task, 10);
        descriptor->phase++;
        break;
    case 0x102:
        payload->resource_child = func_080D3F08(payload->resource_child);
        if (payload->resource_child)
            break;
        payload->first_child = func_080D4774(payload->first_child);
        if (payload->first_child)
            break;
        payload->second_child = func_080D4774(payload->second_child);
        if (payload->second_child)
            break;
        {
            u32 mask = GetBackgroundDisplayBit(2);
            gDisplayRegisters &= ~mask;
        }
        payload->effect = func_080D6134(payload->effect);
        if (payload->effect)
            break;
        payload->optional_effect = func_080D6134(payload->optional_effect);
        if (payload->optional_effect)
            break;
        payload->animation = func_080DBA5C(payload->animation);
        if (!payload->animation)
            descriptor->phase = 2;
        break;
    }
    return 0;
}
