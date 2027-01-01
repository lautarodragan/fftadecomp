#include "ffta/unsigned_types.h"
typedef signed int s32;
struct SceneDisplay {
    u8 unknown_000[20];
    void *context20;
    void *context24;
    u8 unknown_01c[0x670];
    u8 font[0x569];
    u8 panel_ready;
};
extern struct SceneDisplay *SceneDisplayRoot;
struct PanelBuffers {
    u8 unknown_00[16];
    u8 *buffer;
};
extern struct PanelBuffers PanelBufferState;
struct PanelLayouts {
    u8 unknown_000[305];
    u8 field_305;
    u8 unknown_306[12];
    u16 tile_base;
    u8 unknown_320[8];
    u16 *fill;
    u16 *frame;
    u8 unknown_336[8];
    u8 columns;
    u8 rows;
    u8 unknown_346[10];
    u8 mode;
    u8 row_count;
    u8 unknown_358[18];
    u8 field_376;
    u8 field_377;
    u8 field_378;
    u8 field_379;
};
extern struct PanelLayouts PanelLayouts;
extern u8 ResourceScratch[];
extern const u8 *const UnitMenuLabels[];
extern u8 LabelTileBuffer[];
extern void *ConfigureUnitPanel(u32,u32,void *,void *,void *,void *,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32);
extern void NativeCpuSet(const void *,void *,u32);
extern u16 *GetWindowCell(u32,u32,u32,u32);
extern void DrawWindowTileRun(u32,u16 *,u32,u32,u32);
extern void DrawUnitMenuLabel(u8 *,u8 *,const u8 *,u32,u32);
extern void RenderUnitPanelFrame(u16 *,u32,u32,u32,u32,u32,u32);
extern void FillUnitPanelRows(u16 *,u32,u32,u32,u32,u32,u32);
extern u32 LoadUnitPanelResource(void *,u32,u32);
extern void WriteUnitPanelTiles(u32,u16 *,u32,u32);
asm("\n\n\n\n\n.global LabelTileBuffer\n.set LabelTileBuffer,0x0600b4e0\n\n\n\n\n\n\n\n\n");
u32 InitializeUnitThreeRowPanel(u8 *incoming) __asm__("CoreScene34_000751AC");
u32 InitializeUnitThreeRowPanel(u8 *unit)
{
    u32 available = 0;
    u8 *scratch = ResourceScratch;
    void *context24;
    void *context20;
    u8 *buffer;
    u16 zero;
    s32 index;

    SceneDisplayRoot->panel_ready = 1;
    context24 = SceneDisplayRoot->context24;
    context20 = SceneDisplayRoot->context20;
    buffer = PanelBufferState.buffer;
    ConfigureUnitPanel(4,12,context24,context20,buffer,buffer+264,0,0,
        17,8,12,9,17,8,12,9,12,9);
    PanelLayouts.mode = 17;
    PanelLayouts.row_count = 8;
    PanelLayouts.tile_base = 423;
    PanelLayouts.field_305 = 0;
    PanelLayouts.field_376 = 1;
    PanelLayouts.field_377 = 1;
    PanelLayouts.field_378 = 11;
    PanelLayouts.field_379 = 6;
    zero = 0;
    NativeCpuSet(&zero,LabelTileBuffer,0x01000580);
    for (index = 0; index < 6; index += 2) {
        const u8 *label;

        DrawWindowTileRun(4,GetWindowCell(4,1,1,index+2),(u16)(11*index+423),11,0xC000);
        *GetWindowCell(4,1,0,index+3) = 0xD00C;
        label = UnitMenuLabels[(index>>1)+49];
        if (index == 4) {
            available = 0;
            if (unit[6] <= 5)
                available = 1;
            if (available == 0)
                goto disabled;
        }
        DrawUnitMenuLabel(SceneDisplayRoot->font,LabelTileBuffer+352*index,label,0,1);
        continue;
disabled:
        DrawUnitMenuLabel(SceneDisplayRoot->font,(u8 *)(0x0600B4E0u+352*index),label,1,1);
    }
    RenderUnitPanelFrame(PanelLayouts.frame,PanelLayouts.columns,PanelLayouts.rows,192,PanelLayouts.columns,5,12);
    FillUnitPanelRows(PanelLayouts.fill,12,9,192,12,1,12);
    WriteUnitPanelTiles(0xC03E,GetWindowCell(4,1,1,1),LoadUnitPanelResource(scratch,62,3),1);
    SceneDisplayRoot->panel_ready = 1;
    return available;
}
