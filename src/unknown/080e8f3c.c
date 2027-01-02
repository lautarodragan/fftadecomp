/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/080E8F3C.c
 * Original SHA-256: 9c5379037e4ed007636c3a8cbb483ded487f81b385c1dcf05a450888946f3271
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 * Local adaptation: hex dump removed from a comment.
 */
/* 0x080E8F3C, complete target [0x080E8F3C, 0x080E921C), 736 bytes.
 */

#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct {
    u16 phase;
    u8 unknown_02[2];
    void *object;
    u8 unknown_08[12];
    u16 mode;
    u16 flags;
} Descriptor080E8F3C;

typedef struct {
    u8 mode;
    u8 flags;
    u8 curve_index;
    u8 unknown_03;
    u16 timer;
    s16 coordinate_x;
    s16 coordinate_y;
    u16 angle;
    void *wrapper;
    void *underlying;
    u8 unknown_14[8];
    void *coordinate_task;
    void *sequence_task;
    void *wrapper_task;
    void *record_task;
} Payload080E8F3C;

extern void *func_080DD748(void *wrapper, s16 *coordinate_x,
                          s16 *coordinate_y, s16 *coordinate_z);
extern void func_080D73AC(const void *record, u8 bank, u8 layer,
                         s16 coordinate_x, s16 coordinate_y, u8 flags);
extern void func_080D6E30(const void *record, u8 layer,
                         s16 coordinate_x, s16 coordinate_y,
                         s16 scale_x, s16 scale_y, u16 angle);
extern u16 GetBackgroundDisplayBit(u8 layer);
extern void *func_080D3E9C(const void *record, void *parent);
extern void *func_080DCFE4(void *wrapper, const void *record, u8 count,
                          u16 delay, u16 flags, void *parent, s16 value);
extern void *func_080DFD8C(const void *record, u8 count, u16 flags,
                          u16 delay, void *parent);
extern u32 func_080DD580(const void *wrapper);
extern void *func_080D6098(s16 coordinate_x, s16 coordinate_y,
                          s16 coordinate_z, u8 mode, u16 count,
                          void *storage, const void *record, void *parent);
extern void *func_080D3F08(void *task);
extern void *func_080D6134(void *task);
extern void *func_080DBA5C(void *task);

extern const u8 data_088F4ED0[];
extern const s16 data_08398444[];
extern const u8 data_08398484[];
extern const void *const data_083984BC[];
extern const u8 data_0894D730[];
extern const u8 data_08398414[];

u32 func_080E8F3C(void *task, Descriptor080E8F3C *descriptor,
                  Payload080E8F3C *payload)
{
    u32 flags;
    u32 record_flags;

    switch (descriptor->phase) {
    case 0:
        payload->mode = descriptor->mode;
        payload->flags = descriptor->flags;
        payload->wrapper = descriptor->object;
        payload->underlying = func_080DD748(payload->wrapper,
            &payload->coordinate_x, &payload->coordinate_y, 0);
        break;
    case 0x100:
        func_080D73AC(data_088F4ED0, 0, 2, payload->coordinate_x,
            (s16)(payload->coordinate_y - 16), 0);
        func_080D6E30(data_088F4ED0, 2, payload->coordinate_x,
            (s16)(payload->coordinate_y - 16), data_08398444[payload->curve_index],
            data_08398444[payload->curve_index], 0);
        payload->curve_index++;
        if (payload->mode == 1)
            payload->angle += 0x800;
        *(u16 *)0x03000940 |= GetBackgroundDisplayBit(2);
        payload->sequence_task = func_080D3E9C(data_0894D730, task);
        if (payload->flags & 1)
            flags = 4;
        else
            flags = 2;
        payload->wrapper_task = func_080DCFE4(payload->wrapper,
            data_08398484 + payload->mode * 20, 12, 55,
            flags, task, 60);
        payload->timer = 35;
        if (payload->flags & 1)
            record_flags = 16;
        else
            record_flags = 8;
        payload->record_task = func_080DFD8C(data_083984BC[payload->mode],
            1, record_flags | 4, 0, task);
        descriptor->phase++;
        break;
    case 0x101:
        if (payload->curve_index <= 31) {
            func_080D6E30(data_088F4ED0, 2, payload->coordinate_x,
                (s16)(payload->coordinate_y - 16), data_08398444[payload->curve_index],
                data_08398444[payload->curve_index], payload->angle);
            payload->curve_index++;
            if (payload->mode == 1)
                payload->angle += 0x800;
        } else if (payload->curve_index == 32) {
            func_080D6E30(data_088F4ED0, 2, payload->coordinate_x,
                (s16)(payload->coordinate_y - 16), 0x100, 0x100, 0);
        }
        payload->timer--;
        if (payload->timer == 0) {
            if ((u8)func_080DD580(payload->wrapper) != 0)
                payload->coordinate_task = func_080D6098(payload->coordinate_x,
                    payload->coordinate_y, 0, 1, 2, payload->unknown_14,
                    data_08398414, task);
            payload->timer = 5;
            payload->curve_index = 31;
            descriptor->phase++;
        }
        break;
    case 0x102:
    {
        u8 had_sequence = 1;

        if (payload->timer == 0) {
            if (payload->mode == 0) {
                if (payload->curve_index != 0)
                    payload->curve_index--;
            } else {
                payload->angle += 0x1000;
            }
        } else {
            payload->timer--;
        }
        func_080D6E30(data_088F4ED0, 2, payload->coordinate_x,
            (s16)(payload->coordinate_y - 16), data_08398444[payload->curve_index],
            data_08398444[payload->curve_index], payload->angle);
        if (payload->sequence_task == 0)
            had_sequence = 0;
        payload->sequence_task = func_080D3F08(payload->sequence_task);
        if (payload->sequence_task != 0)
            break;
        if (had_sequence) {
            *(u16 *)0x03000940 &= ~GetBackgroundDisplayBit(2);
        }
        payload->coordinate_task = func_080D6134(payload->coordinate_task);
        if (payload->coordinate_task != 0)
            break;
        payload->wrapper_task = func_080DBA5C(payload->wrapper_task);
        if (payload->wrapper_task == 0)
            descriptor->phase = 2;
        break;
    }
    }
    return 0;
}
