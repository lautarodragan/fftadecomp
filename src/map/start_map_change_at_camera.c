/* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/0801FEB8.c; SHA256 70513253053bb5072cf9ee6d408716e36fcfaf45c8f1bdbb5cab5219ce12054b; original notices retained. */
/* 0x0801FEB8 StartMapChangeAtCamera */
#include "graphics/display_control_shadow.h"
#include "map/map_runs.h"

enum { CHANGE_BEGIN_STEP = 6 };

extern u32 GetMapTileVram(void);
extern u32 UpdateMapChange(void);
extern u16 GetBackgroundDisplayBit(u8 layer);

static inline u8 IsTilemapDone(void)
{
    return gMapView.tilemap_runs == 0;
}

static inline u32 AreFrontCellsDone(void)
{
    u32 idle = 0;
    if (gMapView.front_cell_runs == 0)
        idle = 1;
    return idle;
}

/* fade_frames: for each step. front_vram, back_vram: free places for two tilemaps. Returns 0
 * while another change is being written. */
u8 StartMapChangeAtCamera(const u32 *tilemaps, const u32 *front_cells, u16 fade_frames,
                          void *front_vram, void *back_vram,
                          u16 first_step, u16 last_step)
{
    MapChange *change = &gMapView.change;
    u16 camera_x, camera_y;
    s32 origin_x, origin_y;
    s16 scroll_x, scroll_y;
    void *source;

    if (!IsTilemapDone() || !AreFrontCellsDone())
        return 0;
    GetCamera(&camera_x, &camera_y);
    origin_x = (camera_x - 8) & ~7;
    origin_x = (s16)origin_x;
    scroll_x = camera_x - origin_x;
    origin_y = (camera_y - 48) & ~7;
    origin_y = (s16)origin_y;
    scroll_y = camera_y - origin_y;
    source = (void *)GetMapTileVram();
    SetUpBackground(3, 0, 0, scroll_x, scroll_y, (u32)source, (u32)back_vram);
    if (HasFrontMapLayer())
        SetUpBackground(2, 0, 0, scroll_x, scroll_y, (u32)source, (u32)front_vram);
    change->active = 1;
    change->state = CHANGE_BEGIN_STEP;
    change->tilemaps = tilemaps;
    change->front_cells = front_cells;
    change->front_vram = front_vram;
    change->back_vram = back_vram;
    change->tile_x = origin_x >> 3;
    change->tile_y = origin_y >> 3;
    change->step = first_step;
    change->last_step = last_step;
    change->fade_frames = fade_frames;
    change->number = 0;
    gDisplayRegisters.display &= ~GetBackgroundDisplayBit(3);
    if (HasFrontMapLayer()) {
        gDisplayRegisters.display &= ~GetBackgroundDisplayBit(2);
    }
    UpdateMapChange();
    return 1;
}
