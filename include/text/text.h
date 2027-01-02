#ifndef FFTA_TEXT_TEXT_H
#define FFTA_TEXT_TEXT_H

#include "ffta/types.h"

/* The game's texts, see docs/text.md.
 *
 * Expanded form, which everything except LoadText uses: a glyph is two bytes, 0x80 |
 * high byte and low byte of its number; '@' and a letter is a code; 0 ends the text.
 * Names may also be stored as a byte 1 and then one byte, number + 1, for each glyph. */

#define TEXT_CODE '@'
#define TEXT_SHORT_GLYPHS 1         /* first byte of a name with one byte for each glyph */
#define TEXT_GLYPH_FLAG 0x80

enum TextCode {
    /* no parameter */
    TEXT_NEW_LINE = 'n',
    TEXT_SPACE = 's',               /* 6 pixels */
    TEXT_CLEAR = 'c',               /* new page */
    TEXT_WAIT = 'p',                /* for a button, with the arrow */
    TEXT_WAIT_LAST = 'a',           /* the same without the arrow */
    TEXT_UNUSED_B = 'b',
    TEXT_WAIT_FOR_CALLER = 'w',     /* until ContinueDialog */
    TEXT_AUTO = 'k',                /* go on without a button after this */
    TEXT_FAST = 'x',                /* the rest at once */
    TEXT_SLOW = 'u',                /* normal speed again */
    TEXT_ALIGN_RIGHT = 'y',
    /* one byte */
    TEXT_COLOR = 'l',               /* 0: normal, 1 to 4 */
    TEXT_VARIABLE = '%',            /* see WriteTextVariable */
    TEXT_CHARACTER_NAME = 'r',
    TEXT_ICON = 'g',
    TEXT_PAUSE = 't',               /* frames */
    TEXT_MOVE_LEFT = '<',           /* pixels */
    TEXT_MOVE_RIGHT = '>',
    TEXT_SOUND = '!',               /* sound 147 + n, 0: none */
    /* two bytes, ignored */
    TEXT_FORMAT_F = 'f',
    /* a byte and two texts: the two answers */
    TEXT_CHOICE = 'S',
};

enum TextColor {
    TEXT_COLOR_NORMAL = 0,
    TEXT_COLOR_ON_LIGHT = 5,        /* speech bubbles, notices */
};

#define TEXT_VARIABLE_BYTES 0x2C    /* room that the drawing functions give a variable */
#define TEXT_SPACE_WIDTH 6
#define TEXT_FIXED_WIDTH 16         /* of a glyph and of a space in fixed-width mode */
#define TEXT_TILE_BYTES 32
#define TEXT_LINE_BYTES(width) ((width) * 2 * TEXT_TILE_BYTES)  /* width in tiles */

/* Position and work area for drawing glyphs into tiles. Lines are 16 pixels high: two
 * rows of tiles, stored column by column. */
typedef struct TextPen {
    u8 *tiles;              /* 0x00: start of the line, or of the block */
    u8 *destination;        /* 0x04: the column that holds the pen */
    u16 x;                  /* 0x08: pixels */
    u8 color;               /* 0x0A: added to the pixels; 3 for every colour except 0 */
    s8 offset_y;            /* 0x0B: pixels, for the speech bubbles */
    u8 line_width;          /* 0x0C: tiles */
    u8 line;
    u8 unknown_0e[2];
    u32 columns[16][8];     /* 0x010: the tiles under the pen, 8 columns of 16 rows */
    u32 glyph[32];          /* 0x210: one 16x16 glyph, two columns of 16 rows */
} TextPen;

/* A background, as far as texts need it. gBackground2 has the windows and texts of most menus. */
typedef struct TextLayer {
    u8 unknown_00[0x10];
    u8 *tiles;
    u16 *tilemap;
} TextLayer;

extern TextLayer gBackground2;
extern TextLayer gBackground3;

typedef char TextPenSizeCheck[sizeof(TextPen) == 0x290 ? 1 : -1];

/* A text table: 16-bit offsets, then the entries. An entry is a halfword with these
 * bits and the text. */
#define TEXT_ENTRY_COMPACT 1        /* one byte for a code, see ExpandCompactText */
#define TEXT_ENTRY_COMPRESSED 2     /* DecompressLz */
#define TEXT_ENTRY_LINES(header) (((header) & 0xF0) >> 4)

extern u16 LoadText(void *destination, const u8 *table, void *workspace, u16 entry, u8 *unused,
                    u8 *lines);

/* Writing texts. All return the number of bytes, without the 0 at the end. */
extern u16 CopyText(u8 *destination, const u8 *source);
extern u16 WriteNumber(u8 *destination, u32 number);
extern u16 WriteTextColor(u8 *destination, u8 color);
extern u16 WriteTextSpace(u8 *destination, s8 pixels);
extern u16 WriteCharacterName(u8 *destination, u8 character);
extern u8 WriteTextVariable(u8 *destination, u8 code);

/* Measuring, in pixels. */
extern u16 MeasureTextWidth(const u8 *text);
extern u16 MeasureTextBlockWidth(const u8 *text, u8 round_to_tiles);

/* Drawing. */
extern void PlaceTextPen(TextPen *pen, void *tiles);
extern void PlaceTextPenWithOffset(TextPen *pen, void *tiles, u8 line_width, u8 offset_y);
extern void MoveTextPen(TextPen *pen, s16 pixels);
extern void SetTextPenColor(TextPen *pen, u8 color);
extern void DrawGlyph(TextPen *pen, s32 glyph);
extern u16 DrawTextLine(TextPen *pen, void *tiles, const u8 *text, u8 color, u8 place_pen);
extern u16 DrawTextCentered(TextPen *pen, void *tiles, const u8 *text, u8 color, u8 width);
extern void DrawTextBlock(TextPen *pen, u8 *tiles, const u8 *text, u8 width, u8 x, u8 y,
                          u8 fixed_width, TextLayer *layer, u16 window_flags);
extern void DrawText(TextPen *pen, u8 *tiles, const u8 *text, u8 width, u8 x, u8 y,
                     u8 fixed_width);
extern void DrawTextIcon(u8 icon, TextPen *pen, void *layer, u8 width, u8 x, u8 y, u16 tile,
                         u16 window_flags);
extern void ClearTextTiles(void *tiles, u16 count);
extern void PlaceTextTiles(u16 *tilemap, u8 x, u8 y, u8 width, u8 lines, u8 stride, u16 tile,
                           u8 palette);

#endif
