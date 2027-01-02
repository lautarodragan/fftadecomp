#include "ffta/types.h"
struct MovementNode { u8 unknown00[8]; s16 x; u16 height; s16 y; };
struct MovementRecord {
    struct MovementNode *node;
    u8 unknown04[12];
    s16 target_x;
    u8 unknown12[2];
    s16 target_y;
    u8 unknown16[4];
    u16 completed_steps;
    s16 speed;
    u8 unknown1e[9];
    u8 direction;
};
/* All direction arms initialize both original signed-byte outputs. */
static inline void DecodeMovementStep(s32 direction, s8 *x, s8 *y)
{
    switch (direction) {
    case 0: *x = 0; *y = 1; break;
    case 1: *x = -1; *y = 0; break;
    case 2: *x = 0; *y = -1; break;
    case 3: *x = 1; *y = 0; break;
    default: *x = 0; *y = 0; break;
    }
}
/* One step toward the target, stopping on it. */
static inline s32 SelectMovementCoordinate(s32 current, s32 target,
                                          s32 speed, s32 direction)
{
    s32 proposal = current + direction * speed;

    if (target < current && target < proposal)
        return proposal;
    if (target > current && target > proposal)
        return proposal;
    return target;
}
u32 AdvanceBattleRecordTowardTarget(struct MovementRecord *record)
{
    s8 dx, dy;

    DecodeMovementStep((s8)record->direction, &dx, &dy);
    record->node->x = SelectMovementCoordinate(record->node->x, record->target_x,
                                               record->speed, dx);
    record->node->y = SelectMovementCoordinate(record->node->y, record->target_y,
                                               record->speed, dy);
    if (record->node->x == record->target_x &&
        record->node->y == record->target_y) {
        ++record->completed_steps;
        return 0;
    }
    return 1;
}
