/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08019E84.c
 * Original SHA-256: 5dea7f8a8f5600714eb93ebe45056b4e18609df9ebec55b52599fc8190514536
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x08019E84 UpdateMapScroll */
#include "map/map.h"

extern void ApplyCameraScroll(void);
extern u8 IsRangeOverlayReady(void);
extern void RequestRangeRedraw(void);
extern void ApplyRangeScroll(void);

enum { SCREEN_WIDTH = 240, SCREEN_HEIGHT = 160, RANGE_PIXELS = 256 };

void UpdateMapScroll(void)
{
    u8 redraw = 0;

    if (gMapView.origin_x + 8 > gMapView.camera_x) {
        gMapView.origin_x = (gMapView.camera_x - gMapView.margin_x) & ~7;
        redraw = 1;
    } else if (gMapView.origin_x + gMapView.tilemap_width - 8 < gMapView.camera_x + SCREEN_WIDTH) {
        gMapView.origin_x = (gMapView.camera_x - gMapView.margin_x) & ~7;
        redraw = 1;
    }
    if (gMapView.origin_y + 8 > gMapView.camera_y) {
        gMapView.origin_y = (gMapView.camera_y - gMapView.margin_y) & ~7;
        redraw = 1;
    } else if (gMapView.origin_y + gMapView.tilemap_height - 8
               < gMapView.camera_y + SCREEN_HEIGHT) {
        gMapView.origin_y = (gMapView.camera_y - gMapView.margin_y) & ~7;
        redraw = 1;
    }
    if (redraw)
        RequestMapRedraw();
    else
        ApplyCameraScroll();

    if (IsRangeOverlayReady()) {
        RangeOverlay *range = &gMapView.range;

        redraw = 0;
        if (range->x + 8 > gMapView.camera_x) {
            range->x = (gMapView.camera_x - 8) & ~7;
            redraw = 1;
        } else if (range->x + RANGE_PIXELS - 8 < gMapView.camera_x + SCREEN_WIDTH) {
            range->x = (gMapView.camera_x - 8) & ~7;
            redraw = 1;
        }
        if (range->y + 8 > gMapView.camera_y) {
            range->y = (gMapView.camera_y - 48) & ~7;
            redraw = 1;
        } else if (range->y + RANGE_PIXELS - 8 < gMapView.camera_y + SCREEN_HEIGHT) {
            range->y = (gMapView.camera_y - 48) & ~7;
            redraw = 1;
        }
        if (redraw)
            RequestRangeRedraw();
        else
            ApplyRangeScroll();
    }
}
