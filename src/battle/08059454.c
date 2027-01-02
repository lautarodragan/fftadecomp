#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/08059454.c; SHA256 37c5596c068fd61c0d94a4b4cd7ff74d0799e5297accd91a12797698d7aac254; original notices retained. Local adaptation: hex dump removed from a comment. */

/* Complete target: [0x08059454, 0x0805AAA8), 5716 bytes, 1696 instructions,
 * including the 256-entry jump table at 0x08059478 and the literal pools.
 * The unit list task of the menu context at data_0200F428: func_08058D40
 * installs it (state 254) and func_0805ADA4 returns to it (states 0x42 and
 * 0xFF).  It draws the unit list, pages it seven rows at a time, opens the
 * unit's detail screen (0xDC-0xDE) and a two-row options window (0x3E-0x47),
 * and hands back to func_08058D40 (0xFF) or func_0805ADA4 (0xFE).  The case
 * bodies reach the shared tails (0x0805AA34 `*state = *r0`, 0x0805AA82 byte
 * store, 0x0805AA84 exit) through agbcc's long same-function BL jumps.
 */

typedef struct __attribute__((packed)) {
    u32 name;
    u8 unknown_04;
    u8 appearance;
    u8 unknown_06;
    u8 level;
    u32 health : 10;
    u32 magic : 10;
    u32 attack : 11;
    u32 defense : 11;
    u32 power : 11;
    u32 resistance : 11;
} UnitTemplate;

typedef struct {
    u8 unknown_0000[0x2E78];
    UnitTemplate templates[256];
} GameState;

typedef struct {
    u16 held;
    u16 pressed;
    u16 repeated;
} MenuInput;

typedef struct {
    u8 unknown_00[0x10];
    u8 *tiles;
    u16 *map;
} GraphicsState;

typedef struct {
    u8 *destination;
    u32 value;
    u32 state_value;
} ByteStore;

/* The ButtonAction, ByteStore, MenuList and MenuControls of
 * include/item_quantity_menu.h.  The action's argument is untyped here:
 * state 0x3F gives the second action func_0805AD30 and the state byte
 * itself (0x0805A42A-0x0805A432). */
typedef void (*MenuCallback)(void *argument);

typedef struct {
    MenuCallback callback;
    void *argument;
    u16 buttons;
    u16 unknown_0A;
} ButtonAction;

typedef struct {
    u8 unknown_00[8];
    u16 *dest;
    u16 *source;
    u8 unknown_10[5];
    u8 rows;
    u8 columns;
    u8 unknown_17;
    u16 count;
    s16 position;
    u16 first_tile;
    u8 stride;
    u8 palette;
} MenuList;

typedef struct {
    u8 unknown_00[0x11];
    u8 row;
    u8 unknown_12[2];
} MenuControls;

/* The context func_08058D40 and func_0805ADA4 share.  The layout follows
 * include/item_quantity_menu.h up to the list's cursor; the header is not
 * included because its content and message arrays cover the options window
 * at +0xEF0 and the saved selection and scroll at +0x1BB4/+0x1BB5 that
 * this screen uses (named as in src/0805AAA8.c; the header's saved_position
 * and saved_row are the item list's, at +0x1BBE/+0x1BBF).
 * The options window repeats the window/list/controls/cursor layout 0x1FC
 * bytes on.  The unit record at +0x3284, the two BG backups and the
 * control-flag copy play the roles of backup_first, backup_second and
 * control_flags in src/08055F10.c's states 100-102. */
typedef struct {
    u8 unknown_0000[0xB54];
    u8 text[0xCD4 - 0xB54];
    u8 phase;
    u8 resume;
    u8 unknown_0CD6[2];
    Table tasks;
    u32 handlers[2];
    u8 handler_flags[2];
    u8 unknown_0CF2[2];
    u8 window[0x2C];
    MenuList list;
    MenuControls controls;
    u8 cursor[0x14];
    u8 content[0xEF0 - 0xD68];
    u8 options_window[0x2C];
    MenuList options_list;
    MenuControls options_controls;
    u8 options_cursor[0x14];
    u8 options_content[0x1414 - 0xF64];
    u8 message[0x1BB4 - 0x1414];
    u8 saved_selection;
    u8 saved_scroll;
    u8 unit;
    u8 unknown_1BB7[9];
    u8 control[0x2C4C - 0x1BC0];
    ButtonAction actions[2];
    u8 unknown_2C64[0xC];
    ByteStore store;
    u8 unknown_2C7C[0x2CA0 - 0x2C7C];
    u8 next;
    u8 saved_next;
    u8 unknown_2CA2[0x3284 - 0x2CA2];
    u8 unit_record[0x338C - 0x3284];
    u8 unknown_338C[4];
    u8 *backup_first;
    u8 *backup_second;
    u8 control_flags[0x50];
} MenuContext;

