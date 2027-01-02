/* 0x0801E658 HasBackMapLayer */
#include "map/map.h"

u8 HasBackMapLayer(void)
{
    return (gMapView.back_background >> 7) ^ 1;
}
