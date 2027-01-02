/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080686F4.c
 * Original SHA-256: 32f5ab19f46f9e7584df7d0da66d4dec1558fe33cf88b8b48e784154222dad8a
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

// Complete [0x080686F4, 0x080687D8): 228 bytes.

typedef struct {
    u8 unknown_00[0x50];
    u8 list[0x31];
    u8 selected;
} MenuOwner080686F4;

typedef struct {
    u8 unknown_00[0x12];
    u8 stride;
} MenuControl080686F4;

typedef struct {
    u8 unknown_00[4];
    MenuOwner080686F4 *owner;
    u8 unknown_08[0x20];
    MenuControl080686F4 control;
    u8 unknown_3c[0x84];
    u16 entries[1];
} MenuContext080686F4;

extern u16 GetListRowTile(void *list, s8 row);
extern u16 GetListIndex(void *list, s8 row);
extern s16 GetLastListIndex(void *list);

void func_080686F4(MenuContext080686F4 *context)
{
    void *list = context->owner->list;
    MenuControl080686F4 *control = &context->control;
    s32 row = 0;
    u8 stride = control->stride;
    u8 *selected = &context->owner->selected;
    s32 column;
    u16 tile;
    u16 position;

    do {
        tile = GetListRowTile(list, row);
        tile += 0x1C;
        for (column = 0; column < 6; column++, tile += 2) {
            position = (row * 2 + 1) * stride + column;
            if (*selected == row) {
                context->entries[position] = tile + 0xB000;
                context->entries[position + stride] = tile + 0xB001;
            } else {
                context->entries[position] = tile + 0xC000;
                context->entries[position + stride] = tile + 0xC001;
            }
        }
        if (GetListIndex(list, row) == GetLastListIndex(list))
            break;
    } while (++row < 4);
}
