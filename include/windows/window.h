#ifndef FFTA_WINDOWS_WINDOW_H
#define FFTA_WINDOWS_WINDOW_H

#include "ffta/types.h"
#include "engine/keys.h"

/* Windows, lists and their cursors. Positions and sizes are in tiles unless a comment
 * says pixels. See docs/text.md. */

/* Style of a window and which sides it has. The outer size for a text comes from
 * GetWindowWidthForText and GetWindowHeightForText. */
enum WindowFlag {
    WINDOW_NO_SIDE_MARGINS = 0x0002,
    WINDOW_NO_ROW_MARGINS = 0x0004,
    WINDOW_BUBBLE_LEFT = 0x0010,        /* the pointed end is at the left */
    WINDOW_BUBBLE = 0x0020,             /* speech bubble, 8 rows */
    WINDOW_LEFT_CORNERS = 0x0040,
    WINDOW_RIGHT_CORNERS = 0x0080,
    WINDOW_SCROLL_BAR = 0x0100,
    WINDOW_JOINED_ABOVE = 0x0200,       /* other tiles in the first row */
    WINDOW_CAPTION = 0x0400,            /* rounded corners only */
    WINDOW_NOTICE = 0x0800,             /* questions, messages and help */
    WINDOW_INVISIBLE = 0x1000,
};

enum WindowState {
    WINDOW_SILENT = 1,                  /* no sound when it opens */
    WINDOW_LABELED = 2,
    WINDOW_OPEN = 4,
    WINDOW_SAVED_FULL_ROWS = 8,
};

/* How it opens and closes: OpenWindow and CloseWindow. */
enum WindowMotion {
    WINDOW_GROW_BOTH_WAYS = 1,          /* in both directions, from the middle */
    WINDOW_GROW_LEFT = 2,               /* from the right edge */
    WINDOW_AT_ONCE = 0x10,
    WINDOW_SLOWLY = 0x80,               /* 8 steps, not 4 */
};

typedef struct Window {
    u16 *tilemap;           /* 0x00: border */
    u16 *inner_tilemap;     /* 0x04: inside, 0: none */
    u16 *saved_tilemap;     /* 0x08: what was behind, see SaveWindowBackground */
    u16 *saved_inner_tilemap;
    u8 x;                   /* 0x10 */
    u8 y;
    u8 width;
    u8 height;
    u16 flags;              /* 0x14: enum WindowFlag */
    u8 stride;              /* 0x16: of the tilemap, 32 */
    u8 palette;
    u16 border_tile;        /* 0x18 */
    u16 inner_tile;
    u8 state;               /* 0x1C: enum WindowState */
    u8 first_label;         /* 0x1D: on the border, 0: none. 0x80: at the other side */
    u8 second_label;
    u8 motion;              /* 0x1F: enum WindowMotion */
    s16 drawn_width;        /* 0x20 */
    s16 drawn_height;
    s16 target_width;
    s16 target_height;
    s16 width_step;
    s16 height_step;
} Window;

/* A list with more rows than fit. It has a tilemap of its own with all rows, and copies
 * the visible ones to the screen. A row is two tiles high. */
enum ListFlag {
    LIST_COLOR_LOCKED = 1,              /* SetListRowPalette does nothing */
    LIST_LEFT_ICON = 2,                 /* the first 16 pixels keep their palette */
    LIST_RIGHT_ICON = 4,                /* the last 16 pixels have palette 13 */
};

typedef struct List {
    u8 (*get_row_palette)(void *context, u16 row);  /* 0x00: 0: none */
    void *context;
    u16 *screen;            /* 0x08: tilemap of the background, first visible row */
    u16 *tilemap;           /* 0x0C: all rows */
    u16 flags;              /* 0x10: enum ListFlag */
    u8 width;
    u8 x;                   /* 0x13 */
    u8 y;
    u8 inner_width;         /* 0x15: and width of the own tilemap */
    u8 visible_rows;        /* 0x16 */
    u8 stored_rows;         /* 0x17: rows in the own tilemap; longer lists reuse them */
    s16 row_count;          /* 0x18 */
    u16 top_row;            /* 0x1A */
    u16 tile;               /* 0x1C: of the first row */
    u8 stride;
    u8 palette;             /* 0x1F */
} List;

