#include "abi/upstream/shubshub/headers-abf21d825bd8/battle_position_search.h"

/* Complete Thumb symbol [0x080BEAC8, 0x080BEF28), 1,120 bytes including
 * literal pools: the self-targeted entry of the battle position-search
 * evaluator family (func_080BEF28 and func_080BF7C4 share its state).
 * States 0/1 collect the units of both groups, state 2 scans the 16x16 grid
 * for the farthest reachable candidate cell, state 3 rescans it for cells
 * func_080BE5F4 accepts.
 *
 * The scan cursor increments go through a full-width temporary that is
 * narrowed only in the comparison: the original zero-extends with LSL/LSR
 * where `++cursor > 15` produces an AND with 255.  The unit's packed X/Y
 * halfword is read before the Boolean is cleared. */

typedef struct {
    void *unit;
    s8 x;
    s8 y;
    s8 end_x;
    s8 end_y;
    u16 action_id;
    u16 equipment_id;
} RangeRequest;

typedef struct {
    BattleUnit *owner;
    u8 unknown_04[0x324];
} GroupEntry;

typedef struct {
    GroupEntry entries[13];
    u16 count;
} Group;

/* This evaluator keeps its best distance/score and a 16x16 grid cursor in
 * reserved bytes of the common search state. */
typedef union {
    PositionSearch common;
    struct {
        u8 unknown_00[0x1C];
        s32 best_distance;
        s32 best_score;
        union {
            struct {
                u8 x;
                u8 y;
            } cell;
            u16 pair;
        } cursor;
    } scan;
} PositionSearchView;

#define SCAN(state) (((PositionSearchView *)(state))->scan)
#define CURSOR_X(state) (SCAN(state).cursor.cell.x)
#define CURSOR_Y(state) (SCAN(state).cursor.cell.y)

extern s32 func_080BDF9C(PositionSearch *search);
extern s32 func_0812F0D8(const void *unit, u16 *entries);
extern s32 func_080BE1F4(PositionSearch *search, void *work, Group *group,
                         u8 x, u8 y, u16 equipment_id, u8 other_side,
                         Position *positions);
extern s32 func_080BE3B8(PositionSearch *search, s8 x, s8 y);
extern s32 func_080B4A1C(RangeRequest *request, u8 direction, u8 mode, u32 *output);
extern s32 func_080BE8E0(PositionSearch *search, s8 x, s8 y, s8 target_x,
                         s8 target_y, u8 *best_x, u8 *best_y, Position *positions,
                         s32 count, Position *tiles);
extern s32 func_080BE5F4(PositionSearch *search, s8 x, s8 y, s8 target_x,
                         s8 target_y, Position *positions);

static inline u8 tile_is_candidate(u8 *map, s8 x, s8 y)
{
    if (x >= 0 && y >= 0 && x <= 15 && y <= 15 &&
        (*(map + (y << 4) + x) & ~0x80) == 2)
        return 1;
    return 0;
}

static inline u8 tile_is_open(u8 *map, s8 x, s8 y)
{
    if (x < 0 || y < 0 || x > 15 || y > 15 || (*(map + (y << 4) + x) & 0x80))
        return 0;
    return 1;
}

static inline s32 score_position(PositionSearch *search, s8 x, s8 y,
                                 u8 *end_x, u8 *end_y, Position *positions)
{
    RangeRequest request;
    u16 entries[2];
    s32 count;

    func_0812F0D8(search->actor->unit, entries);
    request.unit = search->actor->unit;
    request.action_id = search->action;
    request.equipment_id = entries[0];
    request.x = x;
    request.y = y;
    request.end_x = x;
    request.end_y = y;
    count = func_080B4A1C(&request, 0, 0, (u32 *)positions);
    return func_080BE8E0(search, x, y, x, y, end_x, end_y, positions,
                         count, positions + count);
}

