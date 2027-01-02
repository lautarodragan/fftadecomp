#include "abi/upstream/shubshub/headers-abf21d825bd8/item_quantity_menu.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/0805ADA4.c; SHA256 2d3f1918f46e7c6869a7cf20841f517332c924b4d3658a280cf2517584b6b3eb; original notices retained. Local adaptation: hex dump removed from a comment. */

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
    u8 unknown_00[8];
    u32 count;
    u8 unknown_0C[2];
    u16 item;
} MessageArguments;

/* The input word and the two BG layers are declared identically in
 * src/08055F10.c and src/0805ADA4.c; data_03000990 is the second layer,
 * whose stride (+0x0C) and map (+0x14) func_0802B164 reads.  The action
 * records, the list, its controls and the context come from
 * include/item_quantity_menu.h. */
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
    u16 identifier;
    u8 quantity;
    u8 unknown_03;
} InventoryRecord;

typedef void (*MenuCallback)(void *argument);

extern GameState g_state_02000000;
extern MessageArguments gTextContext;
extern MenuInput data_03000000;
extern GraphicsState data_030008B0;
extern GraphicsState data_03000990;
extern u8 data_0600C000[];

extern void func_080592D0(const ByteStore *store);
extern void func_08059454(u8 index, u8 *state);
extern void func_0805C10C(void);

extern void func_08001CF0(const void *, s32, s32, u8, u8, u8, u8, u8, u32,
                          u8, u32);
extern u16 UpdateDialog(void);
extern s8 GetDialogChoice(void);
extern void SetCurrentDialog(void *object);
extern void SaveFullRowsBehindDialog(void);
extern void UpdateMenuCursors(void *window);
extern u8 UpdateWindow(void *window);
extern void SetListCursorRow(MenuControls *controls, u8 row);
extern void func_08017FBC(void *object, u32 direction);
extern void OpenHelpDialogAtRow(void *context, u16 value, void *first,
                          void *second, u8 mode);
extern void func_0802995C(void *control);
extern void func_08029CD8(void *control, u8 first, u8 second);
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
extern void func_0802A424(u8 x, u8 y, u8 width, u8 height);
extern void func_0802A5CC(void *dialog, void *panel, u16 index, u16 field,
                          u8 mode, u8 x, u8 y);
extern void func_0802A6A0(void *dialog);
extern void func_0802AB4C(void *dialog, u8 value);
extern u8 func_0802AB54(void *dialog);
extern u8 func_0802AB5C(void *dialog);
extern void func_0802B108(MenuList *list);
extern void func_0802B164(void *panel, GraphicsState *first,
                          GraphicsState *second, u16 tile, u16 identifier,
                          u8 x, u8 y);
extern void func_0802B2A8(GraphicsState *first, GraphicsState *second, u8 x,
                          u8 y);
extern void func_0802B368(void *window, u8 *destination, u8 first,
                          u8 second);
extern void *func_0802B3D4(void *animation);
extern u16 func_0802B430(void *animation, u8 index);
extern void func_0802B53C(void *message, u8 value);
extern u8 func_0802B548(void *message);
extern void func_0802B554(void *message, u8 value);
extern void func_0802B56C(void *message, u8 value);
extern void func_0802B584(void *message, u8 value);
extern void func_0802B590(void *message, u8 value);
extern void func_0802B59C(void *message, u8 value);
extern void func_08058890(u8 value);
extern void func_08058908(u8 category, u16 id, u8 count);
extern u8 func_08058C0C(void);
extern void func_08059344(u8 index, u8 x, u8 y);
extern void func_0805BE68(u8 position, u8 row);
extern void func_0805BFC0(u8 *state);
extern void func_0805C09C(void);
extern void func_0805C4BC(u8 selector, u8 value);
extern void func_0805C568(void);
extern s32 func_080CA7A4(u16 identifier, u8 selector);
extern InventoryRecord *func_080CB210(u32 identifier, s32 *count);
extern u16 func_080CC86C(u16 identifier);
extern u8 func_080CCAD8(u8 index);
extern void func_08141540(u16 song_id);

/* Complete target: [0x0805ADA4, 0x0805BE68), 4292 bytes, 1181 instructions
 * (a 256-entry jump table at 0x0805ADCC dispatches the state byte).
 */
