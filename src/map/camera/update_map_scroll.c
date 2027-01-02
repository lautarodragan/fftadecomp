/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08019E84.c
 * Original SHA-256: 5dea7f8a8f5600714eb93ebe45056b4e18609df9ebec55b52599fc8190514536
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef struct {
    u8 unknown_00[8];
    u16 width;
    u16 height;
    u16 insetX;
    u16 insetY;
    u8 unknown_10[0x14];
    s16 focusX;
    s16 focusY;
    s16 originX;
    s16 originY;
} PrimaryViewport;

typedef struct {
    u8 unknown_00[0xA];
    s16 x;
    s16 y;
} SecondaryViewport;

typedef struct {
    PrimaryViewport primary;
    u8 unknown_2C[0x228 - 0x2C];
    SecondaryViewport secondary;
} ViewportState;

extern ViewportState gMapView;
extern void RequestMapRedraw(void);
extern void ApplyCameraScroll(void);
extern u8 IsRangeOverlayReady(void);
extern void RequestRangeRedraw(void);
extern void ApplyRangeScroll(void);

/* Complete target: [0x08019E84, 0x08019FC6), 322 bytes. */
void UpdateMapScroll(void)
{
    u8 changed = 0;

    if (gMapView.primary.originX + 8 > gMapView.primary.focusX)
    {
        gMapView.primary.originX =
            (gMapView.primary.focusX - gMapView.primary.insetX) & ~7;
        changed = 1;
    }
    else if (gMapView.primary.originX + gMapView.primary.width - 8 <
             gMapView.primary.focusX + 240)
    {
        gMapView.primary.originX =
            (gMapView.primary.focusX - gMapView.primary.insetX) & ~7;
        changed = 1;
    }

    if (gMapView.primary.originY + 8 > gMapView.primary.focusY)
    {
        gMapView.primary.originY =
            (gMapView.primary.focusY - gMapView.primary.insetY) & ~7;
        changed = 1;
    }
    else if (gMapView.primary.originY + gMapView.primary.height - 8 <
             gMapView.primary.focusY + 160)
    {
        gMapView.primary.originY =
            (gMapView.primary.focusY - gMapView.primary.insetY) & ~7;
        changed = 1;
    }

    if (changed)
        RequestMapRedraw();
    else
        ApplyCameraScroll();

    if (IsRangeOverlayReady())
    {
        SecondaryViewport *secondary = &gMapView.secondary;
        changed = 0;
        if (secondary->x + 8 > gMapView.primary.focusX)
        {
            secondary->x =
                (gMapView.primary.focusX - 8) & ~7;
            changed = 1;
        }
        else if (secondary->x + 248 <
                 gMapView.primary.focusX + 240)
        {
            secondary->x =
                (gMapView.primary.focusX - 8) & ~7;
            changed = 1;
        }

        if (secondary->y + 8 > gMapView.primary.focusY)
        {
            secondary->y =
                (gMapView.primary.focusY - 48) & ~7;
            changed = 1;
        }
        else if (secondary->y + 248 <
                 gMapView.primary.focusY + 160)
        {
            secondary->y =
                (gMapView.primary.focusY - 48) & ~7;
            changed = 1;
        }

        if (changed)
            RequestRangeRedraw();
        else
            ApplyRangeScroll();
    }
}
