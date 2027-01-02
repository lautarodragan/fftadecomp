#include "ffta/types.h"
#include "graphics/display_control_shadow.h"

/* [0x080B8414, 0x080BA66A): the per-frame update of the roster unit
 * selection menu that src/battle/080b8100.c creates (called from
 * src/engine/08092784.c state 14 with the pressed and repeated buttons; it
 * returns 0 when the menu is done). One function: the panel motion/draw
 * prologue, then a switch on the menu's state stack whose case blocks sit in
 * jump-table order except 16 and 17, which come between 12 and 13.
 *
 * Shapes the ROM needs (all plain C; lane 28 2026-12-30 unless noted):
 * - state-stack operations as inlines on a MenuStateStack pointer, so the
 *   current/depth stores share one base and a clear folds into the next push;
 * - the menu pointer copied from a void * parameter (the copy follows the
 *   u16 extensions of the two button masks);
 * - cursor writes through g_state_0200F390.cursor, cursor reads through
 *   &cursor.position (the ROM loads 0x0200F3B8 for them);
 * - PlacementVariant as a nested if returning 2 or 0;
 * - the placement loops as inlines that take points/count by value and
 *   outputs by address;
 * - no MenuSceneObject ** variables in cases 13 and 15: the ROM's sp+148 is
 *   the CSE temporary for &menu->focus, spilled from a hard register;
 * - case 20 sets the busy flags inside both branches after the camera call
 *   (jump2 then cross-jumps the two calls) and builds the selected point in
 *   a local with s16 fields;
 * - (x << 5) + 16 rather than x * 32 + 16 for the MapPosition coordinates;
 * - case 4's search loop tests the end at the top of the loop and resets
 *   the index there (lane 35): the reset on the entry path keeps the index
 *   address live past the count's address, so local-alloc puts it in r1;
 *   reload_cse then deletes that store (it writes the zero just stored) and
 *   jump2 threads the entry test straight to the pop. */
enum { MENU_UNIT_CAPACITY = 24, MENU_DISPLAY_COUNT = 7, MENU_STATE_STORAGE = 34 };

typedef struct { u16 x, z, y, unknown_06; } MapPosition;

typedef struct {
    u8 unknown_00[4];
    u8 view;
    u8 unknown_05[5];
    u8 position_changed;
    u8 unknown_0b;
    MapPosition position, destination;
} MapCursor;

typedef struct {
    u8 unknown_00[2], mode, unknown_03[0x19];
    MapCursor cursor;
} MapControl;

typedef struct {
    u8 flags;
} LinkState;

typedef struct {
    u8 unknown_00[0x28];
    u16 flags;
    u8 unknown_2a[0xcc];
    u8 x, y, direction;
} MenuUnit;

typedef struct {
    MenuUnit *unit;
    u8 unknown_04[4];
    s16 x, z, y;
    u8 unknown_0e[0x11];
    s8 direction;
    u8 unknown_20[0x34];
    void *sprite;
} MenuSceneObject;

typedef struct {
    u8 unknown_00[8];
    u8 directions[4];
    u8 counts[4];
    const u8 *points[4];
    u8 capacity;
    u8 unknown_21[7];
} ScenePlacement;

typedef struct {
    const void *resource;
    s16 x, y;
    s16 offset_x, offset_y;
    s16 target_x, target_y;
    s16 divisor_x, divisor_y;
    s16 min_step_x, min_step_y;
    u16 approach;
    u8 unknown_1a[6];
} MenuDisplay;

typedef struct {
    u16 current;
    u16 depth;
    u16 states[MENU_STATE_STORAGE];
} MenuStateStack;

typedef struct {
    void *parent;
    void *markers;
    void *task;
    MenuUnit *units[MENU_UNIT_CAPACITY];
    u8 unknown_06c[0x30];
    MenuSceneObject *focus;
    MenuSceneObject *target;
    MenuSceneObject *hovered;
    s16 saved_x, saved_z, saved_y;
    u8 unknown_0ae[2];
    s16 last_x, last_z, last_y;
    u8 unknown_0b6[2];
    u8 sub_menu[0xc4];
    MenuDisplay display[MENU_DISPLAY_COUNT];
    s8 jitter_timer;
    u8 flags;
    u8 blend_phase;
    s8 index;
    s8 count;
    u8 saved_view;
    u8 unknown_262[2];
    MenuStateStack stack;
} RosterUnitSelectionMenu;

