#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/08024AD8.c; SHA256 5bc1b950625ddc55d6c3b62bbe570221f6de2e24374d850e09d37d0fb8b7b35c; original notices retained. Local adaptation: hex dump removed from a comment. */

/* A tile position; the previous one is saved as a whole (0x0802514E-0x08025154). */
typedef struct {
    u16 column;
    u16 unknown_02;
    u16 row;
    u16 unknown_06;
} TilePosition08024AD8;

/* The record func_08024758 (src/08024758.c) initialises: right and bottom
 * are left + width and top + height, one past the last tile. */
typedef struct {
    u8 unknown_00[0x0A];
    u8 moved;
    u8 unknown_0B;
    TilePosition08024AD8 current;
    TilePosition08024AD8 previous;
    u8 left;
    u8 top;
    u8 right;
    u8 bottom;
} TileCursor08024AD8;

/* The filtered key state at 0x0200F3A4 (filtered_held and filtered_pressed
 * of the state src/08022C64.c fills). */
typedef struct {
    u16 held;
    u16 pressed;
} FilteredInput08024AD8;

/* The raw key state; src/08022C64.c copies its held and pressed words. */
typedef struct {
    u16 held;
    u16 unknown_02;
    u16 pressed;
} InputState08024AD8;

extern u8 g_state_02000000[];
extern FilteredInput08024AD8 data_0200F3A4;
extern InputState08024AD8 data_03000000;
extern u8 func_0801CC7C(u8 column, u8 row);
extern u8 func_0801CD08(u8 column, u8 row);
extern void func_08141540(u32 sound);

/* Whether the cursor may stop on a tile: the tile exists and its flags do
 * not have bit 3 set.  The ROM has 22 inlined copies for the 24 calls and
 * no out-of-line copy; each copy forms its 0 or 1 after both tests and only
 * then compares it (for example 0x08024B4C-0x08024B5A).  It returns u8 like
 * valid_position in src/0812EA44.c, whose ROM forms its 0 or 1 the same
 * way (0x0812EA9A-0x0812EAA0), and it takes the cursor's u16 coordinates. */
static inline u8 tile_is_open(u16 column, u16 row)
{
    if (!func_0801CC7C(column, row))
        return 0;
    if (func_0801CD08(column, row) & 8)
        return 0;
    return 1;
}

/* Moves the map cursor one tile on a d-pad press.  A move that runs into a
 * closed tile tries the two diagonals beside it; when the map is viewed
 * rotated (bit 0 of 0x02002FC0) the keys are turned a quarter.
 * The first range test of a move towards the right or bottom edge puts the
 * bound first (cmp r0, sl at 0x08024BE4; cmp r0, sb at 0x08024CC2); every
 * other range test puts the coordinate first (0x08024B1A, 0x08024B64).
 * The keys are read through a pointer to 0x0200F3A4, as the next function,
 * src/08025174.c, reads them; the ROM loads that address afresh for each
 * group of key tests (0x08024B0A, 0x08024CB0, 0x08024E1C, 0x08024FC2).
 *
 * Complete target [0x08024AD8, 0x08025174): 1692 bytes, 786 instructions,
 * literal words 0x02000000, 0x0200F3A4 and 0x03000000.
 */
void func_08024AD8(TileCursor08024AD8 *cursor)
{
    FilteredInput08024AD8 *input = &data_0200F3A4;
    u16 x = cursor->current.column;
    u16 y = cursor->current.row;

    cursor->moved = 0;
    if (!(g_state_02000000[0x2FC0] & 1)) {
        if (input->pressed & 0x20) {
            if (x > cursor->left) {
                if (tile_is_open(x - 1, y)) {
                    x--;
                } else if (y < cursor->bottom - 1 && tile_is_open(x - 1, y + 1)) {
                    x--;
                    y++;
                } else if (y > cursor->top && tile_is_open(x - 1, y - 1)) {
                    x--;
                    y--;
                }
            }
        } else if (input->pressed & 0x10) {
            if (cursor->right - 1 > x) {
                if (tile_is_open(x + 1, y)) {
                    x++;
                } else if (y < cursor->bottom - 1 && tile_is_open(x + 1, y + 1)) {
                    x++;
                    y++;
                } else if (y > cursor->top && tile_is_open(x + 1, y - 1)) {
                    x++;
                    y--;
                }
            }
        }
        if (input->pressed & 0x80) {
            if (cursor->bottom - 1 > y) {
                if (tile_is_open(x, y + 1)) {
                    y++;
                } else if (x < cursor->right - 1 && tile_is_open(x + 1, y + 1)) {
                    x++;
                    y++;
                } else if (x > cursor->left && tile_is_open(x - 1, y + 1)) {
                    x--;
                    y++;
                }
            }
        } else if (input->pressed & 0x40) {
            if (y > cursor->top) {
                if (tile_is_open(x, y - 1)) {
                    y--;
                } else if (x < cursor->right - 1 && tile_is_open(x + 1, y - 1)) {
                    x++;
                    y--;
                } else if (x > cursor->left && tile_is_open(x - 1, y - 1)) {
                    x--;
                    y--;
                }
            }
        }
    } else {
        /* The rotated view: up and down move along x, left and right
         * along y. */
        if (input->pressed & 0x40) {
            if (x > cursor->left) {
                if (tile_is_open(x - 1, y)) {
                    x--;
                } else if (y < cursor->bottom - 1 && tile_is_open(x - 1, y + 1)) {
                    x--;
                    y++;
                } else if (y > cursor->top && tile_is_open(x - 1, y - 1)) {
                    x--;
                    y--;
                }
            }
        } else if (input->pressed & 0x80) {
            if (cursor->right - 1 > x) {
                if (tile_is_open(x + 1, y)) {
                    x++;
                } else if (y < cursor->bottom - 1 && tile_is_open(x + 1, y + 1)) {
                    x++;
                    y++;
                } else if (y > cursor->top && tile_is_open(x + 1, y - 1)) {
                    x++;
                    y--;
                }
            }
        }
        if (input->pressed & 0x20) {
            if (cursor->bottom - 1 > y) {
                if (tile_is_open(x, y + 1)) {
                    y++;
                } else if (x < cursor->right - 1 && tile_is_open(x + 1, y + 1)) {
                    x++;
                    y++;
                } else if (x > cursor->left && tile_is_open(x - 1, y + 1)) {
                    x--;
                    y++;
                }
            }
        } else if (input->pressed & 0x10) {
            if (y > cursor->top) {
                if (tile_is_open(x, y - 1)) {
                    y--;
                } else if (x < cursor->right - 1 && tile_is_open(x + 1, y - 1)) {
                    x++;
                    y--;
                } else if (x > cursor->left && tile_is_open(x - 1, y - 1)) {
                    x--;
                    y--;
                }
            }
        }
    }
    if (data_03000000.pressed)
        data_03000000.pressed = 0;
    if (cursor->current.column != x || cursor->current.row != y) {
        func_08141540(0x6C);
        cursor->moved = 1;
    }
    cursor->previous = cursor->current;
    cursor->current.column = x;
    cursor->current.row = y;
}
