/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0801D2B8.c
 * Original SHA-256: 4e5981e42be8a4a4e03ffd07153e7f8c5ffeb1a70f57f620287986c0c871abe8
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
/* 0x0801D2B8 OpenRangeOverlay */
#include "graphics/display_control_shadow.h"
#include "map/map.h"

extern u16 GetBackgroundDisplayBit(u8 background);
extern void (*const gClearBytes[])(void *destination, u32 size);
extern void *StartPaletteRotation(s32 entry, s32 count, s32 level, s32 speed, s32 unknown);
extern void ClearRangeOverlay(void);
extern void CenterRangeOverlay(void);

/* tiles, front_vram, back_vram: addresses in VRAM that are free. style 0 to 3: row of the
 * tables of WriteRangeCorner. */
void OpenRangeOverlay(u32 tiles, void *front_vram, void *back_vram, u8 palette, u16 empty_tile,
                      u8 style)
{
    RangeOverlay *range = &gRangeOverlay;
    MapView *view = MAP_VIEW_OF(range);
    u16 map_scroll_x = view->camera_x - view->origin_x;
    u16 map_scroll_y = view->camera_y - view->origin_y;
    u16 scroll_x;
    u16 scroll_y;

    range->x = (view->camera_x & ~7) - 16;
    range->y = (view->camera_y & ~7) - 96;
    scroll_x = view->camera_x - range->x;
    scroll_y = view->camera_y - range->y;
    range->front_background = view->front_background;
    range->back_background = view->back_background;

    if (HasFrontMapLayer()) {
        SetUpBackground(3, view->tilemap_size, view->front_priority, map_scroll_x, map_scroll_y,
                        (u32)view->tile_vram, (u32)view->front_vram);
        SetUpBackground(1, 0, view->front_priority, scroll_x, scroll_y, tiles, (u32)front_vram);
        gDisplayRegisters.display |= GetBackgroundDisplayBit(3);
        gDisplayRegisters.display &= ~GetBackgroundDisplayBit(view->front_background);
        view->front_background = 3;
    }

    if (HasBackMapLayer()) {
        SetUpBackground(2, view->tilemap_size, view->back_priority, map_scroll_x, map_scroll_y,
                        (u32)view->tile_vram, (u32)view->back_vram);
        SetUpBackground(0, 0, view->back_priority, scroll_x, scroll_y, tiles, (u32)back_vram);
        gDisplayRegisters.display |= GetBackgroundDisplayBit(2);
        gDisplayRegisters.display &= ~GetBackgroundDisplayBit(view->back_background);
        view->back_background = 2;
    }

    range->style = style;
    range->palette = palette;
    range->tile_vram = (void *)tiles;
    range->front_vram = front_vram;
    range->back_vram = back_vram;
    range->tilemaps = (u8 *)0x02003CB0;
    range->tile_offset = (tiles << 18) >> 23;
    range->empty_tile = empty_tile;
    range->phase = 0;
    gClearBytes[0](range->corners, sizeof(range->corners));
    range->open = 1;
    ClearRangeOverlay();
    CenterRangeOverlay();
    range->front_palette_effect = StartPaletteRotation(0xA2, 7, -1, 8, 0);
    range->back_palette_effect = StartPaletteRotation(0xA9, 7, -1, 8, 1);
}
