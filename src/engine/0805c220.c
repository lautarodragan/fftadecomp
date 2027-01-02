#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/0805C220.c; SHA256 0fade3e82432616a260648dbcf7236e98276a1dd8dbc4d6a10806e20c8f7abdd; original notices retained. Local adaptation: hex dump removed from a comment. */

#include "abi/upstream/shubshub/headers-abf21d825bd8/item_quantity_menu.h"

typedef struct {
    u8 unknown_00[0x10];
    u8 *tiles;
} GraphicsState;

typedef struct {
    u16 name;
    u16 description;
    u8 unknown_04[4];
    u8 category;
    u8 unknown_09[0x17];
} ItemDefinition;

extern GraphicsState data_030008B0;
extern const ItemDefinition g_table_0851D180[];
extern const u8 *const g_table_08526680[];
extern void func_080CB980(void *output, u32 item);
extern void func_0814186C(const void *source, void *destination, u32 control);
extern u16 DrawTextLine(void *text_state, void *tiles, const u8 *string, u8 style, u8 spacing);
extern u16 GetTextWidthInTiles(const u8 *string);
extern void ClearTextTiles(void *destination, u16 tiles);
extern void func_0802979C(void *text_state, void *tiles, u32 number, u32 digits, u32 style);
extern u8 func_080CB99C(u16 item);

static inline void render_name(void *context, u8 *tiles, u16 item, u8 style)
{
    u16 name_tiles;

    DrawTextLine(context, tiles + 128,
                  g_table_08526680[g_table_0851D180[item].name], style, 1);
    name_tiles = GetTextWidthInTiles(g_table_08526680[g_table_0851D180[item].name]) + 2;
    ClearTextTiles(tiles + name_tiles * 64, (14 - name_tiles) * 2);
}

/* Complete [0x0805C220, 0x0805C340), 288 bytes and 124 instructions.
 */
void func_0805C220(MenuList *list, u16 item, u8 quantity, u32 row_arg, u32 style_arg)
{
    u16 row = row_arg;
    u8 style = style_arg;
    u32 icon[32];
    u16 selection, offset;
    u8 *tiles;

    func_080CB980(icon, item);
    selection = GetListIndex(list, row);
    offset = selection % (list->columns + 1) * list->rows * 2;
    tiles = data_030008B0.tiles + (list->first_tile + offset) * 32;
    func_0814186C(icon, tiles, 64);
    render_name(data_0200F428->panel, tiles, item, style);
    func_0802979C(data_0200F428->panel, tiles + 14 * 64, quantity, 2, style);
    func_0805C340(list, row, selection, func_080CB99C(item) + 13);
}
