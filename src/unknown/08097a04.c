#include "abi/upstream/shubshub/headers-a750d262f7f6/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit 2a176d9897f1543b5742d0a2825214a4484c0649; src/08097A04.c; SHA256 c2839a0636a9db6a8bc29fcb4225b54923dee1cc6750e78a6de1f5edc0e7aded; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

typedef struct {
    u8 unknown_00[0xfd];
    u8 movement;
} Unit08097A04;

typedef struct {
    void *sprite;
    s16 x;
    s16 y;
    s16 z;
    u8 flags;
    u8 elapsed;
    u8 frame;
    u8 unknown_0D[3];
} AnimationSlot08097A04;

typedef struct {
    u8 unknown_00[0x24];
    u32 flags;
    u8 unknown_28[0x394 - 0x28];
    AnimationSlot08097A04 slots[2];
} Scene08097A04;

typedef struct {
    Unit08097A04 *unit;
    u32 unknown_04;
    s16 x;
    s16 height;
    s16 y;
    u8 unknown_0E[6];
    s16 column;
    s16 level;
    s16 row;
    u8 unknown_1A[4];
    u8 palette;
    s8 direction;
    u8 unknown_20[0x10];
    u32 flags;
    u16 sprite;
    u16 animation;
    u8 unknown_38[0xC];
    void *display;
    void *marker;
    u8 unknown_4C[0x28];
    s8 status;
    s8 marker_kind;
    u8 unknown_76[3];
    u8 marker_palette;
    s16 marker_x;
    s16 marker_y;
    s16 marker_size;
    Scene08097A04 *scene;
} Object08097A04;

typedef struct {
    s32 x : 16;
    s32 height : 16;
    s32 y : 16;
} Position08097A04;

extern const u8 data_08391624[];

/* The result is tested at full width, with no narrowing after the call
 * (0x08097A32-0x08097A36). */
extern s32 func_0809F938(Unit08097A04 *unit, s8 *status);
extern u16 func_0809F958(u32 index);
extern u32 func_08021DA0(void *object, const void *value);
extern void func_08021DE4(void *object, u16 clear, u16 set);
extern void func_08021D0C(void *object, u16 x, u16 y);
extern void func_08021C84(void *object, u16 first, s32 second);
extern void func_08021D40(void *object, s16 x, s16 y);
extern void func_08021E64(void *object, u8 value);
extern u16 func_08021DE0(const void *object);
extern u8 func_0801CC7C(u8 column, u8 row);
extern u8 func_0801CD08(u8 column, u8 row);
extern u8 func_0801CC18(u8 column, u8 row);
extern void func_0809A304(Object08097A04 *object);
extern void func_0809836C(void *object, u16 action, s8 value, u16 option);
extern void func_0809A530(Object08097A04 *object, u32 value);
extern void func_0809A570(Object08097A04 *object, u32 clear, u32 set);
extern u32 func_0809A53C(Object08097A04 *object);
extern void func_080975DC(Object08097A04 *object, u16 value, s8 adjustment, s32 mode);

/* An inlined copy of func_0809995C (src/0809995C.c).  The ROM holds two
 * copies, at 0x08097BEC-0x08097C9A and 0x08097D48-0x08097DF2. */
static inline u8 inlined_0809995C(Object08097A04 *context)
{
    Position08097A04 position;

    position.height = context->height >> 4;
    position.x = context->x >> 5;
    position.y = context->y >> 5;
    if (context->unit->movement != 2)
        return 0;
    if (position.x < 0 || position.y < 0 || position.x > 15 || position.y > 15)
        return 0;
    if (!func_0801CC7C((u16)position.x, (u16)position.y))
        return 0;
    if (!(func_0801CD08((u16)position.x, (u16)position.y) & 2))
        return 0;
    if ((s8)func_0801CC18((u16)position.x, (u16)position.y) <= position.height)
        return 0;
    return 1;
}

/* Starts an animation in a free slot, centred on a tile.  The column
 * and row cross a call boundary as s8: each is sign-extended from bit 12
 * when passed (0x08097E3A, 0x08097E40) and extended again at each use
 * (0x08097E54, 0x08097E5E), and the slot pointer is formed once, after the
 * arguments (0x08097E44-0x08097E48).  Both slot searches call it; the ROM
 * keeps one copy at 0x08097E38. */
static inline void start_slot(AnimationSlot08097A04 *slot, s8 column, s8 row)
{
    slot->elapsed = 0;
    slot->flags |= 1;
    slot->x = column * 32 + 16;
    slot->z = row * 32 + 16;
    slot->y = func_0801CC18(column, row) * 16;
    slot->frame = 0;
}

