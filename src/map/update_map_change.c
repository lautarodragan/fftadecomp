/* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/0801F80C.c; SHA256 2512d73e03217e5c937d5507757b8d6ff1f625e2948938e3f0557f0a155e64b9; original notices retained. */
/* 0x0801F80C UpdateMapChange */
#include "graphics/display_control_shadow.h"
#include "map/map_runs.h"

enum {
    CHANGE_BEGIN = 0,
    CHANGE_WAIT_BEFORE_CAMERA = 1,
    CHANGE_MOVE_CAMERA = 2,
    CHANGE_WAIT_AFTER_CAMERA = 3,
    CHANGE_PLACE_CAMERA = 4,
    CHANGE_SET_UP_BACKGROUNDS = 5,
    CHANGE_BEGIN_STEP = 6,
    CHANGE_DRAW_FRONT = 7,
    CHANGE_DRAW_BACK = 8,
    CHANGE_COPY = 9,
    CHANGE_COPIED = 10,
    CHANGE_BEGIN_FADE = 11,
    CHANGE_FADE = 12,
    CHANGE_END = 13
};

extern void PlaceCamera(s16 x, s16 y);
extern u32 GetMapTileVram(void);
extern void DrawMapTilemapAt(int x, int y, int tilemap_size, u16 *front_vram, u16 *back_vram);
extern void DrawTilemapPatch(const u32 *table, u16 step, s16 x, s16 y, void *front, void *back,
                             u8 clear);
extern u32 ApplyTilemapPatch(const u32 *table, u16 step);
extern s32 ApplyFrontCellPatch(const u32 *table, u16 step);
extern u16 gChangeScreens[];
extern u8 gDecompressionBuffer[] __asm__("data_02003CB0");

extern void CpuFastSet(const void *source, void *destination, u32 control);
extern void LZ77UnCompWram(const void *source, void *destination);
extern u16 GetMapTile(u8 layer, u16 x, u16 y);
extern void SetMapTile(u8 layer, u16 x, u16 y, u16 value);
extern void QueueDmaCopy32(void *request, const void *source,
                           void *destination, u16 words);
extern void QueueDmaFill32(void *request, u32 value,
                           void *destination, u16 count);
extern void GetMapBackgrounds(u8 *first, u8 *second);
extern u16 GetFirstBlendTargetBit2(u8 layer);
extern u16 GetBackgroundDisplayBit(u8 layer);
extern void InitializeLine(MapLine *state, s32 x, s32 y, s32 endX, s32 endY);
extern void StepLine(MapLine *state);
extern u32 IsLineDone(const MapLine *state);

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

static inline void ApplyTerrainPatch(const u32 *table, u16 index)
{
    const u32 *entry = table;
    u16 last;
    u32 last_offset;
    const u8 *end;
    u32 offset;

    while (!*entry)
        entry++;
    last = (*entry - 4) / 4;
    end = 0;
    last_offset = table[last];
    if (last_offset != (u32)-1)
        end = (const u8 *)table + last_offset;
    offset = table[index];
    if (offset) {
        const u8 *payload = (const u8 *)table + offset;

        if (*payload) {
            LZ77UnCompWram(payload, gDecompressionBuffer);
            payload = gDecompressionBuffer;
        } else {
            payload += 4;
        }
        WriteTerrainRuns(payload, (const u16 *)end);
    }
}

static inline u8 NeedsCameraMove(MapChange *change)
{
    u16 x, y;
    u16 target_x, target_y;

    GetCamera(&x, &y);
    target_x = x;
    target_y = y;
    if (change->target_x != -0x8000)
        target_x = change->target_x;
    if (change->target_y != -0x8000)
        target_y = change->target_y;
    if (x != target_x || y != target_y)
        return 1;
    return 0;
}

/* Each step of the change fades in as a picture of its own on backgrounds 2 and 3, and then goes
 * into the map. Returns 1 at the end. */
