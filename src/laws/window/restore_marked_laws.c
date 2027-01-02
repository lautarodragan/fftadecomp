/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0802EEF8.c
 * Original SHA-256: 0b260949c063bddcd3eae1ff69757524f9eeed2b862dd42fcca9df543afa74c1
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 x;
    u8 unknown_01;
    u8 y;
    u8 unknown_03[4];
    u8 count;
    u8 tile_offset;
    u8 selected;
} ListState;

typedef struct {
    u8 unknown_00[0x14];
    u16 *map;
} Background;

typedef struct ExtendedRequestNode ExtendedRequestNode;

extern ListState *gLawWindow;
extern Background gBackground3;
extern Background gBackground2;
extern const u8 data_083C4B44[];
extern u16 GetTilemapIndex(u8 x, u8 y, u8 width);
extern ExtendedRequestNode *NextLawWindowTransfer(void);
extern void QueueDmaCopyRows16(ExtendedRequestNode *entry, u32 first, u32 second,
    u16 count, u16 field_10, u16 field_12, u16 field_14);
extern void PlaceTextTiles(u16 *tilemap, u8 column, u8 row, u8 width,
    u8 height, u8 stride, u16 tile, u8 palette);
extern void SetLawRowIcon(u32 index, u8 selected);

/* Complete 328-byte selected-list rendering update. */
void RestoreMarkedLaws(void)
{
    s32 i;
    u16 *destination;
    u16 *item;

    for (i = 0; i < gLawWindow->count; ++i) {
        if ((gLawWindow->selected >> i) & 1) {
            item = (u16 *)data_083C4B44;
            destination = gBackground3.map +
                GetTilemapIndex(gLawWindow->x,
                    gLawWindow->y + 2 + i * 2, 32);
            QueueDmaCopyRows16(NextLawWindowTransfer(), (u32)item,
                (u32)destination, 12, 2, 52, 64);
            item = (u16 *)((u8 *)gLawWindow + 0x49C + i * 0x68);
            destination = gBackground2.map +
                GetTilemapIndex(gLawWindow->x + 1,
                    gLawWindow->y + 2 + i * 2, 32);
            PlaceTextTiles(item, 0, 0, 11, 1, 26,
                0x10E + i * 22, 7);
            PlaceTextTiles(item + 12, 0, 0, 11, 1, 26,
                0x10E + (i + gLawWindow->tile_offset) * 22, 8);
            QueueDmaCopyRows16(NextLawWindowTransfer(), (u32)item,
                (u32)destination, 12, 2, 52, 64);
            SetLawRowIcon(i, 1);
        }
    }
}
