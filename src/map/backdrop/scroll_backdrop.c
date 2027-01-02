/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 11946243ba373da48154ed04cb3bb31e52dad97b
 * Original file: src/0801DA10.c
 * Original SHA-256: 28dbfc94182044e3e47219a758779aee25a05a32780ef2db2c095a0cd2b19720
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
/* 0x0801DA10 ScrollBackdrop */
#include "map/map.h"

extern u16 gPaletteBuffer[];
extern void CpuSet(const void *source, void *destination, u32 control);
extern void InitializeLine(MapLine *line, s32 x, s32 y, s32 end_x, s32 end_y);
extern void StepLine(MapLine *line);

static inline void Show(const u16 *source)
{
    if (gMapGrid.backdrop.number == 0xFF)
        return;
    if (gMapGrid.backdrop.running) {
        gMapGrid.backdrop.changed = 1;
        gMapGrid.backdrop.source = source;
        gPaletteBuffer[0] = source[0];
    } else {
        CpuSet(source, gBackdropColors, 161);
        gBackdropColors[160] = gBackdropColors[0];
    }
}

/* With more than 160 colours, the part that is shown follows the height of the camera. */
void ScrollBackdrop(void)
{
    MapBackdrop *backdrop = &gMapGrid.backdrop;
    MapLine line;
    const u16 *source;
    u16 camera_y;
    u16 hidden;
    s16 y;

    if (backdrop->number == 0xFF)
        return;
    if (!backdrop->running)
        return;

    camera_y = gMapView.camera_y;
    if (backdrop->color_count > 160) {
        y = camera_y;
        if (y < backdrop->top) {
            source = backdrop->first;
        } else if (y >= backdrop->bottom) {
            source = backdrop->last;
        } else {
            hidden = backdrop->color_count - 160;
            if (y < ((backdrop->bottom - backdrop->top) >> 1)) {
                InitializeLine(&line, backdrop->top, 0, backdrop->bottom, hidden);
                while (line.x < y)
                    StepLine(&line);
                hidden -= line.remaining;
            } else {
                InitializeLine(&line, backdrop->bottom, hidden, backdrop->top, 0);
                while (line.x > y)
                    StepLine(&line);
                hidden = line.remaining;
            }
            source = backdrop->first + hidden;
        }
        Show(source);
    } else {
        source = backdrop->first;
        Show(source);
    }
}
