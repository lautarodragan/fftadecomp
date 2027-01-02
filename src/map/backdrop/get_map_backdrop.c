/* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/0801DB98.c; SHA256 c18afe726519d86ce7ed27371c8e58f792db248cf762b736a4620753f630708f; upstream contributors; original notices retained; no additional license grant inferred. */
/* 0x0801DB98 GetMapBackdrop */
#include "map/map.h"
#include "map/map_resource.h"

extern u8 GetMapPaletteSet(void);

/* map: from 0, -1: the one that is selected. 0xFF: none. */
u8 GetMapBackdrop(s16 map)
{
    u8 backdrop;

    if (map == -1)
        map = gMapGrid.map;
    backdrop = 0xFF;
    if (map != MAP_NONE) {
        u8 use_other = 0;

        if (GetMapPaletteSet() != 0)
            use_other = gMapResources[map].other_backdrop != 0xFF;
        if (use_other == 0)
            backdrop = gMapResources[map].backdrop;
        else
            backdrop = gMapResources[map].other_backdrop;
    }
    return backdrop;
}