u32 CoreRegion30_000BEAC8(PositionSearch *search, void *work)
{
    switch (search->status) {
    case 0:
    case 1: {
        Group *group;
        u16 entries[2];
        s32 i;

        if (!(u8)func_080BDF9C(search))
            return 0;
        if (search->status == 0)
            group = search->group;
        else
            group = search->other_group;
        func_0812F0D8(search->actor->unit, entries);
        for (i = 0; i < group->count; i++) {
            BattleUnit *owner = group->entries[i].owner;

            if (owner != search->target)
                func_080BE1F4(search, work, group, owner->unit->x, owner->unit->y,
                              entries[0], search->status != 0, search->positions);
        }
        if (search->status == 1) {
            search->status = 2;
            SCAN(search).best_distance = (-2147483647 - 1);
            SCAN(search).best_score = -1;
        } else {
            search->status = 1;
        }
        break;
    }
    case 2: {
        s32 scanning = 1;

        do {
            u8 allow;
            u32 next;

            if (search->flags & 4) {
                u16 position = *(u16 *)&search->actor->unit->x;

                allow = 0;
                if (position == SCAN(search).cursor.pair)
                    allow = 1;
            } else {
                allow = 1;
            }
            if (tile_is_candidate(search->map, CURSOR_X(search), CURSOR_Y(search)) &&
                allow && tile_is_open(search->map, CURSOR_X(search), CURSOR_Y(search))) {
                s32 distance = func_080BE3B8(search, CURSOR_X(search), CURSOR_Y(search));

                scanning = 0;
                if (SCAN(search).best_distance < distance) {
                    u8 end_x = CURSOR_X(search);
                    u8 end_y = CURSOR_Y(search);
                    s32 score = score_position(search, CURSOR_X(search), CURSOR_Y(search),
                                               &end_x, &end_y, search->positions);

                    if (score > SCAN(search).best_score) {
                        search->has_position = 1;
                        search->start_x = CURSOR_X(search);
                        search->start_y = CURSOR_Y(search);
                        search->end_x = end_x;
                        search->end_y = end_y;
                        SCAN(search).best_distance = distance;
                        SCAN(search).best_score = score;
                    }
                }
            }
            next = CURSOR_X(search) + 1;
            CURSOR_X(search) = next;
            if ((u8)next > 15) {
                CURSOR_X(search) = 0;
                next = CURSOR_Y(search) + 1;
                CURSOR_Y(search) = next;
                if ((u8)next > 15) {
                    if (search->has_position == 1)
                        return 0;
                    search->status = 3;
                    CURSOR_X(search) = 0;
                    CURSOR_Y(search) = 0;
                    SCAN(search).best_distance = (-2147483647 - 1);
                    return 1;
                }
            }
        } while (scanning);
        break;
    }
    case 3: {
        u16 entries[2];
        s32 scanning;

        func_0812F0D8(search->actor->unit, entries);
        scanning = 1;
        do {
            u8 allow;
            u32 next;

            if (search->flags & 4) {
                u16 position = *(u16 *)&search->actor->unit->x;

                allow = 0;
                if (position == SCAN(search).cursor.pair)
                    allow = 1;
            } else {
                allow = 1;
            }
            if (tile_is_candidate(search->map, CURSOR_X(search), CURSOR_Y(search)) &&
                allow && tile_is_open(search->map, CURSOR_X(search), CURSOR_Y(search)) &&
                func_080BE5F4(search, CURSOR_X(search), CURSOR_Y(search),
                              CURSOR_X(search), CURSOR_Y(search), search->positions) >= 0) {
                s32 distance = func_080BE3B8(search, CURSOR_X(search), CURSOR_Y(search));

                if (SCAN(search).best_distance < distance) {
                    SCAN(search).best_distance = distance;
                    search->has_position = 1;
                    search->start_x = CURSOR_X(search);
                    search->start_y = CURSOR_Y(search);
                    search->end_x = CURSOR_X(search);
                    search->end_y = CURSOR_Y(search);
                }
            }
            next = CURSOR_X(search) + 1;
            CURSOR_X(search) = next;
            if ((u8)next > 15) {
                CURSOR_X(search) = 0;
                next = CURSOR_Y(search) + 1;
                CURSOR_Y(search) = next;
                if ((u8)next > 15) {
                    search->status = 3;
                    CURSOR_X(search) = 0;
                    CURSOR_Y(search) = 0;
                    SCAN(search).best_distance = 0;
                    return 0;
                }
            }
        } while (scanning);
        break;
    }
    }
    return 1;
}
