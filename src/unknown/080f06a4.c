#include "symbol-map/unknown_rom.h"
extern const u8 data_08949DD8[];

/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080F06A4.c
 * Original SHA-256: f7d233c99f4795850e4fc5101a22c992889ce48fcbfeb460d753bf2d5ae69539
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */

typedef struct {
    u16 phase;
    u16 unknown_02;
    void *primary;
    u32 unknown_08[3];
    u16 unknown_14;
    u16 flag;
} Descriptor;

typedef struct {
    u16 countdown;
    u8 flag;
    u8 unknown_03;
    s16 x;
    s16 y;
    void *auxiliary;
    u8 unknown_0C[16];
    void *effect;
    void *resource_child;
    void *stage;
    void *primary;
    void *entity_child;
    void *result;
} Payload;

extern void func_080D38B4(void);
extern void *func_080E03F8(void *, const void *, u8, u8, void *, void *);
extern void *func_080E05DC(void *);
extern u8 func_080D8858(void *, u16);
extern void *func_080DD4A4(void *, u8);
extern void *func_080DD748(void *, s16 *, s16 *, u32);
extern u8 func_080DD73C(void *);
extern void *func_080D6098(s16, s16, u16, u8, u16, void *, const void *, void *);
extern void *func_080DCFE4(void *, const void *, u8, u16, u16, void *, u16);
extern u8 func_080DD580(void *);
extern void *func_080DFD8C(const void *, u8, u16, u16, void *);
extern void *func_080DD4B4(void *, u8);
extern void func_080DF860(void *);
extern void *func_080D4704(const void *, void *);
extern void *func_080D6134(void *);
extern void *func_080D4774(void *);
extern void *func_080DBA5C(void *);
extern void *func_080DFED8(void *);

/* Target: complete [0x080F06A4, 0x080F082C), 392 bytes.
 */
u32 func_080F06A4(void *task, Descriptor *descriptor, Payload *payload)
{
    switch (descriptor->phase) {
    case 0: {
        u8 mode;
        payload->flag = descriptor->flag;
        payload->primary = descriptor->primary;
        mode = 3;
        if (payload->flag)
            mode = 0;
        payload->stage = func_080E03F8(payload->primary, (const void *)data_08399DD8,
                                      mode, 1, 0, task);
        break;
    }
    case 1:
        func_080D38B4();
        break;
    case 0x100:
        payload->stage = func_080E05DC(payload->stage);
        if (!payload->stage) {
            if (!func_080D8858(payload->primary, 0))
                descriptor->phase = 2;
            else {
                void *entity = func_080DD4A4(payload->primary, 0);
                u8 mode;
                payload->auxiliary = func_080DD748(entity, &payload->x, &payload->y, 0);
                if (func_080DD73C(payload->auxiliary))
                    payload->y -= 8;
                payload->effect = func_080D6098(payload->x, payload->y, 0, 1, 4,
                                               payload->unknown_0C, (const void *)data_08399DFC, task);
                payload->entity_child = func_080DCFE4(entity, 0, 12, 0, 2, task, 70);
                mode = 3;
                if (func_080DD580(entity))
                    payload->countdown = 50;
                else
                    mode = 2;
                payload->result = func_080DFD8C((const void *)data_08399E5C, mode, 0, 0, task);
                descriptor->phase++;
            }
        }
        break;
    case 0x101:
        if (payload->countdown) {
            payload->countdown--;
            if (!payload->countdown) {
                func_080DF860(func_080DD4B4(payload->primary, 0));
                payload->resource_child = func_080D4704((const void *)data_08949DD8, task);
            }
        }
        payload->effect = func_080D6134(payload->effect);
        if (payload->effect)
            break;
        payload->resource_child = func_080D4774(payload->resource_child);
        if (payload->resource_child)
            break;
        payload->entity_child = func_080DBA5C(payload->entity_child);
        if (payload->entity_child)
            break;
        payload->result = func_080DFED8(payload->result);
        if (!payload->result)
            descriptor->phase = 2;
        break;
    }
    return 0;
}