/* Complete [0x08097A04, 0x08097F04): 1280 bytes, 576 instructions.
 */
u32 func_08097A04(Object08097A04 *object, Scene08097A04 *scene)
{
    /* One local holds the marker test result and both slot-search counters:
     * the ROM keeps all three in r5 (0x08097A32, 0x08097D22, 0x08097EB8). */
    int i;

    if (!(object->flags & 1) && object->marker) {
        i = func_0809F938(object->unit, &object->status);
        if (i) {
            if (!(object->flags & 0x10) && object->marker_kind == 0x17)
                object->marker_kind = 0;
            if ((object->scene->flags & 1) && object->status == 3)
                object->status = 4;
            if (object->marker_kind == 0) {
                func_08021DA0(object->marker, 0);
                func_08021DE4(object->marker, 0x40, 0);
            } else {
                s32 offset;

                func_08021DA0(object->marker, data_08391624);
                /* Two lookups of the same entry (0x08097AA4, 0x08097AB2). */
                func_08021D0C(object->marker, func_0809F958(object->marker_size),
                              func_0809F958(object->marker_size));
                func_08021DE4(object->marker, 0, 0x840);
                func_08021C84(object->marker, object->marker_kind * 4 + 0x143, 0);
                offset = 0x20;
                if (object->marker_kind == 0x17)
                    offset = 0x1C;
                func_08021D40(object->marker, object->marker_x, object->marker_y - offset);
                func_08021E64(object->marker, object->marker_palette);
            }
        } else {
            func_08021DE4(object->marker, 0x40, 0);
            if (object->scene->flags & 1)
                object->status = 0;
            else if (object->status == 0)
                object->status = 1;
        }
    }

    if (object->display) {
        if (scene->flags & 0x11)
            func_08021E64(object->display, object->palette);
        else if ((scene->flags & 4) && (object->flags & 0x4000))
            func_08021E64(object->display, 13);
        else
            func_08021E64(object->display, object->palette);
    }

    if (object->column == object->x >> 5 && object->level == object->height >> 4
        && object->row == object->y >> 5)
        return 1;

    if (object->flags & 0x10000) {
        if (object->flags & 0x8000)
            object->flags &= ~0x8000;
        return 1;
    }

    /* Each arm commits the new tile position itself; the ROM keeps one copy
     * of the stores (0x08097ED6), and the first search jumps to the found-slot
     * block at 0x08097E38 with the second search's registers. */
    if (object->flags & 0x8000) {
        if (!inlined_0809995C(object)) {
            func_0809A304(object);
            object->flags &= ~0x8000;
            if (object->flags & 0x40) {
                func_0809836C(object, 1, object->direction, 0);
                func_0809A530(object, 1);
                func_0809A570(object, 0, 0x8000);
            } else {
                u32 frame = func_0809A53C(object);
                u16 display_flags = func_08021DE0(object->display);

                func_080975DC(object, object->animation, object->direction, 1);
                func_0809A530(object, frame);
                func_0809A570(object, 0, display_flags);
            }
            if (scene->flags & 0x20) {
                for (i = 0; i < 2; i++) {
                    if (!(scene->slots[i].flags & 1)) {
                        start_slot(&scene->slots[i], object->x >> 5, object->y >> 5);
                        break;
                    }
                }
            }
        }
        object->column = object->x >> 5;
        object->level = object->height >> 4;
        object->row = object->y >> 5;
    } else if (inlined_0809995C(object) && object->animation != 0x40) {
        object->flags |= 0x8000;
        func_0809A304(object);
        if (object->flags & 0x40) {
            func_0809836C(object, 1, object->direction, 0);
            func_0809A530(object, 1);
            func_0809A570(object, 0, 0x8000);
        } else {
            u32 frame = func_0809A53C(object);
            u16 display_flags = func_08021DE0(object->display);

            func_080975DC(object, object->animation, object->direction, 1);
            func_0809A530(object, frame);
            func_0809A570(object, 0, display_flags);
        }
        if (scene->flags & 0x20) {
            for (i = 0; i < 2; i++) {
                if (!(scene->slots[i].flags & 1)) {
                    start_slot(&scene->slots[i], object->x >> 5, object->y >> 5);
                    break;
                }
            }
        }
        object->column = object->x >> 5;
        object->level = object->height >> 4;
        object->row = object->y >> 5;
    }
    return 1;
}
