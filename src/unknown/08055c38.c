/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 11946243ba373da48154ed04cb3bb31e52dad97b
 * Original file: src/08055C38.c
 * Original SHA-256: f81081267b59d0eb0ca7931bdda1f6701504c836690e5aa989451799bc966397
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/interfaces/08001fec_bindings.h"

/* Complete 0x08055C38..0x08055DC4, 396 bytes, 143 reached instructions.
 */
typedef struct {
    u8 unknown_00[8];
    u16 *dest;
    u16 *source;
    u8 unknown_10[5];
    u8 width;
    u8 columns;
    u8 count;
    s16 limit;
    u16 position;
    u16 tile;
    u8 stride;
    u8 palette;
} List;

typedef struct {
    u32 unknown_00;
    void *owner;
    u16 x;
    u16 y;
    u16 counter;
    u16 extent;
    u8 flags;
    u8 value;
    u8 field_12;
    u8 unknown_13;
} Controls;

typedef struct Cursor Cursor;
typedef void (*CursorCallback)(Cursor *);
typedef struct {
    u8 unknown_00[0x2C];
    List list;
    Controls controls;
    u8 cursor[0x14];
} Window;

typedef struct {
    u8 unknown_00[0x1490];
    Window window;
    u8 content[0x19C8 - 0x1504];
    u8 text[0x2D3A - 0x19C8];
    u8 entries[24];
    u8 count;
    u8 unknown_2D53[2];
    u8 selected;
} State;

typedef struct {
    u8 unknown_00[0x10];
    u8 *tiles;
} Graphics;
extern State *data_0200F428;
extern Graphics data_030008B0;
extern u8 data_0600C000[];
extern void func_0814186C(const void *source, void *dest, u32 control);
extern u8 ListBailCandidates(void);
extern void InitializeMenuListForWindow(void *window, const void *content, u16 first, u16 second);
extern void func_08057CDC(List *list, void *text, u8 entry, u8 row, u8 mode);
extern void func_08057E24(List *list, const u8 *entries, u8 mode);
extern void func_0802B108(List *list);
extern void InitializeMenuCursors(Window *window, u32 value, CursorCallback callback);
extern void DrawListCursor(void *object);
extern void DrawScrollArrows(Cursor *object);
extern void SetListCursorFlags(Controls *controls, u8 mask);
extern void func_0805872C(Controls *controls, u8 value);
extern u8 func_0805871C(List *list, u8 value);
extern void func_080573E8(void);

void func_08055C38(u8 position, u8 direction)
{
    List *list = &data_0200F428->window.list;
    u16 fill;
    u16 *fillSource = &fill;
    u16 row;
    u16 entry;

    *fillSource = 0;
    func_0814186C(fillSource, list->source,
                 0x01000000 | (list->width * list->columns * 2));
    data_0200F428->count = ListBailCandidates();
    InitializeMenuListForWindow(&data_0200F428->window, data_0200F428->content,
                 (data_0600C000 - data_030008B0.tiles) / 32,
                 data_0200F428->count);
    list->position = position;
    for (row = 0, entry = position;
         row < (data_0200F428->count < 3 ? data_0200F428->count : 3);
         row++, entry++) {
        func_08057CDC(list, data_0200F428->text,
                     data_0200F428->entries[entry], row, 0);
    }
    func_08057E24(list, data_0200F428->entries, 0);
    func_0802B108(list);
    if (data_0200F428->count <= 3)
        InitializeMenuCursors(&data_0200F428->window, (u32)DrawListCursor, 0);
    else
        InitializeMenuCursors(&data_0200F428->window, (u32)DrawListCursor,
                     DrawScrollArrows);
    {
        Controls *controls = &data_0200F428->window.controls;
        SetListCursorFlags(controls, 3);
        controls = &data_0200F428->window.controls;
        func_0805872C(controls, direction);
        controls = &data_0200F428->window.controls;
        data_0200F428->selected = func_0805871C(list, controls->value);
    }
    func_080573E8();
}
