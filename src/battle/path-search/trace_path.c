/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08148A0C.c
 * Original SHA-256: 525433e8968e58887d6f1ca22b3e82594db36760b5388bb53c4cee1819188199
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;

struct Cell08148A0C {
    u8 value : 7;
    u8 unknown_0_7 : 1;
    u8 unknown_1;
    u8 direction : 7;
    u8 valid : 1;
    u8 unknown_3;
    u8 unknown_4;
    u8 unknown_5;
    u8 unknown_6;
} __attribute__((packed));

struct Path08148A0C {
    u8 x;
    u8 y;
    u8 value;
    u8 wide;
};

struct Delta08148A0C {
    s8 x;
    s8 y;
    s8 unknown_2;
    s8 unknown_3;
};

extern const struct Delta08148A0C gPathDirections[];

int TracePath(struct Cell08148A0C *grid, struct Path08148A0C *output,
                  u8 start_x, u8 start_y)
{
    int wide = 0;
    int x = start_x;
    int y = start_y;
    int count = 1;
    for (;;) {
        struct Cell08148A0C *cell = &grid[(s16)y * 16 + (s16)x];
        int direction;
        if (!cell->valid)
            return -1;
        if (cell->unknown_1 & 0x40) {
            count--;
            break;
        }
        if (output) {
            output->x = x;
            output->y = y;
            output->value = cell->value;
            output->wide = wide;
            output--;
        }
        direction = cell->direction;
        if (direction == 15)
            break;
        direction++;
        wide = cell->unknown_5 >> 7;
        x -= gPathDirections[direction].x << wide;
        y -= gPathDirections[direction].y << wide;
        count++;
    }
    return count;
}