extern MenuContext *data_0200F428;
extern GameState g_state_02000000;
extern MenuInput data_03000000;
extern GraphicsState data_030008B0;
extern GraphicsState data_03000990;
extern void *data_030027F4;
extern u8 data_0600C000[];
extern u8 data_0600D800[];
extern const u16 data_0852A13E[];
extern const u16 data_0839382C[];
extern const u32 g_table_085567F0[];
extern u8 g_state_0200F390;
extern u8 g_control_flags_03000940[];

extern void func_080592D0(void *store);
extern void func_0805AD30(void *state);
extern void DrawListCursor(void *object);
extern void DrawScrollArrows(void *object);
extern void func_0805ABB0(void);
extern void func_08058D40(u8 index, u8 *state);
extern void func_0805ADA4(u8 index, u8 *state);

extern void func_08006ADC(Table *tasks, u8 index, u32 callback);
extern u16 UpdateDialog(void);
extern s8 GetDialogChoice(void);
extern void SetCurrentDialog(void *object);
extern void SaveFullRowsBehindDialog(void);
extern void InitializeMenuCursors(void *window, void (*draw)(void *),
                          void (*cursor)(void *));
extern void InitializeMenuListForWindow(void *window, const void *content, u16 first,
                          u16 second);
extern void UpdateMenuCursors(void *window);
extern u8 UpdateWindow(void *window);
extern void RedrawList(MenuList *list);
extern void SetListRowPalette(MenuList *list, s8 row, u8 value);
extern u16 CountVisibleListRows(MenuList *list);
extern u16 GetListIndex(MenuList *list, s8 row);
extern void SetListCursorFlags(MenuControls *controls, u8 mask);
extern void UpdateScrollArrowFlags(void *cursor);
extern void SetListCursorRow(MenuControls *controls, u8 row);
extern void func_08017FBC(MenuControls *controls, u32 direction);
extern void OpenHelpDialog(void *context, u16 value, void *first,
                          void *second);
extern void OpenHelpDialogAtRow(void *context, u16 value, void *first,
                          void *second, u8 mode);
extern void *func_08022840(u32 size);
extern void func_08022854(void *object);
extern void func_08022E90(u16 duration, u8 mode);
extern void func_08029D20(void *control, u8 mode);
extern u8 func_08029D2C(void *control);
extern void func_08029F7C(void *menu, u8 flags, MenuCallback scroll,
                          void *argument, ButtonAction *actions,
                          u8 action_count);
extern void func_0802A1FC(void *window, u8 a, u8 b, u8 c, u8 d, u16 value,
                          u8 selection);
extern void CloseMenu(void *window, u8 appearance);
extern void func_0802A2C0(u8 x, u8 y, u8 width, u8 height);
extern void func_0802A370(u8 x, u8 y, u8 width, u8 height);
extern void func_0802B108(MenuList *list);
extern void func_0802B2E8(GraphicsState *graphics, u8 x, u8 y, u8 width,
                          u8 height);
extern void func_0802B368(void *window, u8 *destination, u8 first,
                          u8 second);