/* The cursor row is read through the controls record's address, beside its
 * setter SetListCursorRow: each of the five reads adds 0xD40 to the context and
 * loads [base, #0x11] from it (ldrb at 0x0805B3D4, 0x0805B452, 0x0805B49C,
 * 0x0805B4FC in the shared func_0805BE68 tail, and 0x0805B574 for
 * GetListIndex), as in src/08054E14.c and src/08055F10.c. */
#define CURSOR_ROW(controls) ((controls)->row)

void func_0805ADA4(u8 index, u8 *state)
{
    switch (*state) {
    case 0x00:
        func_0802B590(data_0200F428->message, 0);
        func_0805C4BC(g_state_02000000.templates[data_0200F428->unit].level, 0);
        func_0802AB4C(data_0200F428->dialog, 8);
        /* One load of data_0200F428 (0x0805B200) serves both byte stores. */
        data_0200F428->saved_position = data_0200F428->saved_row = 0;
        *state = 0x14;
        break;
    case 0x14:
        func_0802A1FC(data_0200F428->window, 2, 9, 18, 11, 192, 1);
        func_0802B368(data_0200F428->window, data_0200F428->text, 15, 8);
        func_0805C568();
        data_0200F428->unknown_338C = 0;
        *state = 0x15;
        break;
    case 0x15:
        if (UpdateWindow(data_0200F428->window)) {
            func_0805BE68(data_0200F428->saved_position, data_0200F428->saved_row);
            func_08029CD8(data_0200F428->control, 0, 0);
            data_0200F428->actions[0].buttons = 2;
            data_0200F428->actions[0].callback = func_080592D0;
            data_0200F428->actions[0].argument = &data_0200F428->store;
            data_0200F428->store.destination = state;
            data_0200F428->store.value = 0x8C;
            *state = 0xA0;
            data_0200F428->next = 0x16;
        }
        break;
    case 0x16:
        if (data_03000000.pressed & 1) {
            func_0805BFC0(state);
        } else if (data_03000000.pressed & 4) {
            OpenHelpDialogAtRow(data_0200F428,
                          func_080CA7A4(data_0200F428->entries[data_0200F428->selected].identifier, 1),
                          &data_030008B0, &data_03000990, 2);
            SetCurrentDialog(data_0200F428);
            SaveFullRowsBehindDialog();
            *state = 0xC8;
            data_0200F428->resume = 0x16;
        } else if ((data_03000000.held & 0x200) && (data_03000000.repeated & 0x40)) {
            if (data_0200F428->list.position == 0) {
                if (CURSOR_ROW(&data_0200F428->controls) != 0) {
                    SetListCursorRow(&data_0200F428->controls, 0);
                    func_08017FBC(&data_0200F428->controls, 0x40);
                    func_08141540(0x6D);
                }
            } else {
                /* The test reads the sum as an s16 (lsls at 0x0805B3FE); the
                 * store subtracts 4 from the loaded halfword again
                 * (0x0805B410). */
                s16 top = data_0200F428->list.position - 4;

                if (top < 0)
                    data_0200F428->saved_position = 0;
                else
                    data_0200F428->saved_position = data_0200F428->list.position - 4;
                func_0805BE68(data_0200F428->saved_position, CURSOR_ROW(&data_0200F428->controls));
                func_08141540(0x6D);
            }
        } else if ((data_03000000.held & 0x200) && (data_03000000.repeated & 0x80)) {
            if (data_0200F428->count <= 4
                && CURSOR_ROW(&data_0200F428->controls) != data_0200F428->count - 1) {
                SetListCursorRow(&data_0200F428->controls, data_0200F428->count - 1);
                func_08017FBC(&data_0200F428->controls, 0x80);
                func_08141540(0x6D);
            } else if (data_0200F428->list.position == data_0200F428->count - 4) {
                if (CURSOR_ROW(&data_0200F428->controls) != 3) {
                    SetListCursorRow(&data_0200F428->controls, 3);
                    func_08017FBC(&data_0200F428->controls, 0x80);
                    func_08141540(0x6D);
                }
            } else if (data_0200F428->count > 4) {
                /* As above: lsls/asrs at 0x0805B4CE for the test, and the
                 * store adds 4 to the loaded halfword again (0x0805B4E4). */
                s16 top = data_0200F428->list.position + 4;

                if (top > data_0200F428->count - 4)
                    data_0200F428->saved_position = data_0200F428->count - 4;
                else
                    data_0200F428->saved_position = data_0200F428->list.position + 4;
                func_0805BE68(data_0200F428->saved_position, CURSOR_ROW(&data_0200F428->controls));
                func_08141540(0x6D);
            }
        } else {
            u8 selected;
            u8 row;

            if (data_0200F428->count <= 4)
                func_08029F7C(data_0200F428->window, 1, 0, 0, data_0200F428->actions, 1);
            else
                func_08029F7C(data_0200F428->window, 0, (MenuCallback)func_0805C10C, 0,
                              data_0200F428->actions, 1);
            row = CURSOR_ROW(&data_0200F428->controls);
            selected = GetListIndex(&data_0200F428->list, row);
            if (data_0200F428->selected != selected) {
                func_0805C09C();
                func_0802B108(&data_0200F428->list);
                data_0200F428->selected = selected;
            }
        }
        UpdateMenuCursors(data_0200F428->window);
        break;
    case 0x28:
        func_0802A5CC(data_0200F428->dialog, data_0200F428->panel, 0x308, 0x30C,
                      data_0200F428->entries[data_0200F428->selected].quantity, 17, 11);
        func_0802A2C0(0, 0, 0, 0);
        func_0802A370(0, 0, 0, 0);
        func_0802A424(3, 11, 13, 2);
        func_0802B164(data_0200F428->panel, &data_030008B0, &data_03000990,
                      (data_0600C000 - data_030008B0.tiles) / 32,
                      data_0200F428->entries[data_0200F428->selected].identifier, 3, 11);
        *state = 0x29;
        break;
    case 0x29:
        if (func_0802AB54(data_0200F428->dialog) == 1)
            *state = 0x2A;
        break;
    case 0x2A:
        if (data_03000000.pressed & 1) {
            func_08141540(100);
            func_0802AB4C(data_0200F428->dialog, 2);
            *state = 0x3C;
        } else if (data_03000000.pressed & 2) {
            func_08141540(0x69);
            func_0802AB4C(data_0200F428->dialog, 5);
            func_0802B2A8(&data_030008B0, &data_03000990, 3, 11);
            *state = 0x14;
        }
        break;
    case 0x3C:
        *state = 0x50;
        data_0200F428->next = 0x3D;
        break;
    case 0x3D:
        gTextContext.item = data_0200F428->entries[data_0200F428->selected].identifier;
        gTextContext.count = func_0802AB5C(data_0200F428->dialog);
        func_0802B56C(data_0200F428->message, 2);
        func_0802B59C(data_0200F428->message, 1);
        func_0802B53C(data_0200F428->message, 1);
        func_0802B554(data_0200F428->message, 0x9A);
        func_0802A2C0(0, 0, 0, 0);
        func_0802A370(0, 0, 0, 0);
        func_0802A424(3, 11, 13, 2);
        *state = 0x3E;
        break;
    case 0x3E:
        if (func_0802B548(data_0200F428->message) == 5) {
            func_0802B53C(data_0200F428->message, 4);
            if (GetDialogChoice() == 0) {
                func_08058908(data_0200F428->unit,
                              data_0200F428->entries[data_0200F428->selected].identifier,
                              func_0802AB5C(data_0200F428->dialog));
                func_080CB210(data_0200F428->entries[data_0200F428->selected].identifier, 0)
                    [func_080CC86C(data_0200F428->entries[data_0200F428->selected].identifier)]
                    .quantity -= func_0802AB5C(data_0200F428->dialog);
                data_0200F428->saved_position = data_0200F428->saved_row = 0;
                data_0200F428->unknown_338C = 1;
                func_0805C4BC(g_state_02000000.templates[data_0200F428->unit].level, 0);
                *state = 0x41;
            } else if (GetDialogChoice() == 1) {
                func_0802B554(data_0200F428->message, 0x9E);
                *state = 0x3F;
            } else if (GetDialogChoice() == -1) {
                func_0802B53C(data_0200F428->message, 6);
                *state = 0x43;
            }
        }
        break;
    case 0x3F:
        if (func_0802B548(data_0200F428->message) == 0) {
            *state = 0x50;
            data_0200F428->next = 0x40;
            func_0802AB4C(data_0200F428->dialog, 5);
            func_0802B2A8(&data_030008B0, &data_03000990, 3, 11);
        }
        break;
    case 0x40:
        *state = 0x64;
        data_0200F428->next = 0x14;
        break;
    case 0x41:
        if (func_0802B548(data_0200F428->message) == 5 && (data_03000000.pressed & 1)) {
            if (func_08058C0C() == 0) {
                func_0802B53C(data_0200F428->message, 4);
                func_0802B554(data_0200F428->message, 0x99);
                func_08029D20(data_0200F428->control, 2);
                func_0802AB4C(data_0200F428->dialog, 5);
                func_0802B2A8(&data_030008B0, &data_03000990, 3, 11);
                *state = 0x42;
            } else {
                func_0802B53C(data_0200F428->message, 6);
                *state = 0x3F;
            }
        }
        break;
    case 0x42:
        if (func_0802B548(data_0200F428->message) == 0
            && func_08029D2C(data_0200F428->control) == 4) {
            func_0802A370(0, 0, 0, 0);
            func_0802B590(data_0200F428->message, 1);
            func_08006ADC(&data_0200F428->tasks, 0, (u32)func_08059454);
            data_0200F428->handler_flags[0] = 0x3C;
        }
        break;
    case 0x43:
        if (func_0802B548(data_0200F428->message) == 0) {
            func_0802A424(3, 11, 13, 2);
            *state = 0x65;
            data_0200F428->next = 0x44;
        }
        break;
    case 0x44:
        func_0802AB4C(data_0200F428->dialog, 1);
        *state = 0x2A;
        break;
    case 0x50:
        func_0802B53C(data_0200F428->message, 6);
        *state = 0x51;
        break;
    case 0x51:
        if (func_0802B548(data_0200F428->message) == 0)
            *state = data_0200F428->next;
        break;
    case 0x64:
        /* The table sends 0x64 to 0x0805BB34, one bl ahead of 0x65's
         * 0x0805BB38: 0x64 falls through. */
        func_0805C568();
    case 0x65:
        func_0802B584(data_0200F428->message, func_080CCAD8(data_0200F428->unit));
        func_0802B59C(data_0200F428->message, 0);
        func_0802B53C(data_0200F428->message, 2);
        func_08058890(g_state_02000000.templates[data_0200F428->unit].level);
        *state = 0x66;
        break;
    case 0x66:
        if (func_0802B548(data_0200F428->message) == 5)
            *state = data_0200F428->next;
        break;
    case 0x78:
        CloseMenu(data_0200F428->window, 1);
        *state = 0x79;
        break;
    case 0x79:
        if (UpdateWindow(data_0200F428->window))
            *state = data_0200F428->next;
        break;
    case 0x8C:
        *state = 0xB4;
        data_0200F428->next = 0x8D;
        break;
    case 0x8D:
        CloseMenu(data_0200F428->window, 1);
        *state = 0x8E;
        break;
    case 0x8E:
        if (UpdateWindow(data_0200F428->window))
            *state = 0xFF;
        break;
    case 0xA0:
        if (func_08029D2C(data_0200F428->control) == 4) {
            func_08059344(data_0200F428->unit, 0x17, 10);
            *state = 0xA1;
        } else {
            *state = data_0200F428->next;
        }
        break;
    case 0xA1:
        if (func_08029D2C(data_0200F428->control) == 1)
            *state = data_0200F428->next;
        break;
    case 0xB4:
        if (func_08029D2C(data_0200F428->control) == 1) {
            func_08029D20(data_0200F428->control, 2);
            *state = 0xB5;
        } else {
            *state = data_0200F428->next;
        }
        break;
    case 0xB5:
        if (func_08029D2C(data_0200F428->control) == 4)
            *state = data_0200F428->next;
        break;
    case 0xC8:
        if (UpdateDialog()) {
            SetCurrentDialog(data_0200F428->message);
            *state = data_0200F428->resume;
        }
        break;
    case 0xFF:
        func_0802B590(data_0200F428->message, 1);
        func_0802A370(0, 0, 0, 0);
        func_08006ADC(&data_0200F428->tasks, 0, (u32)func_08059454);
        data_0200F428->handler_flags[0] = 0x3E;
        break;
    }

    func_0802995C(data_0200F428->control);
    if (func_08029D2C(data_0200F428->control) == 1
        && g_state_02000000.templates[data_0200F428->unit].name != 0
        && data_0200F428->unknown_338C == 0) {
        if (func_0802B430(data_0200F428->animation, 2))
            func_0805C4BC(g_state_02000000.templates[data_0200F428->unit].level, 0);
        func_08001CF0(func_0802B3D4(data_0200F428->animation), 0xD4, 100, 0, 0,
                      0, 0, 0, 800, 0, 0);
    }
    func_0802A6A0(data_0200F428->dialog);
}
