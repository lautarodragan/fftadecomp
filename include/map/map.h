#ifndef FFTA_MAP_MAP_H
#define FFTA_MAP_MAP_H

#include "ffta/types.h"

/* The map of a battle or a scene, see docs/battle-map.md.
 *
 * Cell:   column x and row z, 0 to 15, and a height.
 * World:  32 units for a cell, 16 for a step of height. y is the height.
 * Map:    pixels of the picture of the map, x / 2 - z / 2 and x / 4 + z / 4 - y / 2.
 * Screen: map minus camera. */

#define MAP_CELLS 16
#define CELL_UNITS 32
#define HEIGHT_UNITS 16
#define MAP_TILES 64            /* the picture, in both directions */
#define MAP_NONE 0xFF           /* MapGrid.map */

enum MapCellFlag {
    CELL_NO_WALKING = 0x01,     /* only units that fly or jump anywhere, and only across */
    CELL_WATER = 0x02,          /* some units can only cross it */
    CELL_NO_STOPPING = 0x04,    /* most units can only cross it; in five maps */
    CELL_BLOCKED = 0x08,        /* for everyone */
};

typedef struct __attribute__((packed)) MapCell {
    u8 height;                  /* 0: no cell */
    u8 flags;                   /* enum MapCellFlag */
} MapCell;

/* The colour behind the map, one for each line of the screen. */
typedef struct MapBackdrop {
    u8 running;                 /* 0x00: the DMA at HBlank */
    u8 unknown_01;
    u16 number;                 /* 0x02: 0xFF: none */
    u16 color_count;            /* 0x04: 160, or more: then it scrolls with the camera */
    u8 changed;                 /* 0x06: copy source at the next VBlank */
    u8 unknown_07;
    const u16 *source;          /* 0x08 */
    s16 top;                    /* 0x0C: camera_y for the first colours */
    s16 bottom;                 /* 0x0E: camera_y for the last ones */
    const u16 *first;           /* 0x10 */
    const u16 *last;
} MapBackdrop;

typedef struct MapGrid {
    u16 map;                    /* 0x00: from 0, MAP_NONE */
    u16 unknown_02;
    MapCell *cells;             /* 0x04 */
    u8 width;                   /* 0x08: of the array, 16 */
    u8 depth;
    u8 first_column;            /* 0x0A: the part with cells */
    u8 lowest;
    u8 first_row;
    u8 columns;
    u8 highest;
    u8 rows;
    MapBackdrop backdrop;       /* 0x10 */
    u8 unknown_28;
    u8 variant;                 /* 0x29: see SelectMap */
} MapGrid;

typedef struct MapLine {        /* see InitializeLine */
    s32 x;
    s32 y;
    s32 end_x;
    s32 end_y;
    s32 step_x;
    s32 step_y;
    s32 delta_x;
    s32 delta_y;
    s32 sum;
    s32 error;
    s32 remaining;
} MapLine;

typedef struct CameraMotion {
    u8 active;
    u8 eased;                   /* MoveCameraEased, otherwise even speed */
    s16 target_x;
    s16 target_y;
    u16 speed;                  /* 0x06: of MoveCamera, pixels for each frame */
    MapLine line_x;             /* 0x08 */
    MapLine line_y;
    u8 minimum_speed;           /* 0x60: these only when eased */
    u8 maximum_speed;
    u8 speed_step;
    u8 current_speed;
    u32 half_distance;
    u8 slowing;
} CameraMotion;

/* A map that changes while it is shown, see UpdateMapChange. The tables have one entry for
 * each step. */
typedef struct MapChange {
    u8 active;
    u8 state;
    u8 number;                  /* for front cells and terrain */
    u8 unknown_03;
    const u32 *tilemaps;        /* 0x04 */
    const u32 *front_cells;
    const u32 *terrains;
    u16 *front_vram;            /* 0x10: for the picture that fades in */
    u16 *back_vram;
    s16 tile_x;                 /* 0x18: the part of the map that it shows */
    s16 tile_y;
    s16 scroll_x;
    s16 scroll_y;
    u8 step;                    /* 0x20 */
    u8 last_step;
    u16 fade_frames;
    s16 target_x;               /* 0x24: camera, -0x8000: as it is */
    s16 target_y;
    s16 timer;
    u8 unknown_2a[2];
    u16 *buffer;                /* 0x2C */
    u8 transfers[2][0x1C];      /* 0x30 */
    MapLine fade;               /* 0x68 */
} MapChange;

