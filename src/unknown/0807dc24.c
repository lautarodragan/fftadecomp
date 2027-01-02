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
    u8 unknown_0000[20];
    void *context_20;
    void *context_24;
    u8 unknown_001c[0x2D50 - 28];
    void *content;
} State;
typedef struct {
    u8 unknown_00[20];
    u8 *buffer;
} MenuBuffers;

extern State *gAbilityMenuOwner;
extern MenuBuffers gAbilityMenuBufferRoot;
extern TileRenderer gAbilityMenuDisplay[];
extern u8 gAbilityMenuTitleWork[];
extern u16 *ResolveAbilityMenuTilemap(u32 index, u32 plane, s32 x, s32 y);
extern void FillAbilityMenuRow(u32 index, u16 *cell, u32 value, u32 count);
extern void ConfigureAbilityMenuGroup(u32,u32,void *,void *,void *,void *,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32);
extern void CpuSetAbilityMenu(const void *source, void *destination, u32 control);
extern void BuildAbilityMenuContents(u32,void *,u32,u32,u32,u32);
extern void ConfigureAbilityMenuSurface(u16 *destination, u8 width, u8 height,
    u16 flags, u8 stride, u16 tile, u8 palette);
extern void ConfigureAbilityMenuFrame(u16 *destination, u8 width, u8 height,
    u16 flags, u8 stride, u16 tile, u8 palette);
extern u32 ReadAbilityMenuTitle(u8 *buffer, u16 tile, u8 variant);
extern void DrawAbilityMenuTitle(u16 value, u16 *destination, u32 count, u16 step);

void CoreScene34_0007DC24(u32 mode)
{
    u8 *title_work = gAbilityMenuTitleWork;
    s32 i;

    if (mode == 2) {
        for (i = 0; i <= 4; i++)
            FillAbilityMenuRow(5, ResolveAbilityMenuTilemap(5, 1, 0, i * 2 + 2), 0, 14);
        return;
    }
    ConfigureAbilityMenuGroup(5, 12, gAbilityMenuOwner->context_24, gAbilityMenuOwner->context_20,
        gAbilityMenuBufferRoot.buffer, gAbilityMenuBufferRoot.buffer + 364,
        0, 0, 2, 6, 14, 13, 2, 6, 14, 13, 14, 13);
    gAbilityMenuDisplay[5].columns = 2;
    gAbilityMenuDisplay[5].rows = 6;
    if (mode == 0) {
        u16 zero = 0;

        CpuSetAbilityMenu(&zero, (void *)0x0600C520, 0x01000900);
    }
    gAbilityMenuDisplay[5].first_tile = 0x229;
    gAbilityMenuDisplay[5].unknown_01 = 0;
    gAbilityMenuDisplay[5].row = 1;
    gAbilityMenuDisplay[5].column = 1;
    gAbilityMenuDisplay[5].width = 12;
    gAbilityMenuDisplay[5].circular_rows = 12;
    if (mode == 0)
        BuildAbilityMenuContents(0, gAbilityMenuOwner->content, 5, 0, 0, 0);

    ConfigureAbilityMenuSurface(gAbilityMenuDisplay[5].second_plane,
        gAbilityMenuDisplay[5].stride, gAbilityMenuDisplay[5].height,
        0xC0, gAbilityMenuDisplay[5].stride, 5, 12);
    ConfigureAbilityMenuFrame(gAbilityMenuDisplay[5].first_plane, 14, 13, 0xC0, 14, 1, 12);
    DrawAbilityMenuTitle(0xC044, ResolveAbilityMenuTilemap(5, 1, 1, 1),
        ReadAbilityMenuTitle(title_work, 0x44, 4), 1);
}
