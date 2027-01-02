/* 0x0801CAE0 GetMapPixelBounds */
#include "map/map.h"

typedef struct {
    u16 left;
    u16 top;
    u16 right;
    u16 bottom;
    u16 width;
    u16 height;
} PixelBounds;

void GetMapPixelBounds(PixelBounds *bounds)
{
    u32 left = gMapView.left << 3;
    u32 top;
    u32 right;
    u32 bottom;

    bounds->left = left;
    top = gMapView.top << 3;
    bounds->top = top;
    right = (gMapView.right << 3) + 8;
    bounds->right = right;
    bottom = (gMapView.bottom << 3) + 8;
    bounds->bottom = bottom;
    bounds->width = right - left;
    bounds->height = bottom - top;
}
