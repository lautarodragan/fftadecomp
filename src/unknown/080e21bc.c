/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/080E21BC.c
 * Original SHA-256: c24e69a15b8b4b050d8702c09fa0a7edd6cb8b25eb8b8e6addbba03020cfe1bf
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"
#include "abi/upstream/shubshub/pin-ee15e505/control_flags.h"

// Target 0x080E21BC, 476 bytes (complete span including literal pool).

typedef struct {
    u16 phase;
    u8 unknown_02[2];
    void *object;
    void *unknown_08;
    u8 unknown_0C[8];
    u16 field_14;
    u16 field_16;
} Descriptor080E21BC;

typedef struct {
    u16 unknown_00;
    u8 style;
    u8 finished;
    u8 unknown_04;
    u8 unknown_05;
    s16 x;
    s16 y;
    void *object;
    void *outputs[2];
    void *coordinate_child;
    void *sprite;
    void *effect_child;
    void *particle_child;
    void *event_child;
    void *record_child;
    void *unknown_30;
} Work080E21BC;

extern const u8 data_088F1870[];
extern const u8 data_0894D690[];
extern const u8 data_0894C5F0[];
extern const u8 data_08395AA8[];
extern const void *const data_08395A4C[];
extern const u8 data_08395BAC[];
extern u16 data_03003920[];
extern u32 data_0600FFC0[];

extern void func_080DE10C(void *object, u16 command);
extern void *func_080DE4B0(void *object, u8 *result, u8 mode, s8 event,
                           s8 repeat_count, u8 delay, u16 initial_delay,
                           void *parent);
extern void *func_080DBA5C(void *object);
extern void func_080DBDC8(void *object, s16 *x, s16 *y);
extern void func_080D49FC(u32 index, u32 type, u32 flags, s16 x, s16 y);
extern void *func_080D4B64(u8, const void *, u16, u8);
extern u32 func_080035A8(u32 index);
extern void *func_080D3E9C(const void *resource, void *context);
extern void *func_080D4704(const void *, void *);
extern void *func_080D6098(s16 x, s16 y, s16 z, u8 mode, u16 count,
                           void **outputs, const void *entries, void *parent);
extern void *func_080DFD8C(const void *records, u8 count, u16 flags,
                           u16 delay, void *parent);
extern void *func_080D4D2C(void *resource, u8 mode);
extern void *func_080D3F08(void *handle);
extern void *func_080D4774(void *task);
extern void *func_080D6134(void *handle);
extern void func_0814186C(const void *source, void *destination, u32 control);
extern void func_08141868(const void *source, void *destination, u32 control);

static inline void fill_halfwords(const u16 *source, u16 *destination,
                                  u32 control)
{
    func_0814186C(source, destination, control);
}

u32 func_080E21BC(void *task, Descriptor080E21BC *descriptor,
                  Work080E21BC *work)
{
    u16 zero_a;
    u16 zero_b;
    u32 zero_c;
    u16 *buffer;

    switch (descriptor->phase) {
    case 0:
        work->style = descriptor->field_14;
        work->unknown_04 = descriptor->field_16;
        work->object = descriptor->object;
        work->unknown_30 = descriptor->unknown_08;
        break;
    case 0x100: {
        u8 delay = 0x32;

        func_080DE10C(work->object, 0x3C);
        work->event_child = func_080DE4B0(work->object, &work->finished, 1,
                                          -1, 0, delay, 0, task);
        descriptor->phase++;
        break;
    }
    case 0x101:
        if (work->event_child != 0 && work->finished == 0)
            break;
        func_080DBDC8(work->object, &work->x, &work->y);
        func_080D49FC(0, 2, 0, work->x, work->y - 0x20);
        work->sprite = func_080D4B64(0, data_088F1870, 0x3CF, 6);
        {
            u32 mask = func_080035A8(2);
            u16 flags = g_control_flags_03000940.display;

            flags |= mask;
            g_control_flags_03000940.display = flags;
        }
        work->effect_child = func_080D3E9C(data_0894D690, task);
        work->particle_child = func_080D4704(data_0894C5F0, task);
        work->coordinate_child = func_080D6098(work->x, work->y, 0, 1,
            data_08395AA8[work->style], work->outputs,
            data_08395A4C[work->style], task);
        work->record_child = func_080DFD8C(data_08395BAC, 2, 4, 0, task);
        descriptor->phase++;
        break;
    case 0x102:
        work->sprite = func_080D4D2C(work->sprite, 0);
        if (work->sprite)
            break;
        work->effect_child = func_080D3F08(work->effect_child);
        if (work->effect_child)
            break;
        g_control_flags_03000940.display &= ~func_080035A8(2);
        work->particle_child = func_080D4774(work->particle_child);
        if (work->particle_child)
            break;
        work->coordinate_child = func_080D6134(work->coordinate_child);
        if (work->coordinate_child)
            break;
        work->event_child = func_080DBA5C(work->event_child);
        if (work->event_child)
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
