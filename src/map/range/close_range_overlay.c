/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0801D494.c
 * Original SHA-256: 478b6308017348953afc52f09ca7d90c01d7ce54f1d85d5d619b958941c102f4
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x0801D494 CloseRangeOverlay */
#include "map/map.h"

extern u32 GetBackgroundDisplayBit(u8 background);
extern u16 gDisplayRegisters;
extern void StopPaletteEffect(void *effect);

void CloseRangeOverlay(void)
{
    MapView *view = &gMapView;
    u16 x = view->camera_x - view->origin_x;
    u16 y = view->camera_y - view->origin_y;

    view->front_background = view->range.front_background;
    view->back_background = view->range.back_background;

    if (HasFrontMapLayer()) {
        SetUpBackground(view->front_background, view->tilemap_size, view->front_priority, (s16)x,
                        (s16)y, (u32)view->tile_vram, (u32)view->front_vram);
        {
            u32 bit = GetBackgroundDisplayBit(view->front_background);
            u16 control = gDisplayRegisters;

            control |= bit;
            gDisplayRegisters = control;
        }
        {
            u32 bit = GetBackgroundDisplayBit(3);
            u16 control = gDisplayRegisters;

            control &= ~bit;
            gDisplayRegisters = control;
        }
    }

    if (HasBackMapLayer()) {
        SetUpBackground(view->back_background, view->tilemap_size, view->back_priority, (s16)x,
                        (s16)y, (u32)view->tile_vram, (u32)view->back_vram);
        {
            u32 bit = GetBackgroundDisplayBit(view->back_background);
            u16 control = gDisplayRegisters;

            control |= bit;
            gDisplayRegisters = control;
        }
        {
            u32 bit = GetBackgroundDisplayBit(2);
            u16 control = gDisplayRegisters;

            control &= ~bit;
            gDisplayRegisters = control;
        }
    }

    view->range.open = 0;
    StopPaletteEffect(view->range.front_palette_effect);
    view->range.front_palette_effect = 0;
    StopPaletteEffect(view->range.back_palette_effect);
    view->range.back_palette_effect = 0;
}