extern MapControl g_state_0200F390;
extern LinkState data_030028A0;
extern ScenePlacement g_table_0854CD54[];
typedef struct {
    u8 first_target;
    u8 second_target;
    u8 unknown_02[2];
} BlendWeights;

extern const BlendWeights data_08394598[];
extern void (*data_08394034)(void *, u32, u32, u32, u32, u32);

extern u8 func_080B7FC8(MenuDisplay *display);
extern void func_080BA66C(void *markers);
extern void func_08001F34(const void *source, s32 x, s32 y, u8 variant,
                          u8 flip_x, u8 flip_y, u8 flag_28, u8 flag_29,
                          u32 value, u8 mode, u32 transform);
extern u32 func_08096F7C(void);
extern void *func_080BA728(u8 kind);
extern u16 func_0800A018(void);
extern void func_080BA7FC(void *markers);
extern void func_080BA7D8(void *markers);
extern void func_080BA818(void *markers, u8 x, u8 y);
extern u8 func_080C95A8(u16 condition);
extern u8 func_0801CC18(u8 x, u8 y);
extern void func_08096F3C(s16 x, s16 z, s16 y);
extern MenuSceneObject *func_08099560(void *parent, MenuUnit *unit);
extern u8 CanOpenLawWindow(void);
extern void func_08029544(u32 mode);
extern u16 func_08011860(void);
extern void func_0802966C(void);
extern void func_08024ABC(MapCursor *cursor, u8 mode);
extern s32 func_08099D08(void *parent, MenuSceneObject **list);
extern u8 func_08133BC4(MenuUnit *unit);
extern void *func_0802B70C(MenuUnit *unit, u32 flags);
extern void func_08141570(u32 player, u16 song);
extern u16 UpdateLawWindowBeforeBattle(void);
extern void OpenLawWindowBeforeBattle(void);
extern void func_08141540(u16 sound);
extern void *func_0802D72C(u8 side);
extern void func_0802D704(void *handle);
extern u8 func_0802B880(void *handle);
extern s32 func_08099CC4(void *parent);
extern MenuSceneObject *func_08092440(void *parent, MenuUnit *unit);
extern void func_0809A68C(MenuSceneObject *object, u8 value);
extern void func_080294BC(MenuUnit *unit);
extern s32 func_08099C1C(MenuSceneObject *object, s8 x, s8 y);
extern MenuSceneObject *func_08099644(void *parent, s8 x, s8 y);
extern u8 func_080CDD04(MenuUnit *unit);
extern void func_080995C0(MenuSceneObject *object);
extern void func_080A9528(void);
extern void func_080A9548(void);
extern u8 func_080A9588(void);
extern MenuSceneObject *func_0809961C(void *parent, s8 x, s8 y);
extern u8 func_080C8298(MenuUnit *unit);
extern void func_080294E4(MenuUnit *unit);
extern void func_0802542C(u8 mode);
extern s16 func_08025464(void);
extern void func_080A8288(MenuSceneObject *object, s16 x, s16 z, s16 y, s8 direction);
extern s32 func_080A82C0(u16 first, u16 second);
extern s8 func_08013380(void);
extern void func_0809A6C4(void *parent, u8 value);
extern void func_080C7554(void *sub_menu, void *parent);
extern u8 func_080C7560(void *sub_menu);
extern void *func_08099C30(void *parent);
extern void *func_08021854(void *source, u32 flags);
extern u32 func_0802192C(void *task, u32 flags);
extern void func_0802200C(void *task);

#define CURSOR (&g_state_0200F390.cursor)
#define CURSOR_TILE (&g_state_0200F390.cursor.position)
#define ABS(v) ((v) < 0 ? -(v) : (v))

static inline void PushMenuState(MenuStateStack *stack, u16 state)
{
    stack->current = state;
    stack->states[stack->depth++] = state;
}

static inline void PopMenuState(MenuStateStack *stack)
{
    stack->current = stack->states[--stack->depth];
}

static inline void SaveMenuState(MenuStateStack *stack)
{
    stack->states[stack->depth++] = stack->current;
}

static inline void ClearMenuStates(MenuStateStack *stack)
{
    stack->depth = 0;
}

