/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080EE2F4.c
 * Original SHA-256: ce55bc60e3bb8c8c75f2b7811738ea4515ffcf9afdb5468346e64e845278621c
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */





#include "symbol-map/unknown_rom.h"
typedef struct {
    u16 phase;
    u16 unknown_02;
    void *primary;
    u32 unknown_08[3];
    u16 unknown_14;
    u16 flag;
} Descriptor;

typedef struct {
    u16 unknown_00;
    s16 x;
    s16 y;
    u8 unknown_06;
    u8 flag;
    void *entity;
    void *auxiliary;
    u8 unknown_10[12];
    void *effect;
    void *object;
    void *resource_child;
    void *stage;
    void *variant_child;
    void *primary;
    void *entity_child;
    void *result;
} Payload;

extern u16 gDisplayRegisters;
extern u32 GetBackgroundDisplayBit(u8);
extern void func_080D38B4(void);
extern void *func_080E03F8(void *, const void *, u8, u8, void *, void *);
extern void *func_080E05DC(void *);
extern void *func_080DD4A4(void *, u8);
extern void *func_080DD748(void *, s16 *, s16 *, u32);
extern u8 func_080DD73C(void *);
extern void *func_080EEEF0(u8, void *, void *);
extern void *func_080EEE50(void *, u8, void *);
extern u8 func_080DD494(void *);
extern u8 func_080EEF30(void *);
extern void *func_080EEF6C(void *);
extern void *func_080D6098(s16, s16, u16, u8, u16, void *, const void *, void *);
extern void func_080D49FC(u8, u8, u16, s16, s16);
extern void *func_080D4B64(u8, const void *, u16, u8);
extern void *func_080D3E9C(const void *, void *);
extern void *func_080DCFE4(void *, const void *, u8, u16, u16, void *, u16);
extern void *func_080DFD8C(const void *, u8, u16, u16, void *);
extern void *func_080D3F08(void *);
extern void *func_080D4D2C(void *, u8);
extern void *func_080D6134(void *);
extern void *func_080DBA5C(void *);

/* Target: complete [0x080EE2F4, 0x080EE4FC), 520 bytes.
 */
u32 func_080EE2F4(void *task, Descriptor *descriptor, Payload *payload)
{
    u8 mode;

    switch (descriptor->phase) {
    case 0: {
        payload->flag = descriptor->flag;
        payload->primary = descriptor->primary;
        mode = 3;
        if (payload->flag)
            mode = 0;
        payload->stage = func_080E03F8(payload->primary, (const void *)data_08399644,
                                      mode, 1, 0, task);
        break;
    }
    case 1:
        func_080D38B4();
        break;
    case 0x100:
        payload->stage = func_080E05DC(payload->stage);
        if (!payload->stage) {
            payload->entity = func_080DD4A4(payload->primary, 0);
            payload->auxiliary = func_080DD748(payload->entity, &payload->x, &payload->y, 0);
            if (func_080DD73C(payload->auxiliary))
                payload->y -= 8;
            if (payload->flag)
                descriptor->phase = 0x102;
            else {
                payload->stage = func_080EEEF0(3, payload->primary, task);
                descriptor->phase++;
            }
        }
        break;
    case 0x101:
        payload->stage = func_080E05DC(payload->stage);
        if (!payload->stage) {
            payload->variant_child = func_080EEE50(payload->primary, 3, task);
            descriptor->phase++;
        }
        break;
    case 0x102:
        if (!func_080DD494(payload->primary)) {
            payload->variant_child = func_080EEF6C(payload->variant_child);
            if (!payload->variant_child)
                descriptor->phase = 2;
        } else if (payload->flag || func_080EEF30(payload->variant_child)) {
            payload->effect = func_080D6098(payload->x, payload->y, 0, 1, 3,
                                           payload->unknown_10, (const void *)data_08399668, task);
            func_080D49FC(0, 2, 0, payload->x, payload->y);
            payload->object = func_080D4B64(0, (const void *)data_088EE944, 0x3C8, 6);
            {
                u32 mask = GetBackgroundDisplayBit(2);
                u16 flags = gDisplayRegisters;
                flags |= mask;
                gDisplayRegisters = flags;
            }
            payload->resource_child = func_080D3E9C((const void *)data_0894D824, task);
            payload->entity_child = func_080DCFE4(payload->entity, (const void *)data_083996B0,
                                                12, 40, 10, task, 40);
            payload->result = func_080DFD8C((const void *)data_083996C4, 1, 4, 0, task);
            descriptor->phase++;
        }
        break;
    case 0x103:
        payload->variant_child = func_080EEF6C(payload->variant_child);
        if (payload->variant_child)
            break;
        payload->resource_child = func_080D3F08(payload->resource_child);
        if (payload->resource_child)
            break;
        payload->object = func_080D4D2C(payload->object, 0);
        if (payload->object)
            break;
        {
            u32 mask = GetBackgroundDisplayBit(2);
            gDisplayRegisters &= ~mask;
        }
        payload->effect = func_080D6134(payload->effect);
        if (payload->effect)
            break;
        payload->entity_child = func_080DBA5C(payload->entity_child);
        if (!payload->entity_child)
            descriptor->phase = 2;
        break;
    }
    return 0;
}
