/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0801AC78.c
 * Original SHA-256: 1f83ca7c33e71597c5b2250179c18371617d92fa515e528ef1148f5fa8548fb3
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x0801AC78 UpdateMapInVBlank */
#include "map/map.h"

extern u16 gMainRoutines;
extern u8 gMapVBlankBusy __asm__("data_02009198");
extern u8 gMapTilemaps[];

extern void UpdateMapAnimations(u8 mode) __asm__("func_08020BA0");
extern u8 IsMapRedrawRequested(void);
extern u8 IsRangeRedrawRequested(void);
extern void DrawRangeOverlay(void);
extern void ApplyRangeScroll(void);
extern void ApplyCameraScroll(void);
extern void UpdateBackdropInVBlank(void);

void UpdateMapInVBlank(void)
{
    if (gMainRoutines != 0 || gMapVBlankBusy != 0)
        return;
    gMapVBlankBusy = 1;
    UpdateMapAnimations(1);
    if (IsMapRedrawRequested()) {
        MapView *view = &gMapView;

        DrawMapTilemapByDma((MapTilemapLayout *)view, view->front_vram, view->back_vram,
                            gMapTilemaps, gMapTilemaps + 0x2000, 1);
        view->flags |= MAP_SCROLL;
    } else {
        UpdateMapAnimations(0);
    }
    if (IsRangeRedrawRequested()) {
        DrawRangeOverlay();
        ApplyRangeScroll();
    }
    if (gMapView.flags & MAP_SCROLL)
        ApplyCameraScroll();
    UpdateBackdropInVBlank();
    gMapVBlankBusy = 0;
}
