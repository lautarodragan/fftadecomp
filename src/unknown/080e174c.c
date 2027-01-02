/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/080E174C.c
 * Original SHA-256: 9bc049fbbfcbb880f0bfa4712c0bba7f47bbb1e000a0290777192217159c056c
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

// Target 0x080E174C..0x080E1A38 (748 bytes, complete span including literal pool).

typedef struct {
    u16 phase;
    u8 unknown_02[2];
    void *object;
    void *unknown_08;
    u8 unknown_0C[8];
    u16 selector;
    u16 index;
} Descriptor080E174C;

typedef struct {
    u16 countdown;
    u8 index;
    u8 unknown_03;
    u16 sprite;
    u8 selector;
    u8 ready;
    u16 offset;
    u16 x;
    u16 y;
    u8 unknown_0E[2];
    void *object;
    void *sprite_object;
    void *outputs[1];
    void *animation;
    void *fade_out;
    void *flash;
    void *effect;
    u8 unknown_2C[4];
    void *unknown_30;
} Work080E174C;

extern const u8 data_08506B30[];
extern u8 data_06017E00[];
extern const u8 data_08395B8C[];
extern const u8 data_08395AA8[];
extern const void *const data_08395A4C[];
extern const u8 data_08395ADC[][8];
extern u16 data_03003920[];
extern u32 data_0600FFC0[];

extern void func_080DBDC8(void *object, u16 *x, u16 *y);
extern s8 func_080DBC88(void *object);
extern void *func_080DF7A0(void *object, u32 first, u32 second, u32 third,
                          u32 fourth, void *parent);
extern void *func_080DBA5C(void *task);
extern u8 func_080DF8B0(void *object);
extern void *func_080D5CC0(const void *, u16, s16, s16, u16, u8, u8, u32);
extern void *func_080D5FD8(u16 id, u8 layer, s16 x, s16 y, u16 width,
                           u32 tiles, u8 bank, void *parent);
extern void SetSpriteVisible(void *object, u8 enabled);
extern void SetSpriteFlicker(void *object, u8 enabled);
extern void RemoveSprite(void *object);
extern void func_080DE10C(void *object, u16 value);
extern void *func_080DE4B0(void *object, u8 *ready, u8 mode, s8 event,
                           s8 repeat_count, u8 delay, u16 initial_delay,
                           void *parent);
extern void *func_080DFD8C(const void *records, u8 count, u16 flags,
                           u16 delay, void *parent);
extern void *func_080D6098(s16 x, s16 y, s16 z, u8 mode, u16 count,
                           void *buffer, const void *records, void *parent);
extern void *func_080D6134(void *task);
extern void func_0814186C(const void *source, void *destination, u32 control);
extern void func_08141868(const void *source, void *destination, u32 control);

static inline void fill_halfwords(const u16 *source, u16 *destination, u32 control)
{
    func_0814186C(source, destination, control);
}

u32 func_080E174C(void *task, Descriptor080E174C *descriptor, Work080E174C *work)
{
    u16 zero_a;
    u16 zero_b;
    u32 zero_c;
    void *child;
    u16 *buffer;
    u8 mode;

    switch (descriptor->phase) {
    case 0:
        work->selector = descriptor->selector;
        if (work->selector == 12)
            work->sprite = descriptor->index + 0x16A;
        else if (work->selector == 14)
            work->sprite = descriptor->index + 0xC9;
        else if (work->selector == 15)
            work->sprite = descriptor->index + 0xE5;
        work->index = descriptor->index;
        work->object = descriptor->object;
        work->unknown_30 = descriptor->unknown_08;
        break;
    case 1:
        break;
    case 0x100:
        func_080DBDC8(work->object, &work->x, &work->y);
        if (work->selector == 13) {
            s32 kind = func_080DBC88(work->object);
            u32 high = 1;

            if (kind <= 1)
                high = 0;
            work->flash = func_080DF7A0(work->object, 5, high, 4, 0, task);
        }
        descriptor->phase++;
        break;
    case 0x101:
        child = func_080DBA5C(work->flash);
        work->flash = child;
        if (child != 0)
            break;
        work->offset = 0x20;
        if (func_080DF8B0(work->object) != 0)
            work->offset = 0x10;
        mode = 1;
        switch (work->selector) {
        case 12:
        case 14:
        case 15:
            work->sprite_object = func_080D5FD8(work->sprite, 0, work->x,
                                                work->y - work->offset, 0,
                                                (u32)data_06017E00, 7, task);
            if (work->selector == 15)
                mode = 3;
            break;
        case 13:
            work->sprite_object = func_080D5CC0(data_08506B30, work->index,
                                                work->x, work->y - work->offset,
                                                0x3D8, 7, 0, 0);
            break;
        }
        SetSpriteVisible(work->sprite_object, 0);
        func_080DE10C(work->object, 0x3C);
        work->fade_out = func_080DE4B0(work->object, &work->ready, mode, -1, 0,
                                       0x35, 0, task);
        descriptor->phase++;
        break;
    case 0x102:
        if (work->ready == 0)
            break;
        SetSpriteVisible(work->sprite_object, 1);
        work->effect = func_080DFD8C(data_08395B8C, 1, 4, 0, task);
        work->countdown = 0x1E;
        descriptor->phase++;
        break;
    case 0x103:
        if (--work->countdown != 0)
            break;
        work->animation = func_080D6098(work->x, work->y + 0x20 - work->offset,
                                        0, 0, data_08395AA8[work->selector],
                                        work->outputs,
                                        data_08395A4C[work->selector], task);
        work->effect = func_080DFD8C(data_08395ADC[work->selector], 1, 4,
                                     0, task);
        SetSpriteFlicker(work->sprite_object, 1);
        work->countdown = 6;
        descriptor->phase++;
        break;
    case 0x104:
        if (work->countdown != 0 && --work->countdown == 0) {
            RemoveSprite(work->sprite_object);
            work->sprite_object = 0;
        }
        work->animation = func_080D6134(work->animation);
        if (work->animation == 0)
            descriptor->phase++;
        break;
    case 0x105:
        child = func_080DBA5C(work->fade_out);
        work->fade_out = child;
        if (child != 0)
            break;
        zero_a = 0;
        buffer = data_03003920;
        fill_halfwords(&zero_a, buffer, 0x01000040);
        zero_b = 0;
        buffer += 0x100;
        fill_halfwords(&zero_b, buffer, 0x01000070);
        zero_c = 0;
        func_08141868(&zero_c, data_0600FFC0, 0x01000010);
        descriptor->phase = 2;
        break;
    }
    return 0;
}