enum MapAxis {
    MAP_AXIS_X = 1,
    MAP_AXIS_Y = 2,
    MAP_AXIS_BOTH = 3,
};

typedef struct ShakeSetting {
    u8 pixels;                  /* 0: off */
    u8 interval;                /* frames */
    u8 jitter;                  /* random pixels added to every change, both ways */
    u8 unknown_03;
} ShakeSetting;

typedef struct MapShake {
    ShakeSetting x;
    ShakeSetting y;
    u8 timers[2];
    u8 negative[2];
    s16 offsets[2];
} MapShake;

/* Marked cells: where a unit can go, what an ability reaches. */
typedef struct RangeOverlay {
    u8 open;
    u8 phase;                   /* 0x01: 3: ready */
    u8 style;
    u8 palette;
    u8 front_background;        /* 0x04: the ones of the map, to give back */
    u8 back_background;
    u16 tile_offset;
    u16 empty_tile;             /* 0x08 */
    s16 x;                      /* 0x0A: pixel of the map at the corner of the tilemap */
    s16 y;
    u8 unknown_0e[2];
    u8 *tilemaps;               /* 0x10: front, back at 0x2000, like the one of the map */
    void *tile_vram;
    void *front_vram;
    void *back_vram;
    void *front_palette_effect; /* 0x20 */
    void *back_palette_effect;
    u8 corners[2][MAP_CELLS][MAP_CELLS]; /* 0x28: two bits with the kind for each corner */
} RangeOverlay;

enum MapViewFlag {
    MAP_REDRAW = 0x0001,
    MAP_REDRAW_RANGE = 0x0002,
    MAP_RELOAD = 0x0100,
    MAP_SCROLL = 0x0200,
    MAP_SHAKING = 0x0400,
    MAP_KEEP_FRONT = 0x0800,
    MAP_PAUSED = 0x1000,
    MAP_CLOSED = 0x2000,
    MAP_CLOSE = 0x4000,
    MAP_LOADING = 0x8000,
};

#define MAP_LAYER_ABSENT 0x80   /* in front_background and back_background */

typedef struct MapView {
    u8 front_background;        /* 0x00: number of the GBA background */
    u8 back_background;
    u8 front_priority;
    u8 back_priority;
    u8 tilemap_size;            /* 0x04: 0 to 3 as in the control register */
    u8 unknown_05;
    u16 tilemap_bytes;
    u16 tilemap_width;          /* 0x08: pixels */
    u16 tilemap_height;
    u16 margin_x;               /* 0x0C: pixels around the screen */
    u16 margin_y;
    void *tile_vram;            /* 0x10 */
    void *front_vram;
    void *back_vram;
    u8 first_palette;           /* 0x1C */
    u8 palette_count;
    u16 empty_tile;
    u16 scene_x;                /* 0x20: pixel of the corner of cell 0, 0 on the map */
    u16 scene_y;
    s16 camera_x;               /* 0x24: pixel of the map at the corner of the screen */
    s16 camera_y;
    s16 origin_x;               /* 0x28: pixel of the map at the corner of the tilemap */
    s16 origin_y;
    u16 flags;                  /* 0x2C: enum MapViewFlag */
    u8 left;                    /* 0x2E: the drawn part, in tiles */
    u8 top;
    u8 right;
    u8 bottom;
    u8 unknown_32[2];
    CameraMotion motion;        /* 0x34 */
    void *first_animation;      /* 0xA0 */
    u8 animation_slots[0x158 - 0xA4];
    void *animations[4];        /* 0x158 */
    const void *tilemap_runs;   /* 0x168: still to write */
    const u8 *front_cell_runs;
    const void *tilemap_dictionary;
    const u16 *front_cell_dictionary;
    u32 unknown_178;
    u32 unknown_17c;
    u8 tilemap_run_flags;       /* 0x180 */
    u8 unknown_181[3];
    MapChange change;           /* 0x184 */
    MapShake shake;             /* 0x218 */
    RangeOverlay range;         /* 0x228 */
} MapView;

