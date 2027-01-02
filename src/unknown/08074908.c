#include "ffta/unsigned_types.h"
typedef signed int s32;

typedef struct {
    u8 unknown_00[14];
    u16 first_tile;
    u8 unknown_10[8];
    u16 *first_plane;
    u16 *second_plane;
    u8 unknown_20[8];
    u8 stride;
    u8 height;
    u8 unknown_2a[0x4C - 0x2A];
} TileRenderer;
struct ItemTextRow { u16 name; u8 other[30]; };
typedef struct {
    u8 unknown_0000[0xBF5];
    u8 ready;
} State;
typedef struct {
    u8 unknown_00[42];
    u16 items[5];
} ItemRecord;

extern u8 data_02003CB0[];
extern State *gEquipmentMenuOwner;
extern TileRenderer gEquipmentDisplay[];
extern const struct ItemTextRow gItemTextRows[];
extern const u8 *const gItemNames[];
extern void ClearPreviewArea(u16 *destination, u8 width, u8 height,
    u16 flags, u8 stride, u16 tile, u8 palette);
extern void FillPreviewArea(u16 *destination, u8 width, u8 height,
    u16 flags, u8 stride, u16 tile, u8 palette);
extern u16 *ResolvePreviewTilemap(u32 index, u32 plane, s32 x, s32 y);
extern u32 DecodePreviewResource(u8 *buffer, u16 tile, u8 variant);
extern void TransferPreviewResource(u16 value, u16 *destination, u32 count, u16 step);
extern u32 ReadItemPreviewVariant(u16 item);
extern void DecodeItemPreview(void *buffer, u16 item);
extern void CopyItemPreview(const void *source, void *destination, u32 control);
extern void DrawPreviewTiles(u32 index, u16 tile, u16 attributes,
    u8 x, u8 y, u8 width, u8 height);
extern void DrawPreviewName(void *destination, const u8 *text, u16 count, u32 mode);

void CoreScene34_00074908(const ItemRecord *record)
{
    u8 *buffer = data_02003CB0;
    s32 i;

    gEquipmentMenuOwner->ready = 2;
    ClearPreviewArea(gEquipmentDisplay[4].second_plane,
        gEquipmentDisplay[4].stride, gEquipmentDisplay[4].height,
        0xC0, gEquipmentDisplay[4].stride, 5, 12);
    FillPreviewArea(gEquipmentDisplay[4].first_plane, 14, 13, 0xC0, 14, 1, 12);
    TransferPreviewResource(0xC03E, ResolvePreviewTilemap(4, 1, 1, 1),
        DecodePreviewResource(buffer, 0x3E, 28), 1);

    for (i = 0; i <= 4; i++) {
        u32 item = record->items[i];
        u16 name_id = gItemTextRows[item].name;
        const u8 *data = (u8 *)0x0600B4E0 + i * 832;

        DrawPreviewTiles(4, i * 26 + 0x1A7, (ReadItemPreviewVariant(item) << 12) + 0xD000,
            1, i * 2 + 2, 2, 2);
        DecodeItemPreview(buffer, item);
        CopyItemPreview(buffer, (void *)data, 64);
        data = gItemNames[name_id];
        DrawPreviewName((u8 *)0x0600B560 + i * 832, data, 13, 0);
    }
}
