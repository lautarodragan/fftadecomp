#include "ffta/unsigned_types.h"
extern const u8 *const UnitMenuLabels[];
extern u8 *SceneDisplayRoot;
extern u32 QueryUnitMenuField(const void *,u32);
extern u16 *GetWindowCell(u32,u32,u32,u32);
extern void DrawWindowTileRun(u32,u16 *,u32,u32,u32);
extern void DrawUnitMenuLabel(u8 *,u8 *,const u8 *,u32,u32);

#define DRAW_LABEL(label, style) do {                  \
    u16 *row;                                          \
    u32 tile;                                          \
    u8 *font;                                          \
    u8 *destination;                                   \
                                                       \
    *GetWindowCell(4,1,0,9) = 0xD00C;                  \
    row = GetWindowCell(4,1,1,8);                      \
    tile = 489;                                        \
    DrawWindowTileRun(4,row,tile,10,0xC000);           \
    font = SceneDisplayRoot+0x68C;                     \
    destination = (u8 *)0x0600BD20;                    \
    DrawUnitMenuLabel(font,destination,label,style,1); \
} while (0)

void RefreshUnitQueryLabelStyle(u8 *unit) __asm__("CoreScene34_00074FA4");
void RefreshUnitQueryLabelStyle(u8 *unit)
{
    const u8 *label = UnitMenuLabels[53];

    if (!(*(u16 *)(unit + 40) & 28) && (unit[4] == 1 ||
        (u8)QueryUnitMenuField(unit,94) != 0 ||
        (u8)QueryUnitMenuField(unit,10) != 0 ||
        (u8)QueryUnitMenuField(unit,9) != 0 ||
        (u8)QueryUnitMenuField(unit,4) != 0 ||
        (u8)QueryUnitMenuField(unit,12) != 0 ||
        (u8)QueryUnitMenuField(unit,6) != 0))
        DRAW_LABEL(label, 0);
    else
        DRAW_LABEL(label, 1);
}