extern void func_0802B460(GraphicsState *graphics, u8 x, u8 y);
extern void func_0802B53C(void *message, u8 value);
extern u8 func_0802B548(void *message);
extern void func_0802B554(void *message, u8 value);
extern void func_0802B56C(void *message, u8 value);
extern void func_0802B584(void *message, u8 value);
extern void func_0802B59C(void *message, u8 value);
extern void func_08058890(u8 value);
extern void func_08058C48(void *unit, u8 index);
extern void func_08059344(u8 index, u8 x, u8 y);
extern void func_080593E0(u8 index);
extern void func_0805AAA8(void);
extern void func_0805AB34(u8 *state);
extern void func_0805C3D4(u32 text, MenuList *list, s8 row, u8 style);
extern void func_0805C434(u16 x, u16 y);
extern void func_0805C4BC(u8 selector, u8 value);
extern u32 func_080C8570(u8 first, u8 second, u8 selector);
extern void func_080CC510(u8 index);
extern u8 func_080CCAD8(u8 index);
extern u32 func_080CCB68(u8 index);
extern u8 func_080CCB94(void);
extern void func_08141540(u16 song_id);
extern void func_0814186C(const void *source, void *destination,
                          u32 control);
extern void *func_081443FC(void *destination, const void *source,
                           u32 byte_count);

/* The cursor row is read through the controls record's address, as in
 * src/0805ADA4.c, src/08055F10.c and src/08054E14.c: each read adds the
 * record's offset to the context and loads [base, #0x11] (0x08059AE4,
 * 0x08059D1C, 0x08059E80, 0x08059FE8, 0x0805A088, 0x0805A47A); the folded
 * 0xD51 offset of a member chain appears nowhere. */
#define CURSOR_ROW(controls) ((controls)->row)

/* The unit list is drawn from saved_scroll by one block that the ROM
 * carries three times: 0x080599E2-0x08059AB0 (states 0x15/0x16) and
 * 0x08059DA6-0x08059E5C and 0x08059F18-0x08059FD0 (page up and page down).
 * Each copy forms the list's address and stores the top row at [list, #0x1A]
 * (0x080599F2, 0x08059DB0, 0x08059F22), reads saved_scroll again for the
 * unit index, and steps the index before the row (0x08059A8C, 0x08059E3A,
 * 0x08059FAE).  The row text is the one func_0805ABB0 (src/0805ABB0.c) draws
 * for a single row: the unit's name, the recruit's name in style 4, or
 * g_table_085567F0[38]. */
#define DRAW_UNIT_LIST(list)                                                \
    {                                                                       \
        (list)->position = data_0200F428->saved_scroll;                     \
        item = data_0200F428->saved_scroll;                                 \
        for (i = 0; i < CountVisibleListRows(list); i++) {                         \
            if (g_state_02000000.templates[item].name)                      \
                func_0805C3D4(func_080CCB68(item), list, i, 0);     \
            else if (g_state_02000000.templates[item].unknown_04)           \
                func_0805C3D4(func_080CCB68(item), list, i, 4);     \
            else                                                            \
                func_0805C3D4(g_table_085567F0[38], list, i, 0);            \
            item++;                                                         \
        }                                                                   \
    }

/* plausible: LCD display control; 0x0805A8A0 clears its window 0 enable. */
#define REG_DISPCNT (*(volatile u16 *)0x04000000)

