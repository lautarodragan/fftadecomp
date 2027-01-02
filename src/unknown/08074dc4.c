#include "ffta/unsigned_types.h"
typedef signed int s32;

typedef struct {
    u8 unknown_00;
    u8 unknown_01;
    u8 unknown_02[12];
    u16 first_tile;
    u8 unknown_10[8];
    u16 *first_plane;
    u16 *second_plane;
    u8 unknown_20[8];
    u8 stride;
    u8 height;
    u8 unknown_2a[0x34 - 0x2A];
    u8 columns;
    u8 rows;
    u8 unknown_36[0x48 - 0x36];
    u8 row;
    u8 column;
    u8 width;
    u8 circular_rows;
} TileRenderer;
typedef struct {
    u8 unknown_000[20];
    void *context_20;
    void *context_24;
    u8 unknown_01c[0x68C - 28];
    u8 text_state[0xBF5 - 0x68C];
    u8 ready;
} State;
typedef struct {
    u8 unknown_00[16];
    u8 *buffer;
} PanelBuffers;

extern State *SceneDisplayRoot;
extern PanelBuffers PanelBufferState;
extern TileRenderer PanelLayouts[];
extern u8 ResourceScratch[];
extern const u8 *const UnitMenuLabels[];
extern void *ConfigureUnitPanel(u32,u32,void *,void *,void *,void *,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32);
extern void NativeCpuSet(const void *source, void *destination, u32 control);
extern u16 *GetWindowCell(u32 index, u32 plane, s32 x, s32 y);
extern void DrawWindowTileRun(u32 index, u16 *cell, u16 tile, u8 count, u16 flags);
extern void DrawUnitMenuLabel(u8 *state, u8 *destination, const u8 *label, u32 style, u32 mode);
extern void RenderUnitPanelFrame(u16 *destination, u8 width, u8 height,
    u16 flags, u8 stride, u16 tile, u8 palette);
extern void FillUnitPanelRows(u16 *destination, u8 width, u8 height,
    u16 flags, u8 stride, u16 tile, u8 palette);
extern u32 LoadUnitPanelResource(u8 *buffer, u16 tile, u8 variant);
extern void WriteUnitPanelTiles(u16 value, u16 *destination, u32 count, u16 step);

void CoreScene34_00074DC4(void)
{
    u8 *scratch = ResourceScratch;
    u16 zero;
    s32 i;

    SceneDisplayRoot->ready = 1;
    ConfigureUnitPanel(4, 12, SceneDisplayRoot->context_24, SceneDisplayRoot->context_20,
        PanelBufferState.buffer, PanelBufferState.buffer + 264,
        0, 0, 17, 8, 12, 11, 17, 8, 12, 11, 12, 11);
    PanelLayouts[4].columns = 17;
    PanelLayouts[4].rows = 8;
    PanelLayouts[4].first_tile = 423;
    PanelLayouts[4].unknown_01 = 0;
    PanelLayouts[4].row = 1;
    PanelLayouts[4].column = 1;
    PanelLayouts[4].width = 11;
    PanelLayouts[4].circular_rows = 8;
    zero = 0;
    NativeCpuSet(&zero, (void *)0x0600B4E0, 0x01000580);

    for (i = 0; i <= 7; i += 2) {
        DrawWindowTileRun(4, GetWindowCell(4, 1, 1, i + 2), i * 11 + 423, 11, 0xC000);
        *GetWindowCell(4, 1, 0, i + 3) = 0xD00C;
        if (i <= 4) {
            const u8 *label = UnitMenuLabels[(i >> 1) + 49];

            DrawUnitMenuLabel(SceneDisplayRoot->text_state, (u8 *)0x0600B4E0 + i * 352,
                label, 0, 1);
        }
    }

    RenderUnitPanelFrame(PanelLayouts[4].second_plane,
        PanelLayouts[4].stride, PanelLayouts[4].height,
        0xC0, PanelLayouts[4].stride, 5, 12);
    FillUnitPanelRows(PanelLayouts[4].first_plane, 12, 11, 0xC0, 12, 1, 12);
    WriteUnitPanelTiles(0xC03E, GetWindowCell(4, 1, 1, 1),
        LoadUnitPanelResource(scratch, 0x3E, 3), 1);
    SceneDisplayRoot->ready = 1;
}