#define CLEAR_STATES() ClearMenuStates(&menu->stack)
#define POP_STATE() PopMenuState(&menu->stack)
#define SAVE_STATE() SaveMenuState(&menu->stack)
#define PUSH_STATE(s) PushMenuState(&menu->stack, s)

#define DRAW_DISPLAY(d, x, y) func_08001F34((d)->resource, x, y, 0, 0, 0, 0, 0, 0, 0, 0)

static inline int PlacementVariant(void)
{
    if (func_080C95A8(13)) {
        if ((data_030028A0.flags & 8))
            return 0;
        return 2;
    }
    return 0;
}

static inline u8 HasBusySceneUnit(void *parent, MenuSceneObject **list)
{
    s32 count = func_08099D08(parent, list);
    s32 i;

    if (count <= 0)
        return 0;
    for (i = 0; i < count; i++)
        if (func_08133BC4(list[i]->unit))
            return 1;
    return 0;
}

static inline u8 IsOnPlacement(const u8 *points, u8 count, s8 x, s8 y)
{
    s32 i;

    for (i = 0; i < count; i++, points += 2)
        if (points[0] == x && points[1] == y)
            return 1;
    return 0;
}

#define IsCursorOnPlacement(entry) IsOnPlacement((entry)->points[PlacementVariant()], \
    (entry)->counts[PlacementVariant()], CURSOR_TILE->x, CURSOR_TILE->y)

static inline void FindFreePlacement(void *parent, const u8 *points, u8 count, u8 *x, u8 *y)
{
    s32 i;

    for (i = 0; i < count; i++, points += 2) {
        if (!func_08099644(parent, points[0], points[1])) {
            *x = points[0];
            *y = points[1];
            return;
        }
    }
}

static inline void AddPlacementMarkers(void *markers, const u8 *points, u8 count)
{
    s32 i;

    for (i = 0; i < count; i++, points += 2)
        func_080BA818(markers, points[0], points[1]);
}

/* Slide the side panels in from the screen edges. */
#define SLIDE_PANELS_IN()                                              \
    {                                                                  \
        menu->display[2].x = -32;                                      \
        menu->display[2].y = 16;                                       \
        menu->display[2].approach = 1;                                 \
        menu->display[3].x = 240;                                      \
        menu->display[3].y = 16;                                       \
        menu->display[3].approach = 1;                                 \
        menu->display[5].x = -32;                                      \
        menu->display[5].y = 88;                                       \
        menu->display[5].approach = menu->count > 1;                   \
        menu->display[6].x = 240;                                      \
        menu->display[6].y = 88;                                       \
        menu->display[6].approach = menu->count > 1;                   \
        menu->display[4].x = 80;                                       \
        menu->display[4].y = -16;                                      \
        if (HasBusySceneUnit(menu->parent, list))                      \
            menu->display[4].approach = 1;                             \
        else                                                           \
            menu->display[4].approach = 0;                             \
    }

/* Let the side panels retreat. */
#define SLIDE_PANELS_OUT()                                             \
    {                                                                  \
        menu->display[3].x++;                                          \
        menu->display[3].approach = 0;                                 \
        menu->display[2].x--;                                          \
        menu->display[2].approach = 0;                                 \
        menu->display[6].x++;                                          \
        menu->display[6].approach = 0;                                 \
        menu->display[5].x--;                                          \
        menu->display[5].approach = 0;                                 \
        menu->display[4].y--;                                          \
        menu->display[4].approach = 0;                                 \
    }

#define SHOW_INFO_PANEL()                                              \
    {                                                                  \
        menu->flags |= 0x10;                                           \
        menu->display[1].x = 240;                                      \
        menu->display[1].y = 128;                                      \
        menu->display[1].approach = 1;                                 \
    }

#define FOCUS_POSITION(position)                                       \
    {                                                                  \
        g_state_0200F390.cursor.position = g_state_0200F390.cursor.destination = (position); \
        g_state_0200F390.cursor.position_changed = 1;                  \
    }

#define FOCUS_ON_PLACEMENT(entry)                                      \
    {                                                                  \
        MapPosition position;                                          \
        position.x = (entry)->points[PlacementVariant()][0];           \
        position.y = (entry)->points[PlacementVariant()][1];           \
        position.z = func_0801CC18(position.x, position.y);            \
        FOCUS_POSITION(position);                                      \
        func_08096F3C((position.x << 5) + 16, position.z << 4,           \
                      (position.y << 5) + 16);                           \
    }