u32 UpdateMapChange(void)
{
    MapChange *change = &gMapView.change;

    switch (change->state) {
    case CHANGE_BEGIN:
        if (NeedsCameraMove(change)) {
            change->timer = 0x20;
            change->state++;
        } else {
            change->timer = -1;
            change->state = CHANGE_MOVE_CAMERA;
        }
        break;
    case CHANGE_WAIT_BEFORE_CAMERA: {
        s16 x, y;
        s16 target_x, target_y;

        if (--change->timer)
            break;
        GetCamera(&x, &y);
        target_x = x;
        target_y = y;
        if (change->target_x != -0x8000)
            target_x = change->target_x;
        if (change->target_y != -0x8000)
            target_y = change->target_y;
        if (x != target_x || y != target_y)
            MoveCameraAtSpeed(target_x, target_y, 4);
        change->state++;
        break;
    }
    case CHANGE_MOVE_CAMERA:
        if (IsCameraMoving())
            break;
        if (change->timer != -1) {
            change->timer = 0x20;
            change->state++;
        } else {
            change->state = CHANGE_PLACE_CAMERA;
        }
        break;
    case CHANGE_WAIT_AFTER_CAMERA:
        if (--change->timer)
            break;
        change->state++;
        break;
    case CHANGE_PLACE_CAMERA:
        PlaceCamera(gMapView.camera_x, gMapView.camera_y);
        change->state++;
        break;
    case CHANGE_SET_UP_BACKGROUNDS: {
        u16 camera_x, camera_y;
        s32 origin_x, origin_y;
        void *source;

        GetCamera(&camera_x, &camera_y);
        origin_x = (camera_x - 8) & ~7;
        origin_x = (s16)origin_x;
        change->scroll_x = camera_x - origin_x;
        origin_y = (camera_y - 48) & ~7;
        origin_y = (s16)origin_y;
        change->scroll_y = camera_y - origin_y;
        source = (void *)GetMapTileVram();
        SetUpBackground(3, 0, 0, change->scroll_x, change->scroll_y, (u32)source,
                      (u32)change->back_vram);
        if (HasFrontMapLayer())
            SetUpBackground(2, 0, 0, change->scroll_x, change->scroll_y, (u32)source,
                          (u32)change->front_vram);
        change->tile_x = origin_x >> 3;
        change->tile_y = origin_y >> 3;
        change->state++;
        break;
    }
    case CHANGE_BEGIN_STEP:
        change->buffer = gChangeScreens;
        {
            /* The SDK's CpuFastFill (pret include/gba/macro.h, as
             * src/0801A15C.c defines it), written out.  The temporary's
             * slot, sp+0x18 (0x0801F9F2), lies below case 11's byte pair
             * at sp+0x1C (0x0801FC86): the frame gives it a slot at its
             * declaration. */
            volatile u32 fill = 0;

            CpuFastSet((const void *)&fill, gChangeScreens, 0x01000400);
        }
        if (HasFrontMapLayer()) {
            DrawMapTilemapAt(change->tile_x, change->tile_y, 0, change->buffer, 0);
            change->state++;
        }
        break;
    case CHANGE_DRAW_FRONT:
        if (HasFrontMapLayer())
            DrawTilemapPatch(change->tilemaps, change->step, change->tile_x,
                          change->tile_y, change->buffer, 0, 0);
        change->state++;
        break;
    case CHANGE_DRAW_BACK:
        DrawTilemapPatch(change->tilemaps, change->step, change->tile_x,
                      change->tile_y, 0, change->buffer + 0x400, 1);
        change->state++;
        break;
    case CHANGE_COPY: {
        u16 *back = change->buffer + 0x400;
        u16 *front = change->buffer;
        s16 x, y;

        if (HasFrontMapLayer()) {
            for (y = change->tile_y; y < change->tile_y + 32; y++) {
                for (x = change->tile_x; x < change->tile_x + 32; x++, front++, back++) {
                    if (front >= change->front_vram + 0x400) {
                        y = change->tile_y + 32;
                        break;
                    }
                    if (back >= change->back_vram + 0x400) {
                        y = change->tile_y + 32;
                        break;
                    }
                    if (x >= 0 && x < 64 && y >= 0 && y < 64) {
                        if (GetMapTile(0, x, y) != gMapView.empty_tile
                            && *front == gMapView.empty_tile
                            && *back == gMapView.empty_tile)
                            *back = GetMapTile(1, x, y);
                        if (*front != gMapView.empty_tile
                            && *back != gMapView.empty_tile) {
                            if (gMapView.flags & MAP_KEEP_FRONT) {
                                if (GetMapTile(0, x, y) == gMapView.empty_tile
                                    && front - 32 >= change->buffer
                                    && front[-32] != gMapView.empty_tile) {
                                    /* Two stores in the ROM: 0x0801FB86, 0x0801FB92. */
                                    if (front - 64 >= change->buffer) {
                                        if (front[-64] == gMapView.empty_tile)
                                            *back = gMapView.empty_tile;
                                    } else {
                                        *back = gMapView.empty_tile;
                                    }
                                }
                            } else if (GetMapTile(0, x, y) == gMapView.empty_tile) {
                                SetMapTile(0, x, y, GetMapTile(1, x, y));
                                SetMapTile(1, x, y, gMapView.empty_tile);
                                RequestMapRedraw();
                            } else if (GetMapTile(0, x, y) != *front) {
                                *back = gMapView.empty_tile;
                            }
                        }
                    }
                }
            }
        }
        QueueDmaCopy32(&change->transfers[0], change->buffer + 0x400,
                      change->back_vram, 0x200);
        if (HasFrontMapLayer())
            QueueDmaCopy32(&change->transfers[1], change->buffer,
                          change->front_vram, 0x200);
        change->state++;
        break;
    }
    case CHANGE_COPIED:
        change->state++;
        break;
    case CHANGE_BEGIN_FADE: {
        u8 first_layer, second_layer;

        ApplyTilemapPatch(change->tilemaps, change->step);
        GetMapBackgrounds(&first_layer, &second_layer);
        gDisplayRegisters.bldcnt_lo = GetFirstBlendTargetBit2(3) | 0x40;
        if (HasFrontMapLayer())
            gDisplayRegisters.bldcnt_lo |= GetFirstBlendTargetBit2(2);
        gDisplayRegisters.bldcnt_hi = GetFirstBlendTargetBit2(second_layer) | 0x20;
        if (HasFrontMapLayer())
            gDisplayRegisters.bldcnt_hi |= GetFirstBlendTargetBit2(first_layer);
        gDisplayRegisters.bldalpha_lo = 0;
        gDisplayRegisters.bldalpha_hi = 16;
        InitializeLine(&change->fade, 0, 0, 16, change->fade_frames);
        gDisplayRegisters.display |= GetBackgroundDisplayBit(3);
        if (HasFrontMapLayer())
            gDisplayRegisters.display |= GetBackgroundDisplayBit(2);
        change->state++;
        break;
    }
    case CHANGE_FADE:
        StepLine(&change->fade);
        gDisplayRegisters.bldalpha_lo = change->fade.x;
        gDisplayRegisters.bldalpha_hi = 16 - change->fade.x;
        if (!IsLineDone(&change->fade))
            break;
        if (!IsTilemapDone())
            break;
        gDisplayRegisters.bldcnt_lo = 0;
        gDisplayRegisters.display &= ~GetBackgroundDisplayBit(3);
        if (HasFrontMapLayer())
            gDisplayRegisters.display &= ~GetBackgroundDisplayBit(2);
        RequestMapRedraw();
        if (change->step == change->last_step) {
            ApplyFrontCellPatch(change->front_cells, change->number);
            QueueDmaFill32(&change->transfers[0], 0,
                          change->back_vram, 0x200);
            change->state++;
        } else {
            change->step++;
            change->state = CHANGE_BEGIN_STEP;
        }
        break;
    case CHANGE_END:
        if (!AreFrontCellsDone())
            break;
        ApplyTerrainPatch(change->terrains, change->number);
        gMapView.flags &= ~MAP_KEEP_FRONT;
        if (HasFrontMapLayer())
            QueueDmaFill32(&change->transfers[1], 0,
                          change->front_vram, 0x200);
        return 1;
    }
    return 0;
}
