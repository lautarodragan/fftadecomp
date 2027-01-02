#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/0809836C.c; SHA256 dc0918aae8a5779354264c4a403389e6de3f34eceae5960b3be52ff26e13dfe9; original notices retained. Local adaptation: hex dump removed from a comment. */

/* Complete [0x0809836C, 0x080989AC): 1600 bytes, 627 instructions.
 */

typedef struct {
    u8 unknown_00[4];
    u8 category;
} Unit0809836C;

typedef struct {
    Unit0809836C *unit;
    u8 unknown_04[0x1A];
    u8 palette;
    s8 direction;
    u8 unknown_20[0x10];
    u32 flags;
    u16 sprite;
    u16 animation;
    u8 unknown_38[8];
    void *renderer;
    u32 *display;
    u32 unknown_48;
    void *handles[2];
} Object0809836C;

extern const u8 data_08394350[];
extern const u8 data_08394352[];

extern void func_08098130(Object0809836C *object);
extern void func_080975DC(Object0809836C *object, u16 animation, s8 direction, s32 automatic);
extern void func_08021BD4(void *renderer, void *handle);
extern void func_08021DE4(u32 *flags, u16 clear, u16 set);
extern void func_08021E28(void *resource, u32 value);
extern void func_08021E68(u32 *flags);
extern s32 func_080CA7A4(u16 entry, u8 selector);
extern void *func_08021618(void *renderer, void *handle, u32 alternate, u32 second,
                           u32 category, u32 selector, u32 index);
extern void func_08021E64(void *handle, u8 palette);
extern void func_08021C08(void *handle, u8 enabled);

/* An inlined copy of func_0809A09C (src/0809A09C.c): every case of the first
 * switch releases both handles first (0x080983F8-0x08098416 and so on). */
static inline void inlined_0809A09C(Object0809836C *slots)
{
    s32 i;

    for (i = 0; i < 2; ++i) {
        if (slots->handles[i] != 0) {
            func_08021BD4(slots->renderer, slots->handles[i]);
            slots->handles[i] = 0;
        }
    }
}

/* An inlined copy of func_0809A570, with the masks taken as u16 parameters
 * and passed straight on.  Each inlined call loads its mask constants
 * afresh, also inside the loop (0x08098426-0x0809843E,
 * 0x080984F0-0x08098508).  src/0809A570.c spells the function with u32
 * parameters copied into u16 locals; both spellings compile to the same 58
 * bytes at 0x0809A570, but inlined here that one loads each mask once and
 * keeps it in a register across the loop (1632 bytes). */
static inline void inlined_0809A570(Object0809836C *flags, u16 clear, u16 set)
{
    s32 index;

    func_08021DE4(flags->display, clear, set);
    for (index = 0; index < 2; index++) {
        if (flags->handles[index] != 0)
            func_08021DE4(flags->handles[index], clear, set);
    }
}

/* An inlined copy of func_0809A298 (src/0809A298.c), as src/0809A2D8.c
 * inlines it.  The direction is bound to the helper's s8 parameter before
 * the call is set up: r2 is loaded ahead of r0 at 0x080988AC. */
static inline void inlined_0809A298(Object0809836C *object, u16 value, s8 adjustment)
{
    func_080975DC(object, value, adjustment, 1);
}

/* An inlined copy of func_0809A398 (src/0809A398.c), at 0x080984C0. */
static inline u32 inlined_0809A398(const void *object)
{
    const Unit0809836C *state = object;

    switch (state->category) {
    case 0x1D:
    case 0x20:
    case 0x48:
    case 0x49:
        return 4;
    default:
        return 0;
    }
}

/* Starts an action animation on a unit's sprite.  A negative direction keeps
 * the current one.  Actions 6-8 and 12-17 also attach the held item's
 * sprites, or the plain body sprites when the item has no weapon class. */
