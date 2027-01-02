#ifndef FFTA_LAWS_LAW_WINDOW_H
#define FFTA_LAWS_LAW_WINDOW_H

#include "game/state.h"

typedef signed char s8;
typedef short s16;
typedef int s32;

typedef struct LawWindowSprite {
    const void *image;
    s16 x;
    s16 y;
} LawWindowSprite;

typedef struct LawRowIcon {
    s16 x;
    s16 y;
    const void *image;      /* 0: none */
} LawRowIcon;

/* The window with the columns Forbidden and Recommend, before and in a battle.
 * Positions are in tiles, 8 pixels. */
typedef struct LawWindow {
    u16 x;
    u16 y;
    u8 state;
    u8 next_state;          /* after the window changed its width */
    u8 card_count;          /* gGame.law_cards in use */
    u8 law_count;
    u8 rows;
    u8 marked_rows;         /* bit per row: a card would remove this law */
    u8 added_name_visible;
    u8 width_step;
    s16 row;
    u8 card_list_open;
    u8 column;              /* 0 Forbidden, 1 Recommend */
    u8 text[0x290];
    void *allocation;
    u8 transfers[16][0x1C]; /* DMA requests, used in turn */
    u8 next_transfer;
    u8 rows_to_slide;
    u8 slide_row;
    u8 cards_usable;
    s16 added_name_x;
    s16 added_name_y;
    const void *name_middle;
    const void *name_right;
    s16 name_bounce;
    u8 unknown_476[2];
    const void *name_left;
    LawRowIcon row_icons[4];
    u16 row_tiles[8][2 * 26];
    u16 blank_row_tiles[2 * 26];
    u8 help_text[0xA04];
    LawWindowSprite cursor;
    s16 cursor_frame;
    s16 cursor_offset_y;
    u8 unknown_1254;
    u8 unknown_1255;
    s16 cursor_timer;
} LawWindow;

#define LAW_WINDOW_OFFSET(field) ((u32)&((LawWindow *)0)->field)
typedef char LawWindowTransfersCheck[LAW_WINDOW_OFFSET(transfers) == 0x2A4 ? 1 : -1];
typedef char LawWindowIconsCheck[LAW_WINDOW_OFFSET(row_icons) == 0x47C ? 1 : -1];
typedef char LawWindowTilesCheck[LAW_WINDOW_OFFSET(blank_row_tiles) == 0x7DC ? 1 : -1];
typedef char LawWindowCursorCheck[LAW_WINDOW_OFFSET(cursor) == 0x1248 ? 1 : -1];
typedef char LawWindowSizeCheck[sizeof(LawWindow) == 4696 ? 1 : -1];

extern LawWindow *gLawWindow;

#endif
