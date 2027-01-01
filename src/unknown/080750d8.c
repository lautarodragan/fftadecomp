#include "ffta/unsigned_types.h"
extern const u8 *const UnitMenuLabels[];
extern u8 *SceneDisplayRoot;
extern u16 *GetWindowCell(u32,u32,u32,u32);
extern void DrawWindowTileRun(u32,u16 *,u32,u32,u32);
extern void DrawUnitMenuLabel(u8 *,u8 *,const u8 *,u32,u32);

#define DRAW_LABEL(label, style) do {                  \
    u16 *row;                                          \
    u32 tile;                                          \
    u8 *font;                                          \
    u8 *destination;                                   \
                                                       \
    *GetWindowCell(4,1,0,7) = 0xD00C;                  \
    row = GetWindowCell(4,1,1,6);                      \
    tile = 467;                                        \
    DrawWindowTileRun(4,row,tile,10,0xC000);           \
    font = SceneDisplayRoot+0x68C;                     \
    destination = (u8 *)0x0600BA60;                    \
    DrawUnitMenuLabel(font,destination,label,style,1); \
} while (0)

void RefreshUnitByte6LabelStyle(u8 *unit) __asm__("CoreScene34_000750D8");
void RefreshUnitByte6LabelStyle(u8 *unit)
{
    const u8 *label = UnitMenuLabels[51];

    if (unit[6] <= 5)
        DRAW_LABEL(label, 0);
    else
        DRAW_LABEL(label, 1);
}
