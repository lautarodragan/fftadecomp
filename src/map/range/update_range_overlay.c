/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801CE6C.c
 * Original SHA-256: 03a310a76cf17c63f04ea234a8d02c87ebea65e50507e05f5685a1ec0a35687d
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x0801CE6C UpdateRangeOverlay */
#include "graphics/display_control_shadow.h"
#include "map/map.h"

extern u16 GetBackgroundDisplayBit(u8 background);
extern void CpuFastSet(const void *source, void *destination, u32 control);
extern void QueueDmaFill32(void *request, u32 value, void *destination, u16 words);
extern u8 gMapDmaRequests[][0x1C];

enum RangePhase {
    RANGE_CLEAR_FRONT = 0,
    RANGE_CLEAR_BACK = 1,
    RANGE_SHOW = 2,
    RANGE_READY = 3,
};

/* After OpenRangeOverlay, one step in each frame. */
void UpdateRangeOverlay(void)
{
    RangeOverlay *range = &gRangeOverlay;
    u32 empty = range->empty_tile | (range->empty_tile << 16);

    switch (range->phase) {
    case RANGE_CLEAR_FRONT: {
        u32 fill = empty;

        CpuFastSet(&fill, range->tilemaps, 0x01000800);
        QueueDmaFill32(gMapDmaRequests[0], empty, range->front_vram, 0x200);
        range->phase = RANGE_CLEAR_BACK;
        break;
    }
    case RANGE_CLEAR_BACK: {
        u32 fill = empty;

        CpuFastSet(&fill, range->tilemaps + 0x2000, 0x01000800);
        QueueDmaFill32(gMapDmaRequests[1], empty, range->back_vram, 0x200);
        range->phase = RANGE_SHOW;
        break;
    }
    case RANGE_SHOW:
        gDisplayRegisters.display |= GetBackgroundDisplayBit(1);
        gDisplayRegisters.display |= GetBackgroundDisplayBit(0);
        range->phase = RANGE_READY;
        break;
    }
}
