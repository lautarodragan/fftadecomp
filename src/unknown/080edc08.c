/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080EDC08.c
 * Original SHA-256: 90d28839fb235542be102b6addb4756f4d6888745d7a722119e32a13d04ac402
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "symbol-map/unknown_rom.h"
#include "abi/interfaces/08001fec_bindings.h"

/* Target 0x080EDC08, complete [0x080EDC08, 0x080EDE64), 604 bytes.
 */

typedef struct {
    u16 phase;
    u8 unknown_02[2];
    void *wrapper;
    u8 unknown_08[14];
    u16 flag;
} Descriptor080EDC08;

typedef struct {
    u16 counter;
    s16 x;
    s16 y;
    s16 z;
    u8 created;
    u8 flag;
    u8 unknown_0A[2];
    void *wrapper;
    void *underlying;
    void *objects[6];
    void *setup_child;
    void *sequence_child;
    void *forwarded;
    void *wrapper_child;
    void *record_child;
} Payload080EDC08;

extern void func_080D38B4(void);
extern void *func_080E03F8(void *, const void *, u8, u8, const s16 *, void *);
extern void *func_080E05DC(void *);
extern void *func_080DD4A4(void *, u8);
extern void *func_080DD748(void *, s16 *, s16 *, s16 *);
extern u32 func_080DD73C(void *);
extern void *func_080EEEF0(u8, void *, void *);
extern void *func_080EEE50(void *, u8, void *);
extern u32 func_080DD494(void *);
extern void *func_080EEF6C(void *);
extern u32 func_080EEF30(void *);
extern void *func_080DCFE4(void *, const void *, u8, u16, u16, void *, s16);
extern void *func_080DFD8C(const void *, u8, u16, u16, void *);
extern void *func_080D5E80(const void *, u16, s16, s16, s16, s16, u8);
extern void SetSpriteOrder(void *, s16);
extern u32 func_080D5F24(void **, u16);
extern void *func_080DBA5C(void *);
extern const u8 g_event_parameters_08399418[];
extern u8 g_offsets_0839941B[];

u32 func_080EDC08(void *task, Descriptor080EDC08 *descriptor,
                  Payload080EDC08 *payload)
{
    u8 mode;
    u8 i;

    switch (descriptor->phase) {
    case 0:
        payload->flag = descriptor->flag;
        payload->forwarded = descriptor->wrapper;
        mode = 2;
        if (payload->flag != 0)
            mode = 0;
        payload->setup_child = func_080E03F8(payload->forwarded,
            (const void *)data_08399400, mode, 1, 0, task);
        break;
    case 1:
        func_080D38B4();
        break;
    case 0x100:
        payload->setup_child = func_080E05DC(payload->setup_child);
        if (payload->setup_child != 0)
            break;
        payload->wrapper = func_080DD4A4(payload->forwarded, 0);
        payload->underlying = func_080DD748(payload->wrapper,
            &payload->x, &payload->y, &payload->z);
        if ((u8)func_080DD73C(payload->underlying) != 0)
            payload->y += 16;
        if (payload->flag != 0) {
            descriptor->phase = 0x102;
        } else {
            payload->setup_child = func_080EEEF0(0, payload->forwarded, task);
            descriptor->phase++;
        }
        break;
    case 0x101:
        payload->setup_child = func_080E05DC(payload->setup_child);
        if (payload->setup_child != 0)
            break;
        payload->sequence_child = func_080EEE50(payload->forwarded, 0, task);
        descriptor->phase++;
        break;
    case 0x102:
        if ((u8)func_080DD494(payload->forwarded) == 0) {
            payload->sequence_child = func_080EEF6C(payload->sequence_child);
            if (payload->sequence_child == 0)
                descriptor->phase = 2;
            break;
        }
        if (payload->flag == 0 &&
            (u8)func_080EEF30(payload->sequence_child) == 0)
            break;
        payload->wrapper_child = func_080DCFE4(payload->wrapper,
            (const void *)data_08399420, 12, 36, 2, task, 36);
        payload->record_child = func_080DFD8C((const void *)data_08399434,
            1, 4, 0, task);
        descriptor->phase++;
        break;
    case 0x103:
        for (i = 0; i < 3; i++) {
            if (payload->counter == g_event_parameters_08399418[i]) {
                payload->objects[i] = func_080D5E80((const void *)data_084FC254,
                    0, payload->x, (s16)(payload->y + g_offsets_0839941B[i]),
                    payload->z, 0x3A9, 7);
                payload->objects[i + 3] = func_080D5E80((const void *)data_084FC254,
                    1, payload->x, (s16)(payload->y + g_offsets_0839941B[i]),
                    payload->z, 0x3A9, 7);
                SetSpriteOrder(payload->objects[i], -1);
                SetSpriteOrder(payload->objects[i + 3], 1);
                payload->created++;
                if (payload->created == 3)
                    descriptor->phase++;
            }
        }
        payload->counter++;
        break;
    case 0x104:
        payload->sequence_child = func_080EEF6C(payload->sequence_child);
        if (payload->sequence_child != 0)
            break;
        if ((u8)func_080D5F24(payload->objects, 6) == 0)
            break;
        payload->wrapper_child = func_080DBA5C(payload->wrapper_child);
        if (payload->wrapper_child == 0)
            descriptor->phase = 2;
        break;
    }
    return 0;
}
