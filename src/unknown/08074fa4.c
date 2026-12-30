#include "ffta/unsigned_types.h"
extern const u8 UnitMenuLabels[];
extern u8 *SceneDisplayRoot;
extern u32 QueryUnitMenuField(const void *,u32);
extern u16 *GetWindowCell(u32,u32,u32,u32);
extern void DrawWindowTileRun(u32,u16 *,u32,u32,u32);
extern void DrawUnitMenuLabel(u8 *,u8 *,const u8 *,u32,u32);

void RefreshUnitQueryLabelStyle(u8 *incoming) __asm__("CoreScene34_00074FA4");
void RefreshUnitQueryLabelStyle(u8 *incoming)
{
    u8 *unit = incoming;
    const u8 *label_root = UnitMenuLabels;
    const u8 *label;
    u32 flags;
    u32 mask;
    label = *(const u8 **)(label_root + 212);
    flags = *(u16 *)(unit + 40);
    mask = 28;
    __asm__("" : "+r"(flags), "+r"(mask));
    if (!(mask & flags) && (unit[4] == 1 ||
        (u8)QueryUnitMenuField(unit,94) != 0 ||
        (u8)QueryUnitMenuField(unit,10) != 0 ||
        (u8)QueryUnitMenuField(unit,9) != 0 ||
        (u8)QueryUnitMenuField(unit,4) != 0 ||
        (u8)QueryUnitMenuField(unit,12) != 0 ||
        (u8)QueryUnitMenuField(unit,6) != 0)) {
        u16 *cell;
        register u32 tile_word __asm__("r2");
        register u32 stored_tile __asm__("r1");
        u16 *row;
        u32 tile_id;
        u8 *font;
        u32 font_offset;
        u8 *tile_destination;
        cell = GetWindowCell(4,1,0,9);
        tile_word = 0xD00C;
        __asm__("" : "+r"(tile_word));
        stored_tile = tile_word;
        *cell = (u16)stored_tile;
        row = GetWindowCell(4,1,1,8);
        tile_id = 489;
        DrawWindowTileRun(4,row,tile_id,10,0xC000);
        font = SceneDisplayRoot;
        font_offset = 0x68C;
        font += font_offset;
        tile_destination = (u8 *)0x0600BD20;
        DrawUnitMenuLabel(font,tile_destination,label,0,1);
        return;
    } else {
        u16 *cell;
        register u32 tile_word __asm__("r2");
        register u32 stored_tile __asm__("r1");
        u16 *row;
        u32 tile_id;
        u8 *font;
        u32 font_offset;
        u8 *tile_destination;
        cell = GetWindowCell(4,1,0,9);
        tile_word = 0xD00C;
        __asm__("" : "+r"(tile_word));
        stored_tile = tile_word;
        *cell = (u16)stored_tile;
        row = GetWindowCell(4,1,1,8);
        tile_id = 489;
        DrawWindowTileRun(4,row,tile_id,10,0xC000);
        font = SceneDisplayRoot;
        font_offset = 0x68C;
        font += font_offset;
        tile_destination = (u8 *)0x0600BD20;
        DrawUnitMenuLabel(font,tile_destination,label,1,1);
    }
}