void func_0809836C(Object0809836C *object, u16 action, s8 direction, u16 item)
{
    s32 palette;
    s32 sprite;
    s32 offset;
    /* Wider than the u16 it is passed as: the narrowing's copy into r1 sits
     * ahead of the direction's sign extension (0x080988A4). */
    s32 animation;
    s32 category;
    s32 type;
    s32 count;
    s32 i;

    if (direction < 0)
        direction = object->direction;

    palette = 0;
    sprite = 0;
    offset = 0;
    animation = 0;

    switch (action) {
    case 10:
        func_08098130(object);
        /* Falls through: 0x080983E8 runs into case 0 at 0x080983EE. */
    case 0:
    case 9:
        inlined_0809A09C(object);
        inlined_0809A298(object, 0, direction);
        inlined_0809A570(object, 0x100, 2);
        if ((object->flags & 0xC0) || action == 9) {
            if (object->animation == 0)
                func_08021E28(object->display, 1);
            inlined_0809A570(object, 0, 0x100);
        }
        break;
    case 11:
        inlined_0809A09C(object);
        func_080975DC(object, inlined_0809A398(object->unit), direction, 0);
        inlined_0809A570(object, 0, 0x102);
        break;
    case 1:
        inlined_0809A09C(object);
        inlined_0809A298(object, 4, direction);
        inlined_0809A570(object, 0, 0x102);
        break;
    case 2:
        inlined_0809A09C(object);
        inlined_0809A298(object, 0x40, direction);
        inlined_0809A570(object, 0, 0x102);
        break;
    case 4:
        inlined_0809A09C(object);
        inlined_0809A298(object, 0x44, direction);
        break;
    case 3:
        inlined_0809A09C(object);
        inlined_0809A298(object, 0x48, direction);
        break;
    case 5:
        inlined_0809A09C(object);
        if (object->flags & 0x40) {
            inlined_0809A298(object, 8, direction);
            inlined_0809A570(object, 0, 0x8000);
            func_08021E68(object->display);
        } else {
            inlined_0809A298(object, 8, direction);
        }
        break;
    default:
        if (item == 0) {
            category = -1;
        } else {
            category = func_080CA7A4(item, 3);
            sprite = func_080CA7A4(item, 9);
            palette = func_080CA7A4(item, 8);
        }
        switch (category) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 9:
            type = 1;
            break;
        case 8:
        case 15:
            type = 2;
            break;
        case 13:
        case 14:
            type = 3;
            break;
        case 19:
            type = 4;
            break;
        case 10:
        case 11:
        case 12:
        case 16:
            type = 5;
            break;
        case 18:
            type = 6;
            break;
        case 17:
            type = 7;
            break;
        default:
            type = 0;
            break;
        }
        switch (action) {
        case 6:
            offset = 0;
            switch (type) {
            case 1:
                animation = 0x50;
                break;
            case 2:
                animation = 0x5C;
                break;
            case 3:
                animation = 0x68;
                break;
            case 4:
                animation = 0x70;
                break;
            case 5:
                animation = 0x74;
                break;
            default:
                animation = 0x30;
                break;
            }
            break;
        case 7:
            offset = 4;
            switch (type) {
            case 1:
                animation = 0x54;
                break;
            case 2:
                animation = 0x60;
                break;
            case 3:
                animation = 0x6C;
                break;
            case 4:
                animation = 0x70;
                break;
            case 5:
                animation = 0x78;
                break;
            default:
                animation = 0x34;
                break;
            }
            break;
        case 8:
            offset = 8;
            switch (type) {
            case 1:
                animation = 0x58;
                break;
            case 2:
                animation = 0x64;
                break;
            /* Type 3 steps 0x68, 0x6C, 0x70 over actions 6-8 and type 4 is
             * 0x70 for all three; the ROM keeps one block for every 0x70
             * (0x08098858). */
            case 3:
                animation = 0x70;
                break;
            case 4:
                animation = 0x70;
                break;
            case 5:
                animation = 0x7C;
                break;
            default:
                animation = 0x38;
                break;
            }
            break;
        case 12:
            animation = 0x30;
            sprite = 0xB9;
            offset = 0;
            type = 1;
            palette = 2;
            break;
        case 13:
            animation = 0x30;
            sprite = 0xB9;
            offset = 4;
            type = 1;
            palette = 1;
            break;
        case 14:
        case 15:
            animation = 0x1C;
            type = 0;
            break;
        /* Cases 16 and 17 differ only in the animation; the ROM keeps
         * one copy of the rest (0x08098892). */
        case 16:
            animation = 0x94;
            type = 1;
            offset = 0x10;
            sprite = 0x7E;
            if (item == 0x2D)
                sprite = 0x7C;
            break;
        case 17:
            animation = 0x98;
            type = 1;
            offset = 0x10;
            sprite = 0x7E;
            if (item == 0x2D)
                sprite = 0x7C;
            break;
        }
        inlined_0809A298(object, animation, direction);
        if (type == 0) {
            count = 3;
            for (i = 1; i < count; i++) {
                void *handle = func_08021618(object->renderer, object->handles[i - 1], 1,
                                             data_08394352[i - 1], object->sprite,
                                             animation + direction, i);

                if (handle != (void *)-1) {
                    object->handles[i - 1] = handle;
                    palette = object->palette;
                    /* Actions 12 and 13 always set type 1, so these two
                     * tests never fire; the ROM keeps both
                     * (0x080988F0-0x08098902). */
                    if (action == 13)
                        palette = 1;
                    if (action == 12)
                        palette = 2;
                    func_08021E64(handle, palette);
                }
            }
        } else {
            count = 2;
            if (object->flags & 2)
                count = 1;
            for (i = 0; i < count; i++) {
                void *handle = func_08021618(object->renderer, object->handles[i], 1,
                                             data_08394350[i], sprite, offset + direction, i);

                if (handle != (void *)-1) {
                    object->handles[i] = handle;
                    if (i > 0)
                        palette = 6;
                    if (action == 12 || action == 13)
                        func_08021C08(handle, 1);
                    func_08021E64(object->handles[i], palette);
                }
            }
        }
        break;
    }
}
