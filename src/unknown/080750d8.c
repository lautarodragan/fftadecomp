#include "ffta/unsigned_types.h"
extern const u8 UnitMenuLabels[];
extern u8 *SceneDisplayRoot;
extern u16 *GetWindowCell(u32,u32,u32,u32);
extern void DrawWindowTileRun(u32,u16 *,u32,u32,u32);
extern void DrawUnitMenuLabel(u8 *,u8 *,const u8 *,u32,u32);

void RefreshUnitByte6LabelStyle(u8 *unit) __asm__("CoreScene34_000750D8");
void RefreshUnitByte6LabelStyle(u8 *unit)
{
    const u8 *label_root = UnitMenuLabels;
    const u8 *label;
    label = *(const u8 **)(label_root + 204);
    if (unit[6] <= 5) {
        u16 *cell;
        register u32 tile_word __asm__("r2");
        register u32 stored_tile __asm__("r1");
        u16 *row;
        u32 tile_id;
        u8 *font;
        u32 font_offset;
        u8 *tile_destination;
        cell = GetWindowCell(4,1,0,7);
        tile_word = 0xD00C;
        __asm__("" : "+r"(tile_word));
        stored_tile = tile_word;
        *cell = (u16)stored_tile;
        row = GetWindowCell(4,1,1,6);
        tile_id = 467;
        DrawWindowTileRun(4,row,tile_id,10,0xC000);
        font = SceneDisplayRoot;
        font_offset = 0x68C;
        font += font_offset;
        tile_destination = (u8 *)0x0600BA60;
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
        cell = GetWindowCell(4,1,0,7);
        tile_word = 0xD00C;
        __asm__("" : "+r"(tile_word));
        stored_tile = tile_word;
        *cell = (u16)stored_tile;
        row = GetWindowCell(4,1,1,6);
        tile_id = 467;
        DrawWindowTileRun(4,row,tile_id,10,0xC000);
        font = SceneDisplayRoot;
        font_offset = 0x68C;
        font += font_offset;
        tile_destination = (u8 *)0x0600BA60;
        DrawUnitMenuLabel(font,tile_destination,label,1,1);
    }
}