/* The hand next to the chosen row, and the arrows above and below a list. Positions are
 * pixels, counted from the window. */
enum ListCursorFlag {
    LIST_CURSOR_DRAWN = 1,
    LIST_CURSOR_ANIMATED = 2,
    LIST_CURSOR_MARK = 4,               /* a blinking mark, for the arrows: up */
    LIST_CURSOR_RIGHT = 8,              /* at the right side, for the arrows: down */
    LIST_ARROWS_STILL = 0x40,
};

typedef struct ListCursor {
    void (*draw)(struct ListCursor *cursor);
    void *data;             /* 0x04: the Window; for the arrows the List */
    u16 x;                  /* 0x08 */
    u16 y;
    u16 timer;              /* 0x0C */
    u16 row_y;              /* 0x0E: 16 for each row */
    u8 flags;               /* 0x10: enum ListCursorFlag */
    u8 row;                 /* 0x11: for the arrows: one pixel up or down */
    u8 phase;
    u8 unknown_13;
} ListCursor;

/* What most menus consist of. */
typedef struct Menu {
    Window window;          /* 0x00 */
    List list;              /* 0x2C */
    ListCursor cursor;      /* 0x4C */
    ListCursor arrows;      /* 0x60 */
} Menu;

/* A cursor without a list. */
typedef struct CursorSprite {
    const void *image;
    s16 x;
    s16 y;
    s16 offset_x;
    s16 offset_y;
    u8 tile;
    u8 palette;
} CursorSprite;

typedef struct Rectangle {
    u8 x;
    u8 y;
    u8 width;
    u8 height;
} Rectangle;

typedef char WindowSizeCheck[sizeof(Window) == 0x2C ? 1 : -1];
typedef char ListSizeCheck[sizeof(List) == 0x20 ? 1 : -1];
typedef char ListCursorSizeCheck[sizeof(ListCursor) == 0x14 ? 1 : -1];
typedef char MenuSizeCheck[sizeof(Menu) == 0x74 ? 1 : -1];

/* Window. UpdateWindow runs in VBlank: pass it to StartVBlankJob after OpenWindow
 * and after CloseWindow. */
extern void InitializeWindow(Window *window, u16 *tilemap, u16 *inner_tilemap, u8 x, u8 y,
                             u8 width, u8 height, u16 flags, u8 stride, u16 border_tile,
                             u16 inner_tile, u8 palette);
extern void InitializeWindowOnDefaultLayers(Window *window, u8 x, u8 y, u8 width, u8 height,
                                            u16 flags, u16 border_tile, u16 inner_tile,
                                            u8 palette);
extern void OpenWindow(Window *window, u8 motion);
extern void CloseWindow(Window *window, u32 motion);
extern u32 UpdateWindow(Window *window);
extern void EraseWindow(Window *window);
extern void SaveWindowBackground(Window *window, u16 *buffer);
extern u32 GetWindowWidthForText(u8 width, u16 flags);
extern u8 GetWindowHeightForText(u8 lines, u16 flags);
extern u16 CountWindowTextTiles(u8 width, u8 height, u16 flags);
extern void SetWindowLabels(Window *window, u8 first, u8 second);
extern void LoadWindowLabel(Window *window, u8 *buffer, u8 first);

/* List */
extern u8 CanScrollList(const List *list, u32 key);
extern s32 StepList(List *list, u32 key);
extern void DrawList(List *list, u16 line);
extern u32 CountVisibleListRows(const List *list);

/* Tilemaps */
extern u16 GetTilemapIndex(u8 x, u8 y, u8 stride);
extern void ClearTilemapRectangle(u16 *tilemap, u8 width, u8 height, u16 unused, u8 stride);
extern void CopyTilemapRectangle(u16 *destination, u8 destination_stride, const u16 *source,
                                 Rectangle area, u8 source_stride);

#endif
