#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/0802ED88.c; SHA256 c080e1079bcd49b50dd146cffa3a0511c43b6e5975efe15de049c73a41d94363; original notices retained. Local adaptation: hex dump removed from a comment. */

/* Complete [0x0802ED88, 0x0802EEF8): 368 bytes, 162 instructions, including
 * the six-word literal pool at 0x0802EEE0.
 */

/* x and y are halfwords: UpdateLawWindowBeforeBattle reads x with ldrh at 0x0802FE1C, and
 * src/0802E3E0.c and src/0802E68C.c declare the same layout, rows included. */
typedef struct {
    u16 x;
    u16 y;
    u8 unknown_04[3];
    u8 count;
    u8 tile_offset;
    u8 selected;
    u8 unknown_0A[0x49C - 0x0A];
    u16 rows[8][52];
} ListState;

typedef struct {
    u8 unknown_00[0x14];
    u16 *map;
} Background;

typedef struct ExtendedRequestNode ExtendedRequestNode;

extern ListState *gLawWindow;
extern Background gBackground3;
extern Background gBackground2;
extern const u16 data_083C4BAC[];
extern u16 GetTilemapIndex(u8 x, u8 y, u8 width);
extern ExtendedRequestNode *NextLawWindowTransfer(void);
extern void QueueDmaCopyRows16(ExtendedRequestNode *entry, u32 first, u32 second,
    u16 count, u16 field_10, u16 field_12, u16 field_14);
extern void PlaceTextTiles(u16 *tilemap, u8 column, u8 row, u8 width,
    u8 height, u8 stride, u16 tile, u8 palette);
extern void SetLawRowIcon(u32 index, u8 selected);

void ShowMarkedLawsRemoved(void)
{
    s32 i;
    s32 j;
    u16 *destination;
    u16 *item;

    for (i = 0; i < gLawWindow->count; ++i) {
        if ((gLawWindow->selected >> i) & 1) {
            destination = gLawWindow->rows[i + 4];
            for (j = 0; j < 52; ++j)
                destination[j] = data_083C4BAC[j];
            item = gLawWindow->rows[i + 4];
            destination = gBackground3.map +
                GetTilemapIndex(gLawWindow->x,
                    gLawWindow->y + 2 + i * 2, 32);
            QueueDmaCopyRows16(NextLawWindowTransfer(), (u32)item,
                (u32)destination, 26, 2, 52, 64);
            item = gLawWindow->rows[i];
            destination = gBackground2.map +
                GetTilemapIndex(gLawWindow->x + 1,
                    gLawWindow->y + 2 + i * 2, 32);
            PlaceTextTiles(item, 0, 0, 11, 1, 26,
                0x10E + i * 22, 9);
            PlaceTextTiles(item + 12, 0, 0, 11, 1, 26,
                0x10E + (i + gLawWindow->tile_offset) * 22, 9);
            QueueDmaCopyRows16(NextLawWindowTransfer(), (u32)item,
                (u32)destination, 26, 2, 52, 64);
            SetLawRowIcon(i, 0);
        }
    }
}