/* The first 0x30 bytes of MapView: all that DrawMapTilemap reads. */
typedef struct MapTilemapLayout {
    u8 front_background;
    u8 back_background;
    u8 front_priority;
    u8 back_priority;
    u8 tilemap_size;
    u8 unknown_05;
    u16 tilemap_bytes;
    u16 tilemap_width;
    u16 tilemap_height;
    u8 unknown_0c[0x1E - 0x0C];
    u16 empty_tile;
    u8 unknown_20[8];
    s16 origin_x;
    s16 origin_y;
    u16 flags;
    u8 unknown_2e[2];
} MapTilemapLayout;

typedef char MapTilemapLayoutCheck[sizeof(MapTilemapLayout) == 0x30 ? 1 : -1];

typedef char MapCellSizeCheck[sizeof(MapCell) == 2 ? 1 : -1];

#define MAP_VIEW_OFFSET(field) ((u32)&((MapView *)0)->field)
typedef char MapBackdropCheck[(u32)&((MapGrid *)0)->variant == 0x29 ? 1 : -1];
typedef char MapCameraCheck[MAP_VIEW_OFFSET(camera_x) == 0x24 ? 1 : -1];
typedef char MapAnimationsCheck[MAP_VIEW_OFFSET(animations) == 0x158 ? 1 : -1];
typedef char MapShakeCheck[MAP_VIEW_OFFSET(shake) == 0x218 ? 1 : -1];
typedef char MapRangeCheck[MAP_VIEW_OFFSET(range) == 0x228 ? 1 : -1];

extern MapGrid gMapGrid;
extern MapView gMapView;
/* Members by their own addresses. */
extern MapBackdrop gMapBackdrop;
extern MapShake gMapShake;
extern ShakeSetting gMapShakeY;
extern RangeOverlay gRangeOverlay;
extern u16 gBackdropColors[161];

/* Some functions get from gRangeOverlay to the view around it. */
#define MAP_VIEW_OF(range) ((MapView *)((u8 *)(range) - MAP_VIEW_OFFSET(range)))

/* Terrain */
extern MapCell *GetMapCell(u8 column, u8 row);
extern u8 GetCellHeight(u8 column, u8 row);
extern s16 GetCellSurfaceHeight(u8 column, u8 row, u8 above_water);
extern u8 GetCellFlags(u8 column, u8 row);
extern void SetCellFlags(u8 column, u8 row, u8 flags);
extern u8 IsMapCell(u8 column, u8 row);
extern void GetMapBounds(u8 *columns, u8 *rows, u8 *first_column, u8 *first_row);

/* Coordinates */
extern void CellToWorld(s16 column, s16 height, s16 row, s16 *x, s16 *y, s16 *z);
extern void WorldToMap(s16 x, s16 y, s16 z, u16 *map_x, u16 *map_y, u16 *depth);
extern void WorldToScreen(s16 x, s16 y, s16 z, s16 *screen_x, s16 *screen_y);

/* Camera. The Move functions return the number of frames, 0 if the camera is there. */
extern void SetCamera(int x, s16 y);
extern void GetCamera(u16 *x, u16 *y);
extern u32 MoveCamera(s16 x, s16 y);
extern u16 MoveCameraAtSpeed(s16 x, s16 y, u16 speed);
extern u32 MoveCameraInFrames(s16 x, s16 y, u16 frames);
extern u8 IsCameraMoving(void);
extern void StartMapShake(u8 axes, u8 pixels, u8 interval, u8 jitter);
extern void StopMapShake(u8 axes);

/* Loading and drawing */
extern void SelectMap(u16 number, u8 variant);
extern void *GetMapTilemap(u32 back);
extern void *GetFrontCells(u32 second);
extern void RequestMapRedraw(void);
extern u8 HasFrontMapLayer(void);
extern u8 HasBackMapLayer(void);
extern void DrawMapTilemap(MapTilemapLayout *layout, u8 *front_vram, u8 *back_vram, u16 *front,
                           u16 *back, u8 dma);
extern void DrawMapTilemapByDma(MapTilemapLayout *layout, void *front_vram, void *back_vram,
                                void *front, void *back, u8 dma);
extern void SetUpBackground(u8 background, u8 tilemap_size, u8 priority, s16 x, s16 y, u32 tiles,
                            u32 tilemap);

#endif
