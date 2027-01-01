#include "ffta/types.h"

struct ChoiceUnit { u8 unknown_000[246]; u8 x; u8 y; };
struct ChoiceOwner { struct ChoiceUnit *unit; };
struct BattleChoiceContext {
    struct ChoiceOwner *owner;
    struct ChoiceOwner *reference;
    struct ChoiceOwner **primary_distance_group;
    struct ChoiceOwner **secondary_distance_group;
    s16 primary_group_count;
    s16 secondary_group_count;
    void *pool;
    u8 x;
    u8 y;
};
struct ChoiceCoordinate { u8 x; u8 y; u16 unknown_02; };
extern u32 CanActorStopAtBattleTile(struct ChoiceOwner *, s8, s8) __asm__("IsChoiceCoordinateEligible");
extern u32 NextRandom15(void) __asm__("ReadRandomValue");
extern void *AllocateGlobalPoolBytes(u32) __asm__("AllocateChoiceMemory");
extern void ReleaseGlobalPoolAllocation(void *) __asm__("ReleaseChoiceMemory");

/* Mean position of the other members of a group. Returns 0, leaving x and y
 * unwritten, when the group has no member besides the excluded actor. */
static inline u8 AverageOtherCoordinates(struct ChoiceOwner **actors, s16 count,
                                         struct ChoiceOwner *excluded, s8 *x, s8 *y)
{
    s16 included_count = 0;
    s32 horizontal_sum = 0;
    s32 vertical_sum = 0;
    s16 index;
    for (index = 0; index < count; index++) {
        struct ChoiceOwner *actor = actors[index];
        if (actor != excluded) {
            included_count++;
            horizontal_sum += actor->unit->x;
            vertical_sum += actor->unit->y;
        }
    }
    if (included_count == 0) return 0;
    horizontal_sum /= included_count;
    vertical_sum /= included_count;
    *x = horizontal_sum;
    *y = vertical_sum;
    return 1;
}

static inline s32 Abs(s32 value)
{
    if (value < 0)
        value = -value;
    return value;
}

/* Pick at random among the tiles the actor can stop at that are nearest to the
 * primary group, preferring those farther from the secondary group; ties keep
 * the candidates recorded so far, secondary improvements included. */
u32 ChooseBattlePositionFromGroupCentroids(struct BattleChoiceContext *choice) __asm__("CoreRegion30_000C50EC");
u32 ChooseBattlePositionFromGroupCentroids(struct BattleChoiceContext *choice)
{
    s8 secondary_x, secondary_y, primary_x, primary_y;
    s8 y;
    s32 retained_secondary_distance;
    s32 closest_primary_distance;
    struct ChoiceCoordinate *candidates;
    s8 x;
    s16 candidate_count;
    choice->x = choice->owner->unit->x;
    choice->y = choice->owner->unit->y;
    if (!AverageOtherCoordinates(choice->secondary_distance_group, choice->secondary_group_count,
                                 choice->owner, &secondary_x, &secondary_y))
        return 0;
    /* ORIGINAL BUG: the result is ignored, so a primary group without another
     * actor leaves primary_x/primary_y unset (docs/original-bugs.md). */
    AverageOtherCoordinates(choice->primary_distance_group, choice->primary_group_count, choice->owner,
                            &primary_x, &primary_y);
    candidates = AllocateGlobalPoolBytes(1024);
    candidate_count = 0;
    closest_primary_distance = 2048;
    retained_secondary_distance = 0;
    for (y = 0; y <= 15; y++) {
        for (x = 0; x <= 15; x++) {
            if (CanActorStopAtBattleTile(choice->owner, x, y)) {
                s32 primary_distance = Abs(x - primary_x) + Abs(y - primary_y);
                s32 secondary_distance = Abs(x - secondary_x) + Abs(y - secondary_y);
                if (primary_distance > closest_primary_distance) continue;
                if (primary_distance < closest_primary_distance) candidate_count = 0;
                else if (secondary_distance < retained_secondary_distance) continue;
                closest_primary_distance = primary_distance;
                retained_secondary_distance = secondary_distance;
                candidates[candidate_count].x = x;
                candidates[candidate_count].y = y;
                candidate_count++;
            }
        }
    }
    if (candidate_count != 0) {
        s16 selected_candidate = (s16)NextRandom15() % candidate_count;
        choice->x = candidates[selected_candidate].x;
        choice->y = candidates[selected_candidate].y;
    }
    ReleaseGlobalPoolAllocation(candidates);
    return 0;
}
