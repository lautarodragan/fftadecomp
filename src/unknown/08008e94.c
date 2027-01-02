#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/08008E94.c; SHA256 b09f03101421dfdda213077727888ca6d76c119fba0f6cf7c8a3e60ce798920e; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

/* Complete [0x08008E94, 0x08008F94): 256 bytes, 109 instructions,
 * two alignment bytes and four literal words.
 */

typedef struct {
    u8 unknown_00[0x14];
    u16 *tiles;
} Display;

typedef struct {
    u8 unknown_00[4];
    u16 setting;
    u8 unknown_06[8];
    u16 tile;
} Descriptor;

typedef struct {
    u8 unknown_00[0x12];
    u8 width;
    u8 height;
    u8 unknown_14[0x18];
} Window;

typedef struct {
    u8 unknown_00[0x1A];
    u16 selection;
    u8 unknown_1C[4];
} List;

typedef struct {
    u16 unknown_00;
    u16 row;
    u8 unknown_04[0x14];
    Display *display;
    u8 unknown_1C[5];
    u8 count;
    u8 unknown_22[0x292];
    Descriptor descriptor;
    Window window;
    List list;
    u8 cursor[0x28];
    u8 unknown_338[0x128];
    u8 text[1];
} State;

typedef void (*Callback)(void *);

extern State *data_02009188;

extern void InitializeMenuList(void *object, const void *content, u8 width,
                          u8 height, u16 first, u16 second);
extern u16 CountVisibleListRows(List *list);
extern void func_08008F94(s16 index);
extern void RedrawList(List *list);
extern void SetListRowPalette(List *list, u8 row, u8 value);
extern void InitializeMenuCursors(void *window, Callback first, Callback second);
extern void DrawListCursor(void *);
extern void DrawScrollArrows(void *);
extern void SetListCursorRow(void *cursor, u8 row);
extern void func_08009414(u8 index);
extern void PlaceTextTiles(u16 *tilemap, u8 column, u8 row, u8 width,
                          u8 height, u8 stride, u16 tile, u8 palette);
extern void UpdateMenuCursors(void *window);

void func_08008E94(void)
{
    Window *window = &data_02009188->window;
    Descriptor *descriptor = &data_02009188->descriptor;
    List *list = &data_02009188->list;
    u8 *cursor = data_02009188->cursor;
    s32 index;

    InitializeMenuList(window, data_02009188->text, window->width,
                  window->height - 5,
                  data_02009188->row + descriptor->tile,
                  descriptor->setting);
    list->selection = 0;
    data_02009188->count = CountVisibleListRows(list);
    for (index = 0; index < data_02009188->count; index++)
        func_08008F94(index);
    RedrawList(list);
    SetListRowPalette(list, 0, 11);
    InitializeMenuCursors(window, DrawListCursor, DrawScrollArrows);
    SetListCursorRow(cursor, 0);
    func_08009414(0);
    PlaceTextTiles(data_02009188->display->tiles, 4, 15, 22, 2, 32,
                  0x134 + data_02009188->row, 12);
    UpdateMenuCursors(window);
}
