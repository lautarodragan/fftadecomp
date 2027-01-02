/* Imported/adapted from shubshub/fftadecomp f6df61ff17768901c47265fab4b261ca541e802c; Parked/0813D518/0813D518.c; original SHA256 dd2b4d5ee4093a5a2bbe5ea78c4b535ab8ce08792923b7fe4a6f5dd2edb110a1. Upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */
#include "abi/upstream/shubshub/headers-d792c2fd6fe78c51-raw/control_flags.h"

// Target: complete [0x0813D518, 0x0813D6A0), 392 bytes.

typedef struct {
    u16 image_index;
    u16 duration;
} Frame0813D518;

typedef struct {
    u16 count;
    u16 unknown_02;
    const Frame0813D518 *frames;
} Track0813D518;

typedef struct {
    const u32 *resource;
    u32 unknown_04;
    Track0813D518 tracks[10];
    u16 count;
    u16 timers[10];
    u16 frame_indices[10];
    u8 finished[10];
    u8 playback_mode;
} Animation0813D518;

typedef struct {
    const void *first;
    const void *second;
    s16 x;
    s16 y;
    const void *third;
    u16 id;
    u8 palette;
    u8 draw_mode;
    u8 priority;
    u8 flags;
    u8 mode;
    s8 reference;
    u16 reference_x;
    u16 reference_y;
} Definition;

typedef struct {
    u8 unknown_00[0x8004];
    Animation0813D518 entries[20];
    u16 ids[20];
    u8 active[20];
} DisplayState;

extern DisplayState *ActiveState;
extern const Definition PositionRecords[];
extern void StartPosition(Animation0813D518 *animation, s16 x, s16 y,
                          u8 priority, u16 tile_base, u8 palette,
                          u8 draw_mode, u8 flags);
extern u32 PositionFinished(const Animation0813D518 *animation);

void CoreRegistered40_0013D518(void)
{
    s16 reference_x = 0;
    s16 reference_y = 0;
    u8 index;

    for (index = 0; index < 20; index++) {
        if (ActiveState->active[index]) {
            if (PositionRecords[index].reference == -1) {
                StartPosition(&ActiveState->entries[index],
                              PositionRecords[index].x,
                              PositionRecords[index].y,
                              PositionRecords[index].priority, 0,
                              PositionRecords[index].palette,
                              PositionRecords[index].draw_mode,
                              PositionRecords[index].flags);
            } else {
                switch (PositionRecords[index].reference) {
                case 0:
                    reference_x = PositionRecords[index].reference_x +
                        g_control_flags_03000940.bg0hofs;
                    reference_y = PositionRecords[index].reference_y +
                        g_control_flags_03000940.bg0vofs;
                    break;
                case 1:
                    reference_x = PositionRecords[index].reference_x +
                        g_control_flags_03000940.bg1hofs;
                    reference_y = PositionRecords[index].reference_y +
                        g_control_flags_03000940.bg1vofs;
                    break;
                }
                StartPosition(&ActiveState->entries[index],
                              PositionRecords[index].x - reference_x,
                              PositionRecords[index].y - reference_y,
                              PositionRecords[index].priority, 0,
                              PositionRecords[index].palette,
                              PositionRecords[index].draw_mode,
                              PositionRecords[index].flags);
            }

            if ((s16)ActiveState->ids[index] == -1) {
                if ((u8)PositionFinished(&ActiveState->entries[index]))
                    ActiveState->active[index] = 0;
            } else {
                if (--ActiveState->ids[index] == 0)
                    ActiveState->active[index] = 0;
            }
        }
    }
}