#define CLOSE_UNIT_WINDOWS()                                           \
    {                                                                  \
        func_0802D704(func_0802D72C(1));                               \
        func_0802D704(func_0802D72C(0));                               \
    }

#define UNIT_WINDOW_READY(side) ((func_0802B880(func_0802D72C(side)) & ~0x10) == 3)

u8 UpdateRosterUnitSelectionMenu(void *record, u16 first, u16 second) __asm__("func_080B8414");

u8 UpdateRosterUnitSelectionMenu(void *record, u16 first, u16 second)
{
    RosterUnitSelectionMenu *menu = record;
    MenuSceneObject *list[13];
    u8 free_x, free_y;

    if (menu->markers)
        func_080BA66C(menu->markers);

    if (menu->flags & 8) {
        u8 moving = func_080B7FC8(&menu->display[0]);

        if (menu->display[0].approach == 0 && moving == 0)
            menu->flags &= ~8;
        DRAW_DISPLAY(&menu->display[0], menu->display[0].x, menu->display[0].y);
    }
    if (menu->flags & 0x10) {
        u8 moving = func_080B7FC8(&menu->display[1]);

        if (menu->display[1].approach == 0 && moving == 0)
            menu->flags &= ~0x10;
        DRAW_DISPLAY(&menu->display[1], menu->display[1].x, menu->display[1].y);
    }
    if (menu->flags & 0x20) {
        u8 moving2 = func_080B7FC8(&menu->display[2]);
        u8 moving3 = func_080B7FC8(&menu->display[3]);
        u8 moving6 = func_080B7FC8(&menu->display[6]);
        u8 moving5 = func_080B7FC8(&menu->display[5]);
        u8 moving4 = func_080B7FC8(&menu->display[4]);

        if (++menu->jitter_timer > 5) {
            menu->jitter_timer = 0;
            menu->display[5].offset_x++;
            if (ABS(menu->display[5].offset_x) > 2)
                menu->display[5].offset_x = 0;
            menu->display[6].offset_x--;
            if (ABS(menu->display[6].offset_x) > 2)
                menu->display[6].offset_x = 0;
        }
        if (menu->display[2].approach == 0 && menu->display[3].approach == 0
            && menu->display[4].approach == 0 && menu->display[5].approach == 0
            && menu->display[6].approach == 0 && moving2 == 0 && moving3 == 0
            && moving6 == 0 && moving5 == 0 && moving4 == 0)
            menu->flags &= ~0x20;
        DRAW_DISPLAY(&menu->display[2], menu->display[2].x, menu->display[2].y);
        DRAW_DISPLAY(&menu->display[3], menu->display[3].x, menu->display[3].y);
        DRAW_DISPLAY(&menu->display[5], menu->display[5].x + menu->display[5].offset_x,
                     menu->display[5].y + menu->display[5].offset_y);
        DRAW_DISPLAY(&menu->display[6], menu->display[6].x + menu->display[6].offset_x,
                     menu->display[6].y + menu->display[6].offset_y);
        DRAW_DISPLAY(&menu->display[4], menu->display[4].x, menu->display[4].y);
    }
    if (menu->flags & 1) {
        if (!func_08096F7C())
            menu->flags &= ~3;
        if (menu->flags & 2)
            return 1;
    }

    switch (menu->stack.current) {
    case 0:
        if (!menu->markers)
            menu->markers = func_080BA728(3);
        POP_STATE();
        break;
    case 1: {
        ScenePlacement *entry = &g_table_0854CD54[func_0800A018()];

        func_080BA7FC(menu->markers);
        AddPlacementMarkers(menu->markers, entry->points[PlacementVariant()],
                            entry->counts[PlacementVariant()]);
        POP_STATE();
        break;
    }
    case 2:
        func_080BA7FC(menu->markers);
        POP_STATE();
        break;
    case 3:
        func_080BA7D8(menu->markers);
        menu->markers = 0;
        POP_STATE();
        break;
    case 4: {
        ScenePlacement *entry = &g_table_0854CD54[func_0800A018()];
        s16 x = entry->points[PlacementVariant()][0] * 32 + 16;
        s16 z = func_0801CC18(entry->points[PlacementVariant()][0], entry->points[PlacementVariant()][1]) * 16;

        func_08096F3C(x, z, entry->points[PlacementVariant()][1] * 32 + 16);
        menu->flags |= 3;
        menu->index = 0;
        for (;;) {
            if (menu->index >= menu->count) {
                menu->index = 0;
                break;
            }
            if (!func_08099560(menu->parent, menu->units[menu->index]))
                break;
            menu->index++;
        }
        POP_STATE();
        break;
    }
    case 5:
        if (CanOpenLawWindow())
            func_08029544(1);
        else
            func_08029544(2);
        menu->stack.current = 6;
        break;
    case 6:
        if (!func_08011860())
            break;
        func_0802966C();
        POP_STATE();
        break;
    case 7:
        func_08024ABC(CURSOR, 0);
        if (menu->flags & 0x20)
            break;
        func_08029544(3);
        menu->stack.current = 8;
        break;
    case 8:
        if (!func_08011860())
            break;
        func_0802966C();
        menu->flags |= 0x20;
        SLIDE_PANELS_IN();
        func_08024ABC(CURSOR, 4);
        POP_STATE();
        break;
    case 9: {
        MenuSceneObject *object;

        if (menu->flags & 0x18)
            break;
        object = func_08099560(menu->parent, menu->units[menu->index]);
        if (!object || menu->hovered != object)
            menu->stack.current = 10;
        else
            menu->stack.current = 11;
        menu->hovered = 0;
        func_08024ABC(CURSOR, 0);
        if (object) {
            menu->focus = object;
            func_08096F3C(object->x, object->z, object->y);
            menu->flags |= 1;
            func_08024ABC(CURSOR, 4);
            {
                MapPosition position;
                position.x = menu->focus->x >> 5;
                position.y = menu->focus->y >> 5;
                position.z = 0;
                FOCUS_POSITION(position);
            }
        } else {
            menu->focus = object;
        }
        break;
    }
    case 10:
        func_0802B70C(menu->units[menu->index], 48);
    case 11:
        func_0802B70C(menu->units[menu->index], 241);
        if (!(menu->flags & 0x20)) {
            menu->flags |= 0x20;
            SLIDE_PANELS_IN();
        }
        menu->stack.current = 12;
        break;
    case 12: {
        s32 index;

        if (first & 4) {
            if (!CanOpenLawWindow()) {
                func_08141570(1, 107);
                break;
            }
            if (!(menu->flags & 0x40)) {
                menu->flags |= 0x40;
                menu->saved_view = g_state_0200F390.cursor.view;
                func_08024ABC(CURSOR, 0);
                OpenLawWindowBeforeBattle();
                SLIDE_PANELS_OUT();
                break;
            }
            goto restore;
        }
        if (menu->flags & 0x40) {
        restore:
            if (!UpdateLawWindowBeforeBattle())
                break;
            func_08024ABC(CURSOR, menu->saved_view);
            menu->flags = (menu->flags & ~0x40) | 0x20;
            SLIDE_PANELS_IN();
            break;
        }
        index = menu->index;
        if (first & 0x10)
            index++;
        if (first & 0x20)
            index--;
        if (index < 0)
            index = menu->count - 1;
        if (index >= menu->count)
            index = 0;
        if (menu->index != index) {
            menu->index = index;
            func_08141540(108);
            CLEAR_STATES();
            menu->stack.current = 9;
            break;
        }
        if (menu->flags & 1)
            break;
        if (first & 8) {
            if (!HasBusySceneUnit(menu->parent, list))
                goto refuse;
            func_08024ABC(CURSOR, 0);
            SLIDE_PANELS_OUT();
            SAVE_STATE();
            menu->stack.current = 28;
            break;
        }
        if (first & 1) {
            ScenePlacement *entry = &g_table_0854CD54[func_0800A018()];

            if (!menu->focus) {
                s32 placed = func_08099CC4(menu->parent);

                if (entry->capacity > placed)
                    goto place;
                goto refuse;
            }
            if (!IsCursorOnPlacement(entry)) {
                func_08141540(106);
                SLIDE_PANELS_OUT();
                SAVE_STATE();
                menu->stack.current = 7;
                break;
            }
        place:
            func_08141540(100);
            CLOSE_UNIT_WINDOWS();
            SLIDE_PANELS_OUT();
            menu->stack.current = 13;
            break;
        }
        if (first & 0x100) {
            func_08024ABC(CURSOR, 0);
            SLIDE_PANELS_OUT();
            func_08141540(100);
            CLOSE_UNIT_WINDOWS();
            PUSH_STATE(16);
            PUSH_STATE(3);
            menu->stack.current = 2;
            break;
        }
        if (!(first & 0x200))
            break;
        func_08024ABC(CURSOR, 0);
        menu->last_x = -1;
        menu->hovered = func_08099560(menu->parent, menu->units[menu->index]);
        if (!menu->hovered)
            func_0802D704(func_0802D72C(1));
        func_0802D704(func_0802D72C(0));
        SLIDE_PANELS_OUT();
        func_08141540(100);
        PUSH_STATE(18);
        PUSH_STATE(3);
        menu->stack.current = 2;
        break;
    }
    case 16:
        if (!UNIT_WINDOW_READY(1))
            break;
        if (!UNIT_WINDOW_READY(0))
            break;
        if (menu->flags & 0x20)
            break;
        g_state_0200F390.mode = 1;
        func_080294BC(menu->units[menu->index]);
        menu->stack.current = 17;
        break;
    case 17:
        if (!(g_state_0200F390.mode & 0x80) && g_state_0200F390.mode)
            break;
        g_state_0200F390.mode = 0;
        CLEAR_STATES();
        PUSH_STATE(9);
        PUSH_STATE(1);
        menu->stack.current = 0;
        break;
    case 13: {
        if (!UNIT_WINDOW_READY(1))
            break;
        if (!UNIT_WINDOW_READY(0))
            break;
        if (menu->flags & 0x20)
            break;
        if (!(menu->flags & 8)) {
            menu->flags |= 8;
            menu->display[0].x = 240;
            menu->display[0].y = 128;
            menu->display[0].approach = 1;
        }
        if (menu->focus) {
            {
                MapPosition position;
                position.x = menu->focus->x >> 5;
                position.y = menu->focus->y >> 5;
                position.z = menu->focus->z >> 4;
                FOCUS_POSITION(position);
            }
            menu->stack.current = 15;
            menu->saved_x = menu->focus->x;
            menu->saved_z = menu->focus->z;
            menu->saved_y = menu->focus->y;
            func_08024ABC(CURSOR, 1);
        } else {
            ScenePlacement *entry = &g_table_0854CD54[func_0800A018()];
            MapPosition position;

            FindFreePlacement(menu->parent, entry->points[PlacementVariant()],
                              entry->counts[PlacementVariant()], &free_x, &free_y);
            menu->units[menu->index]->x = free_x;
            menu->units[menu->index]->y = free_y;
            menu->units[menu->index]->direction = entry->directions[PlacementVariant()];
            menu->focus = func_08092440(menu->parent, menu->units[menu->index]);
            position.x = menu->focus->x >> 5;
            position.y = menu->focus->y >> 5;
            position.z = 0;
            FOCUS_POSITION(position);
            func_08096F3C(menu->focus->x, menu->focus->z, menu->focus->y);
            menu->flags |= 1;
            func_08024ABC(CURSOR, 0);
            menu->stack.current = 14;
        }
        g_control_flags_03000940.bldcnt_lo = 64;
        g_control_flags_03000940.bldcnt_hi = 63;
        g_control_flags_03000940.bldalpha_lo = data_08394598[0].first_target;
        g_control_flags_03000940.bldalpha_hi = data_08394598[0].second_target;
        menu->blend_phase = 0;
        data_08394034(menu->focus->sprite, 1, 0, 0, 0, 0);
        func_0809A68C(menu->focus, 1);
        break;
    }
    case 14:
        if (menu->flags & 1)
            break;
        func_08024ABC(CURSOR, 1);
        menu->stack.current = 15;
        break;
    case 15: {
        MenuSceneObject *other;

        if (++menu->blend_phase > 43)
            menu->blend_phase = 0;
        g_control_flags_03000940.bldalpha_lo = data_08394598[(s8)menu->blend_phase].first_target;
        g_control_flags_03000940.bldalpha_hi = data_08394598[(s8)menu->blend_phase].second_target;
        menu->focus->x = CURSOR_TILE->x * 32 + 16;
        menu->focus->y = CURSOR_TILE->y * 32 + 16;
        menu->focus->z = func_08099C1C(menu->focus, CURSOR_TILE->x, CURSOR_TILE->y) << 4;
        if (menu->flags & 1)
            break;
        if (first & 1) {
            ScenePlacement *entry;

            other = func_08099644(menu->parent, CURSOR_TILE->x, CURSOR_TILE->y);
            if (other && other != menu->focus)
                goto refuse;
            entry = &g_table_0854CD54[func_0800A018()];
            if (!IsCursorOnPlacement(entry))
                goto refuse;
            g_control_flags_03000940.bldcnt_lo = 0;
            g_control_flags_03000940.bldcnt_hi = 0;
            g_control_flags_03000940.bldalpha_lo = 15;
            g_control_flags_03000940.bldalpha_hi = 0;
            data_08394034(menu->focus->sprite, 0, 0, 0, 0, 0);
            func_08024ABC(CURSOR, 0);
            func_08096F3C(menu->focus->x, menu->focus->z, menu->focus->y);
            PUSH_STATE(13);
            menu->stack.current = 26;
            menu->flags |= 3;
            func_08141540(100);
            func_0809A68C(menu->focus, 0);
            break;
        }
        if (!(first & 2))
            break;
        if (func_080CDD04(menu->focus->unit)) {
        refuse:
            func_08141540(106);
            break;
        }
        func_08141540(104);
        g_control_flags_03000940.bldcnt_lo = 0;
        g_control_flags_03000940.bldcnt_hi = 0;
        g_control_flags_03000940.bldalpha_lo = 15;
        g_control_flags_03000940.bldalpha_hi = 0;
        func_0809A68C(menu->focus, 0);
        func_080995C0(menu->focus);
        menu->focus->unit->flags &= ~1;
        menu->focus = 0;
        CLEAR_STATES();
        menu->display[0].approach = 0;
        menu->display[0].x++;
        func_08024ABC(CURSOR, 0);
        menu->stack.current = 9;
        {
            ScenePlacement *entry = &g_table_0854CD54[func_0800A018()];

            FOCUS_ON_PLACEMENT(entry);
        }
        menu->flags |= 3;
        break;
    }
    case 18:
        if (!UNIT_WINDOW_READY(0))
            break;
        if (menu->flags & 0x20)
            break;
        if (!(menu->flags & 0x10))
            SHOW_INFO_PANEL();
        menu->stack.current = 19;
        if (!menu->focus) {
            ScenePlacement *entry = &g_table_0854CD54[func_0800A018()];

            FOCUS_ON_PLACEMENT(entry);
            menu->flags |= 1;
        }
        menu->last_x = CURSOR_TILE->x;
        menu->last_z = CURSOR_TILE->z;
        menu->last_y = CURSOR_TILE->y;
        if (!menu->hovered)
            menu->last_x = -1;
        func_080A9528();
        break;
    case 19:
        if (menu->flags & 1)
            break;
        func_08024ABC(CURSOR, 1);
        menu->stack.current = 20;
        break;
    case 20: {
        MenuSceneObject *object;

        if (menu->last_x != CURSOR_TILE->x || menu->last_y != CURSOR_TILE->y) {
            MenuSceneObject *hover;

            menu->last_x = CURSOR_TILE->x;
            menu->last_z = CURSOR_TILE->z;
            menu->last_y = CURSOR_TILE->y;
            hover = func_0809961C(menu->parent, CURSOR_TILE->x, CURSOR_TILE->y);
            if (!hover)
                func_0802D704(func_0802D72C(1));
            else
                func_0802B70C(hover->unit, 16);
            menu->hovered = hover;
        }
        if (first & 1) {
            MenuSceneObject *target = func_08099644(menu->parent, CURSOR_TILE->x, CURSOR_TILE->y);

            if (func_080C8298(target->unit))
                target = 0;
            if (!target)
                break;
            menu->target = target;
            func_08024ABC(CURSOR, 4);
            {
                struct { s16 x, z, y; } position;
                position.x = CURSOR_TILE->x;
                position.y = CURSOR_TILE->y;
                position.z = func_0801CC18(position.x, position.y);
                func_08096F3C((position.x << 5) + 16, position.z << 4, (position.y << 5) + 16);
            }
            menu->flags |= 3;
            menu->display[1].x++;
            menu->display[1].approach = 0;
            menu->stack.current = 21;
            break;
        }
        if (!(first & 2))
            break;
        func_08024ABC(CURSOR, 0);
        object = func_08099560(menu->parent, menu->units[menu->index]);
        func_080A9548();
        func_08141540(104);
        CLEAR_STATES();
        menu->stack.current = 9;
        if (object) {
            MenuUnit *unit = object->unit;

            func_08096F3C(unit->x * 32 + 16, func_0801CC18(unit->x, unit->y) * 16,
                          object->unit->y * 32 + 16);
            menu->flags |= 3;
        } else {
            ScenePlacement *entry = &g_table_0854CD54[func_0800A018()];

            FOCUS_ON_PLACEMENT(entry);
            menu->flags |= 3;
        }
        if (object != menu->hovered)
            func_0802D704(func_0802D72C(1));
        menu->display[1].x++;
        menu->display[1].approach = 0;
        SAVE_STATE();
        PUSH_STATE(1);
        menu->stack.current = 0;
        break;
    }
    case 21:
        if (menu->flags & 0x10)
            break;
        func_080294E4(menu->target->unit);
        func_0802542C(10);
        menu->stack.current = 22;
        break;
    case 22: {
        s16 result = func_08025464();

        if (result == 0)
            break;
        if (result < 0) {
            menu->stack.current = 20;
            SHOW_INFO_PANEL();
            func_08024ABC(CURSOR, 1);
            break;
        }
        func_0802D704(func_0802D72C(1));
        func_080A9548();
        PUSH_STATE(21);
        menu->stack.current = 23;
        break;
    }
    case 23:
        if (!func_080A9588())
            break;
        if (!UNIT_WINDOW_READY(1))
            break;
        g_state_0200F390.mode = 1;
        menu->stack.current = 24;
        break;
    case 24:
        if (!(g_state_0200F390.mode & 0x80) && g_state_0200F390.mode)
            break;
        g_state_0200F390.mode = 0;
        func_080A9528();
        func_0802B70C(menu->hovered->unit, 16);
        menu->stack.current = 25;
        break;
    case 25:
        if ((func_0802B880(func_0802D72C(1)) & ~0x10) != 2)
            break;
        POP_STATE();
        break;
    case 26:
        func_080A8288(menu->focus, -1, -1, -1, menu->focus->direction);
        menu->stack.current = 27;
        break;
    case 27: {
        s32 result = func_080A82C0(first, second);

        if (result == -2) {
            POP_STATE();
            break;
        }
        if (result == -1)
            break;
        {
            MenuSceneObject **focus = &menu->focus;

            (*focus)->unit->x = (*focus)->x >> 5;
            (*focus)->unit->y = (*focus)->y >> 5;
            (*focus)->unit->direction = (*focus)->direction;
        }
        CLEAR_STATES();
        menu->display[0].approach = 0;
        menu->display[0].x++;
        menu->stack.current = 9;
        break;
    }
    case 28:
        if (menu->flags & 0x20)
            break;
        menu->stack.current = 29;
        break;
    case 29:
        func_08029544(4);
        menu->stack.current = 30;
        break;
    case 30:
        if (!func_08011860())
            break;
        if (!func_08013380()) {
            func_0809A6C4(menu->parent, 0);
            CLOSE_UNIT_WINDOWS();
            PUSH_STATE(32);
            PUSH_STATE(3);
            menu->stack.current = 2;
        } else {
            POP_STATE();
            menu->flags |= 0x20;
            SLIDE_PANELS_IN();
            if (func_08099560(menu->parent, menu->units[menu->index]))
                func_08024ABC(CURSOR, 4);
            else
                func_08024ABC(CURSOR, 0);
        }
        func_0802966C();
        break;
    case 32:
        if (!UNIT_WINDOW_READY(1))
            break;
        if (!UNIT_WINDOW_READY(0))
            break;
        if (func_080C95A8(13))
            menu->stack.current = 33;
        else
            menu->stack.current = 35;
        break;
    case 33:
        func_080C7554(menu->sub_menu, menu->parent);
        menu->stack.current = 34;
        break;
    case 34:
        if (func_080C7560(menu->sub_menu))
            break;
        menu->stack.current = 35;
        break;
    case 35:
        menu->task = func_08021854(func_08099C30(menu->parent), 0);
        if (!menu->task)
            return 0;
        menu->stack.current = 36;
        break;
    case 36: {
        u32 busy = func_0802192C(menu->task, 1);

        if (busy)
            break;
        func_0802200C(menu->task);
        menu->task = (void *)busy;
        return 0;
    }
    }
    return 1;
}
