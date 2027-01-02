#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080BE074.c; SHA256 b3ac8bc37b50b5743a8d7433530f36adf43faab2f63b951fc09856475cf875b2; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

/* Complete target [0x080BE074, 0x080BE1F4): 384 bytes, 185 instructions. */

typedef struct {
    u8 unknown_00[0xF6];
    u8 x;
    u8 y;
} PositionedUnit;

typedef struct {
    PositionedUnit *unit;
    u8 unknown_04[0x38];
    void *map;
} UnitReference;

typedef struct {
    UnitReference *actor;
    UnitReference *target;
    u16 unknown_08;
    u16 unit_value;
    u8 unknown_0C[0x1A0];
    u8 start_x;
    u8 start_y;
    u8 end_x;
    u8 end_y;
    u8 unknown_1B0;
    u8 has_position;
    u8 has_candidate;
    u8 candidate_x;
    u8 candidate_y;
    u8 candidate_end_x;
    u8 candidate_end_y;
    u8 unknown_1B7;
    u16 status;
    u8 unknown_1BA[0x5A];
    u8 *map;
    u8 flags;
} PositionSearch;

extern u8 func_081493AC(void *map, u8 x, u8 y);

/* tile_at, tile_is_open and tile_is_candidate are the helpers of
 * src/080BF5A4.c, character for character. */
static inline u8 *tile_at(u8 *map, s8 x, s8 y)
{
    return map + (y << 4) + x;
}

static inline u8 tile_is_open(u8 *map, s8 x, s8 y)
{
    if (x < 0 || y < 0 || x > 15 || y > 15 || (*tile_at(map, x, y) & 0x80)) {
        return 0;
    }
    return 1;
}

static inline u8 tile_is_candidate(u8 *map, s8 x, s8 y)
{
    if (x >= 0 && y >= 0 && x <= 15 && y <= 15 &&
        (*tile_at(map, x, y) & ~0x80) == 2) {
        return 1;
    }
    return 0;
}

/* In bounds and nonzero.  The ROM builds this 0/1 result and tests it again
 * (0x080BE170..0x080BE178), as at the two shared predicates (0x080BE0C2,
 * 0x080BE136), and re-checks the bounds the first predicate already passed. */
static inline u8 tile_is_marked(u8 *map, s8 x, s8 y)
{
    if (x >= 0 && y >= 0 && x <= 15 && y <= 15 && *tile_at(map, x, y) != 0) {
        return 1;
    }
    return 0;
}

u32 func_080BE074(PositionSearch *search, s8 x, s8 y, s8 end_x, s8 end_y)
{
    if (!tile_is_open(search->map, x, y))
        return 0;
    if (search->flags & 4) {
        if (search->actor->unit->x != x || search->actor->unit->y != y)
            return 0;
        return 1;
    }
    if (tile_is_candidate(search->map, x, y))
        return 1;
    if (tile_is_marked(search->map, x, y)) {
        if (search->has_candidate &&
            func_081493AC(search->actor->map, x, y) >=
                func_081493AC(search->actor->map, search->candidate_x,
                              search->candidate_y))
            return 0;
        search->has_candidate = 1;
        search->candidate_x = x;
        search->candidate_y = y;
        search->candidate_end_x = end_x;
        search->candidate_end_y = end_y;
    }
    return 0;
}
