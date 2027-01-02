#include "abi/upstream/shubshub/headers-abf21d825bd8/item_quantity_menu.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/0805BE68.c; SHA256 1967d3aaa4c5d489694a81858839807e984f7db5f0638a3f9f08bd4702133cb2; original notices retained. Local adaptation: hex dump removed from a comment. */

typedef struct {
    u8 unknown_00[0x10];
    u8 *tiles;
} GraphicsState;

typedef void (*MenuCallback)(void *);
extern GraphicsState data_030008B0;
extern u8 data_0600C000[];
extern u16 func_080CC7F8(MenuEntry *output, u8 selector);
extern void func_0814186C(const void *, void *, u32);
extern void InitializeMenuListForWindow(void *, const void *, u16, u16);
extern void InitializeMenuCursors(void *, MenuCallback, MenuCallback);
extern void DrawListCursor(void *);
extern void SetListCursorRow(MenuControls *controls, u8 row);
extern void func_0805C02C(void *window);
extern void func_0805C09C(void);
extern void func_0802B108(MenuList *);

/* Complete target: [0x0805BE68, 0x0805BFC0), 344 bytes, 136 instructions.
 */
void func_0805BE68(u8 position, u8 row)
{
    MenuList *list;
    u16 fill;
    u8 count;
    s8 i;
    s8 item;
    MenuControls *controls;

    data_0200F428->count = func_080CC7F8(data_0200F428->entries, 5);
    list = &data_0200F428->list;
    fill = 0;
    func_0814186C(&fill, list->source,
                  0x01000000 | (list->rows * list->columns * 2));
    InitializeMenuListForWindow(data_0200F428->window, data_0200F428->content,
                  (data_0600C000 - data_030008B0.tiles) / 32,
                  data_0200F428->count);
    list->position = position;
    count = data_0200F428->count <= 4 ? data_0200F428->count : 4;
    for (i = 0, item = list->position; i < count; i++, item++)
        func_0805C220(list, data_0200F428->entries[item].identifier,
                      data_0200F428->entries[item].quantity, i, 0);
    InitializeMenuCursors(data_0200F428->window, DrawListCursor, 0);
    SetListCursorRow(&data_0200F428->controls, row);
    func_0805C02C(data_0200F428->window);
    func_0805C09C();
    func_0802B108(list);
    /* The ROM forms base + 0xD40 at 0x0805BF8C and reads row with
     * ldrb #0x11 at 0x0805BF8E rather than one folded 0xD51 offset; merged
     * src/0805262C.c and src/0805BFC0.c read the row through the same local. */
    controls = &data_0200F428->controls;
    data_0200F428->selected = controls->row;
}