void func_08059454(u8 index, u8 *state)
{
    s8 i;
    s8 item;
    u16 fill;
    u16 *fill_source;

    switch (*state) {
    case 0x00:
        func_08029D20(data_0200F428->control, 4);
        data_0200F428->saved_selection = 0;
        data_0200F428->saved_scroll = 0;
        if (func_080CCB94() == 0) {
            func_0802B53C(data_0200F428->message, 4);
            func_0802B554(data_0200F428->message, 0x92);
            *state = 0x01;
        } else {
            func_0802B53C(data_0200F428->message, 4);
            func_0802B554(data_0200F428->message, 0x93);
            *state = 0x02;
        }
        break;
    case 0x01:
        if (func_0802B548(data_0200F428->message) == 5
            && (data_03000000.pressed & 1))
            *state = 0xFF;
        break;
    case 0x02:
        if (func_0802B548(data_0200F428->message) == 0)
            *state = 0x14;
        break;
    case 0x14:
        func_0802A2C0(0, 0, 0, 0);
        func_0802A1FC(data_0200F428->window, 2, 2, 0xE, 0x11, 0xC0, 1);
        func_0802B368(data_0200F428->window, data_0200F428->text, 10, 0);
        *state = 0x15;
        break;
    case 0x15:
    case 0x16:
        if (UpdateWindow(data_0200F428->window)) {
            func_0802B460(&data_030008B0, 0x18, 1);
            InitializeMenuListForWindow(data_0200F428->window, data_0200F428->content,
                          (data_0600C000 - data_030008B0.tiles) / 32, 0x14);
            DRAW_UNIT_LIST(&data_0200F428->list);
            RedrawList(&data_0200F428->list);
            InitializeMenuCursors(data_0200F428->window, DrawListCursor, DrawScrollArrows);
            SetListCursorRow(&data_0200F428->controls,
                          data_0200F428->saved_selection);
            SetListRowPalette(&data_0200F428->list,
                          CURSOR_ROW(&data_0200F428->controls), 11);
            func_0805C4BC(g_state_02000000.templates[data_0200F428->unit].level, 1);
            *state = 0x64;
            data_0200F428->next = 0x17;
        }
        break;
    case 0x17:
        data_0200F428->actions[0].buttons = 2;
        data_0200F428->actions[0].callback = func_080592D0;
        data_0200F428->actions[0].argument = &data_0200F428->store;
        data_0200F428->store.destination = state;
        data_0200F428->store.value = 0x28;
        data_0200F428->store.state_value = 0xFF;
        {
            /* Controls before list (0x08059B78, 0x08059B7E), as
             * src/0805AB34.c and src/0805AAA8.c read them. */
            MenuControls *controls = &data_0200F428->controls;

            data_0200F428->unit = GetListIndex(&data_0200F428->list, controls->row);
        }
        func_080593E0(data_0200F428->unit);
        *state = 0x18;
        break;
    case 0x18:
        if (data_03000000.pressed & 0x100) {
            if (g_state_02000000.templates[data_0200F428->unit].name == 0) {
                func_08141540(0x6B);
            } else {
                data_0200F428->next = 0x18;
                *state = 0xDC;
            }
        } else if (data_03000000.pressed & 1) {
            func_0805AB34(state);
        } else if (data_03000000.pressed & 4) {
            func_0802A2C0(2, 2, 0x1A, 6);
            SetCurrentDialog(data_0200F428);
            if (g_state_02000000.templates[data_0200F428->unit].name == 0)
                OpenHelpDialog(data_0200F428, 0x25, &data_030008B0, &data_03000990);
            else
                OpenHelpDialog(data_0200F428,
                              func_080C8570(func_080CCAD8(data_0200F428->unit),
                                            func_080CCAD8(data_0200F428->unit), 0)
                                  + 0x247,
                              &data_030008B0, &data_03000990);
            /* Both state stores are in the ROM (0x08059CC4, 0x08059CD4). */
            *state = 0xC8;
            data_0200F428->resume = 0x18;
            *state = 0xB4;
        } else if ((data_03000000.held & 0x200)
                   && (data_03000000.repeated & 0x40)) {
            if (data_0200F428->saved_scroll == 0) {
                if (CURSOR_ROW(&data_0200F428->controls) != 0) {
                    SetListRowPalette(&data_0200F428->list,
                                  CURSOR_ROW(&data_0200F428->controls), 0xFF);
                    SetListRowPalette(&data_0200F428->list, 0, 11);
                    SetListCursorRow(&data_0200F428->controls, 0);
                    func_08017FBC(&data_0200F428->controls, 0x40);
                    func_08141540(0x6D);
                    func_0805AAA8();
                }
            } else {
                if (data_0200F428->saved_scroll - 7 < 0)
                    data_0200F428->saved_scroll = 0;
                else
                    data_0200F428->saved_scroll -= 7;
                /* CpuFill16(0, list.source, rows * columns * 4): the SDK's
                 * vu16 temporary, spelled through a pointer until
                 * fftadecomp-kit#164 (0x08059D6E-0x08059D72 form the slot's
                 * address before the zero), and the byte size halved with
                 * lsrs (0x08059D8E), as src/0806E170.c writes it. */
                fill_source = &fill;
                *fill_source = 0;
                func_0814186C(fill_source, data_0200F428->list.source,
                              0x01000000 | ((u32)(data_0200F428->list.rows
                                                  * (data_0200F428->list.columns << 2)) >> 1));
                func_0802B108(&data_0200F428->list);
                DRAW_UNIT_LIST(&data_0200F428->list);
                RedrawList(&data_0200F428->list);
                SetListRowPalette(&data_0200F428->list,
                              CURSOR_ROW(&data_0200F428->controls), 11);
                func_0805AAA8();
                func_08141540(0x6D);
            }
        } else if ((data_03000000.held & 0x200)
                   && (data_03000000.repeated & 0x80)) {
            if (data_0200F428->saved_scroll == 13) {
                if (CURSOR_ROW(&data_0200F428->controls) != 6) {
                    SetListRowPalette(&data_0200F428->list,
                                  CURSOR_ROW(&data_0200F428->controls), 0xFF);
                    SetListRowPalette(&data_0200F428->list, 6, 11);
                    SetListCursorRow(&data_0200F428->controls, 6);
                    func_08017FBC(&data_0200F428->controls, 0x80);
                    func_08141540(0x6D);
                    func_0805AAA8();
                }
            } else {
                if (data_0200F428->saved_scroll + 7 > 13)
                    data_0200F428->saved_scroll = 13;
                else
                    data_0200F428->saved_scroll += 7;
                /* As above: 0x08059EE0-0x08059EE4, lsrs at 0x08059F00. */
                fill_source = &fill;
                *fill_source = 0;
                func_0814186C(fill_source, data_0200F428->list.source,
                              0x01000000 | ((u32)(data_0200F428->list.rows
                                                  * (data_0200F428->list.columns << 2)) >> 1));
                func_0802B108(&data_0200F428->list);
                DRAW_UNIT_LIST(&data_0200F428->list);
                RedrawList(&data_0200F428->list);
                SetListRowPalette(&data_0200F428->list,
                              CURSOR_ROW(&data_0200F428->controls), 11);
                func_0805AAA8();
                func_08141540(0x6D);
            }
        } else {
            SetListCursorFlags(&data_0200F428->controls, 3);
            func_08029F7C(data_0200F428->window, 0x80,
                          (MenuCallback)func_0805ABB0, 0,
                          data_0200F428->actions, 1);
            {
                /* Controls before list again (0x0805A038, 0x0805A03E), and
                 * the unit index item holds the selection across
                 * func_080593E0 (r6, 0x0805A04A-0x0805A068), as item does in
                 * src/08051DB4.c (and as src/08092784.c reuses its i in
                 * case 64). */
                MenuControls *controls = &data_0200F428->controls;

                item = GetListIndex(&data_0200F428->list, controls->row);
            }
            if (data_0200F428->unit != item) {
                func_080593E0(item);
                data_0200F428->unit = item;
                func_0805C4BC(g_state_02000000.templates[data_0200F428->unit].level, 1);
                data_0200F428->saved_selection =
                    CURSOR_ROW(&data_0200F428->controls);
                {
                    /* [list, #0x1A] at 0x0805A09A, as src/0805AAA8.c reads
                     * the scroll through its panel. */
                    MenuList *list = &data_0200F428->list;

                    data_0200F428->saved_scroll = list->position;
                }
            }
        }
        UpdateScrollArrowFlags(data_0200F428->cursor);
        UpdateMenuCursors(data_0200F428->window);
        break;
    case 0x28:
        data_0200F428->saved_next = data_0200F428->next;
        CloseMenu(data_0200F428->window, 1);
        *state = 0x78;
        data_0200F428->next = 0x29;
        break;
    case 0x29:
        if (UpdateWindow(data_0200F428->window)) {
            func_0802B2E8(&data_030008B0, 0x18, 1, 3, 2);
            func_0802A370(0, 0, 0, 0);
            *state = data_0200F428->saved_next;
        }
        break;
    case 0x2C:
        CloseMenu(data_0200F428->window, 1);
        *state = 0x78;
        data_0200F428->next = 0x2D;
        break;
    case 0x2D:
        if (UpdateWindow(data_0200F428->window)) {
            func_0802B2E8(&data_030008B0, 0x18, 1, 3, 2);
            func_0802B59C(data_0200F428->message, 0);
            func_0802B53C(data_0200F428->message, 1);
            func_0802B56C(data_0200F428->message, 0x36);
            func_0802B554(data_0200F428->message, 0x94);
            *state = 0x2E;
        }
        break;
    case 0x2E:
        if (func_0802B548(data_0200F428->message) == 0) {
            func_0802A1FC(data_0200F428->window, 2, 2, 0xE, 0x11, 0xC0, 1);
            func_0802B368(data_0200F428->window, data_0200F428->text, 10, 0);
            *state = 0x16;
        }
        break;
    case 0x3C:
        func_0802B584(data_0200F428->message, func_080CCAD8(data_0200F428->unit));
        func_0802B59C(data_0200F428->message, 0);
        func_0802B53C(data_0200F428->message, 2);
        func_08058890(g_state_02000000.templates[data_0200F428->unit].level);
        *state = 0x3D;
        break;
    case 0x3D:
        if (func_0802B548(data_0200F428->message) == 5)
            *state = 0x3E;
        break;
    case 0x3E:
        func_0802A1FC(data_0200F428->options_window, 0, 9, 10, 7, 0x180, 0);
        func_0802B368(data_0200F428->options_window, data_0200F428->text, 3, 0);
        *state = 0x3F;
        break;
    case 0x3F:
        if (UpdateWindow(data_0200F428->options_window)) {
            InitializeMenuListForWindow(data_0200F428->options_window,
                          data_0200F428->options_content,
                          (data_0600D800 - data_030008B0.tiles) / 32, 2);
            /* The row counter is item again (r6, 0x0805A3A4). */
            for (item = 0; item < CountVisibleListRows(&data_0200F428->options_list); item++)
                func_0805C3D4(g_table_085567F0[item + 39],
                              &data_0200F428->options_list, item, 0);
            RedrawList(&data_0200F428->options_list);
            InitializeMenuCursors(data_0200F428->options_window, DrawListCursor, 0);
            SetListCursorFlags(&data_0200F428->options_controls, 3);
            SetListRowPalette(&data_0200F428->options_list, 0, 11);
            data_0200F428->actions[0].buttons = 2;
            data_0200F428->actions[0].callback = func_080592D0;
            data_0200F428->actions[0].argument = &data_0200F428->store;
            data_0200F428->store.destination = state;
            data_0200F428->store.value = 0x43;
            data_0200F428->store.state_value = 0x14;
            data_0200F428->actions[1].buttons = 1;
            data_0200F428->actions[1].callback = func_0805AD30;
            data_0200F428->actions[1].argument = state;
            *state = 0x40;
        }
        break;
    case 0x40:
        if (data_03000000.pressed & 4) {
            OpenHelpDialogAtRow(data_0200F428,
                          data_0852A13E[data_0839382C[CURSOR_ROW(&data_0200F428->options_controls)]],
                          &data_030008B0, &data_03000990, 2);
            SetCurrentDialog(data_0200F428);
            SaveFullRowsBehindDialog();
            data_0200F428->resume = 0x40;
            *state = 0xC8;
        } else {
            func_08029F7C(data_0200F428->options_window, 0x80, 0, 0,
                          data_0200F428->actions, 2);
        }
        UpdateMenuCursors(data_0200F428->options_window);
        break;
    case 0x41:
        CloseMenu(data_0200F428->options_window, 0);
        *state = 0x42;
        break;
    case 0x42:
        if (UpdateWindow(data_0200F428->options_window))
            *state = data_0200F428->next;
        break;
    case 0x43:
        CloseMenu(data_0200F428->options_window, 0);
        func_0802B53C(data_0200F428->message, 6);
        *state = 0x44;
        break;
    case 0x44:
        if (UpdateWindow(data_0200F428->options_window)
            && func_0802B548(data_0200F428->message) == 0)
            *state = data_0200F428->next;
        break;
    case 0x45:
        func_0802B53C(data_0200F428->message, 6);
        *state = 0x46;
        break;
    case 0x46:
        if (func_0802B548(data_0200F428->message) == 0) {
            func_0802B56C(data_0200F428->message, 2);
            func_0802B59C(data_0200F428->message, 1);
            func_0802B53C(data_0200F428->message, 1);
            func_0802B554(data_0200F428->message, 0x99);
            *state = 0x47;
        }
        break;
    case 0x47:
        if (func_0802B548(data_0200F428->message) == 0)
            *state = 0x3C;
        break;
    case 0x50:
        func_0802B53C(data_0200F428->message, 6);
        *state = 0x51;
        break;
    case 0x51:
        if (func_0802B548(data_0200F428->message) == 0) {
            func_0802B56C(data_0200F428->message, 0x36);
            func_0802B59C(data_0200F428->message, 0);
            func_0802B53C(data_0200F428->message, 1);
            func_0802B554(data_0200F428->message, 0x95);
            *state = 0x52;
        }
        break;
    case 0x52:
        if (func_0802B548(data_0200F428->message) == 5) {
            if (GetDialogChoice() == 0) {
                func_0802B53C(data_0200F428->message, 4);
                func_0802B554(data_0200F428->message, 0x96);
                func_080CC510(data_0200F428->unit);
                *state = 0x53;
            } else {
                func_0802B53C(data_0200F428->message, 4);
                func_0802B554(data_0200F428->message, 0x98);
                *state = 0x55;
            }
        }
        break;
    case 0x53:
        if (func_0802B548(data_0200F428->message) == 5
            && (data_03000000.pressed & 1)) {
            func_0802B53C(data_0200F428->message, 6);
            *state = 0x54;
        }
        break;
    case 0x54:
        if (func_0802B548(data_0200F428->message) == 0)
            *state = 0x14;
        break;
    case 0x55:
        if (func_0802B548(data_0200F428->message) == 5
            && (data_03000000.pressed & 1)) {
            func_0802B53C(data_0200F428->message, 6);
            *state = 0x56;
        }
        break;
    case 0x56:
        if (func_0802B548(data_0200F428->message) == 0)
            *state = 0x3C;
        break;
    case 0x64:
        if (func_08029D2C(data_0200F428->control) == 4) {
            func_08059344(data_0200F428->unit, 0x12, 8);
            *state = 0x65;
        } else {
            *state = data_0200F428->next;
        }
        break;
    case 0x65:
        if (func_08029D2C(data_0200F428->control) == 1)
            *state = data_0200F428->next;
        break;
    case 0x78:
        if (func_08029D2C(data_0200F428->control) == 1) {
            func_08029D20(data_0200F428->control, 2);
            *state = 0x79;
        } else {
            *state = data_0200F428->next;
        }
        break;
    case 0x79:
        if (func_08029D2C(data_0200F428->control) == 4)
            *state = data_0200F428->next;
        break;
    case 0xB4:
        if (UpdateDialog()) {
            REG_DISPCNT &= ~0x2000;
            func_0802A2C0(0, 0, 0, 0);
            SetCurrentDialog(data_0200F428->message);
            *state = data_0200F428->resume;
        }
        break;
    case 0xC8:
        if (UpdateDialog()) {
            SetCurrentDialog(data_0200F428->message);
            *state = data_0200F428->resume;
        }
        break;
    case 0xDC:
        func_081443FC(data_0200F428->control_flags, g_control_flags_03000940, 0x50);
        func_08058C48(data_0200F428->unit_record, data_0200F428->unit);
        data_030027F4 = data_0200F428->unit_record;
        data_0200F428->backup_first = func_08022840(0x6C00);
        data_0200F428->backup_second = func_08022840(0x1000);
        func_0814186C(data_03000990.tiles, data_0200F428->backup_first, 0x3600);
        func_0814186C(data_03000990.map, data_0200F428->backup_second, 0x800);
        func_08022E90(4, 16);
        g_state_0200F390 = 0x1B;
        *state = 0xDD;
        break;
    case 0xDD:
        if (g_state_0200F390 == 0x20) {
            func_0814186C(data_0200F428->backup_first, data_03000990.tiles, 0x3600);
            func_0814186C(data_0200F428->backup_second, data_03000990.map, 0x800);
            func_08022854(data_0200F428->backup_first);
            func_08022854(data_0200F428->backup_second);
            func_081443FC(g_control_flags_03000940, data_0200F428->control_flags, 0x50);
            *state = 0xDE;
        }
        break;
    case 0xDE:
        if (g_state_0200F390 == 0)
            *state = data_0200F428->next;
        break;
    case 0xFE:
        func_08006ADC(&data_0200F428->tasks, 0, (u32)func_0805ADA4);
        break;
    case 0xFF:
        func_08006ADC(&data_0200F428->tasks, 0, (u32)func_08058D40);
        data_0200F428->handler_flags[0] = 1;
        break;
    }
    func_0805C434(0xAC, 0x54);
}
