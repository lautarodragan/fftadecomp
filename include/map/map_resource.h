#ifndef FFTA_MAP_MAP_RESOURCE_H
#define FFTA_MAP_MAP_RESOURCE_H

#include "ffta/types.h"

/* A map in the ROM. Offsets count from the start of the table. Tilemap, front cells and
 * terrain may be given as changes to the ones of another map. tools/extract_map_table.py
 * and docs/battle-map.md describe the formats. */
typedef struct __attribute__((packed)) MapResource {
    u32 tiles;                  /* 0x00 */
    u32 tilemap;
    u32 front_cells;
    u32 palette;
    u32 terrain;                /* 0x10 */
    u32 first_animation_script;
    u32 first_animation_tiles;
    u32 first_animation_vram;   /* 0x1C: an address */
    u32 animation_scripts[4];
    u32 animation_tiles[4];
    u32 animation_vram[4];      /* 0x40 */
    u32 changes;                /* 0x50 */
    u8 backdrop;                /* 0x54: 0xFF: none */
    u8 other_backdrop;          /* for palette sets 1 and 2 */
    u8 other_palette;
    u8 unknown_57;
} MapResource;

typedef char MapResourceSizeCheck[sizeof(MapResource) == 0x58 ? 1 : -1];

extern const MapResource gMapResources[];

#endif
