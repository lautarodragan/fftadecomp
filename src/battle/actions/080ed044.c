/* 0x080ED044 .. 0x080ED308: 708 target bytes, 338 instructions plus the
 * literal pools.
 */
#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080ED044.c; SHA256 91ea1f4bb71f6d15437253fb38e98dd70b82936991c0bad37596955e1f8ba736; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

typedef struct {
    u16 phase;
    u16 unknown_02;
    s16 *offsets;
} Descriptor080ED044;

typedef struct {
    u16 angle;
    u16 unknown_02;
    s32 ordinate;
} Motion080ED044;

typedef struct {
    u16 counter;
    u16 unknown_02;
    s16 *offsets;
    void *objects[15];
    Motion080ED044 motion[15];
} Payload080ED044;

typedef struct {
    u8 time;
    u8 kind;
    u8 x;
    u8 y;
    u8 x_amplitude;
    u8 y_amplitude;
    u8 angle;
    u8 flag;
    u16 angle_step;
    s16 ordinate_step;
} Event080ED044;

extern const u8 ResourceBytesView[] __asm__("Import_080ED044_Bytes084F71D8");
extern const Event080ED044 g_events_083992F8[];

extern void func_080D5F74(void **slots, u16 count);
extern void *func_080D5CC0(const void *resource, u16 kind, s16 x, s16 y,
                         s16 depth, u8 a6, u8 a7, u8 a8);
extern s16 func_08007A60(u8 angle);
extern s32 func_08007A4C(u8 angle);
extern void func_080107D4(void *object, s16 x, s16 y, s16 z);
extern void SetSpriteOamPriority(void *object, u8 value);
extern void RemoveSprite(void *object);

/* The ROM carries this chain twice, at 0x080ED138 and 0x080ED1E4, and
 * nowhere else; there is no out-of-line copy.  Both sites keep the test
 * against 0x100 although the amplitudes they pass are bytes. */
static inline s16 Scale080ED044(s16 value, s16 scale)
{
    if (scale == 0x100)
        return value;
    if (scale == 0xC0)
        return (value >> 1) + (value >> 2);
    if (scale == 0xA0)
        return (value >> 1) + (value >> 3);
    if (scale == 0x80)
        return value >> 1;
    if (scale == 0x60)
        return (value >> 2) + (value >> 3);
    if (scale == 0x40)
        return value >> 2;
    if (scale == 0x30)
        return (value >> 3) + (value >> 4);
    if (scale == 0x20)
        return value >> 3;
    if (scale == 0x18)
        return (value >> 4) + (value >> 5);
    if (scale == 0x10)
        return value >> 4;
    if (scale == 0x0C)
        return (value >> 5) + (value >> 6);
    if (scale == 8)
        return value >> 5;
    return 0;
}

u32 func_080ED044(void *task, Descriptor080ED044 *descriptor,
                  Payload080ED044 *payload)
{
    const Event080ED044 *events = g_events_083992F8;
    u16 i;
    u8 angle;
    u8 half;
    s16 ordinate;
    s16 x;
    s16 y;

    switch (descriptor->phase) {
    case 0:
        payload->offsets = descriptor->offsets;
        break;
    case 1:
        func_080D5F74(payload->objects, 15);
        break;
    case 0x100:
        for (i = 0; i < 15; i++) {
            if (payload->objects[i] == 0) {
                if (payload->counter == events[i].time) {
                    payload->objects[i] = func_080D5CC0((const void *)ResourceBytesView,
                        events[i].kind, events[i].x + events[i].x_amplitude,
                        events[i].y + events[i].y_amplitude, 0x3CC, 6, 0, 0);
                    payload->motion[i].angle = events[i].angle << 8;
                    payload->motion[i].ordinate = events[i].y << 8;
                }
                if (payload->objects[i] == 0)
                    continue;
            }
            payload->motion[i].angle += events[i].angle_step;
            payload->motion[i].ordinate += events[i].ordinate_step;
            angle = payload->motion[i].angle >> 8;
            ordinate = (payload->motion[i].ordinate >> 8) + events[i].y;
            x = Scale080ED044(func_08007A60(angle), events[i].x_amplitude);
            x += events[i].x;
            y = Scale080ED044(func_08007A4C(angle), events[i].y_amplitude);
            y += ordinate;
            if (events[i].flag == 0 && (u16)ordinate < 160)
                x -= payload->offsets[ordinate];
            func_080107D4(payload->objects[i], x, y, 0);
            half = (u8)(angle - 0x40) >> 7;
            SetSpriteOamPriority(payload->objects[i], half);
            if (y < -16) {
                RemoveSprite(payload->objects[i]);
                payload->objects[i] = 0;
            }
        }
        payload->counter++;
        break;
    }
    return 0;
}
