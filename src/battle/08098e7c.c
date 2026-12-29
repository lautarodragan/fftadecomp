/* FindUnoccupiedDisplacementPoint: [0x08098E7C, 0x0809906A), 494 bytes,
 * pure C.  Finds the point one step from `target` away from `source`
 * (FindDisplacementDirection/WriteDirectionStep), and accepts it only when
 * the target fails UnitStateEAHasBit3, no node (when the target has one)
 * passes UnitStateEAHasBit3, matches the target's order association and can
 * take a turn, and the point is on the 16x16 grid, unoccupied, usable by
 * the target (and `optional`), both of which have a nonzero
 * ReadEquipmentScaled / 10, and not higher than the target's own point.
 * Then it writes the point to output_x/output_y and returns 1.
 *
 * The previous candidate included an "interfaces.h" lost with the
 * December 7 publication; the views below are recovered from the original
 * field offsets and call targets.  Both node searches are inline helpers
 * with their own NodeSearch: the original uses one stack slot (sp+4) for
 * both and re-reads `found` sp-relative after each call, which is what two
 * inlined locals give (their temporary slot is reused and the address
 * pseudo dies with the helper); one function-scope `search` kept its
 * address in r4 across the first call.  The node scan is an inline helper
 * too (its array follows the search slot), indexed as `&nodes[index]`. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

struct BattleUnit {
    u8 unknown_000[0xF6];
    u8 x;
    u8 y;
    u8 unknown_0F8[0x0C];
    u8 order_association;
};

struct BattleNode {
    struct BattleUnit *unit;
    u8 unknown_04[0x58];
    s16 priority;
};

struct NodeSearch {
    struct BattleUnit *unit;
    u8 x;
    u8 y;
    u8 unknown_06[2];
    struct BattleNode *found;
};

struct BattleContext {
    u8 unknown_00[0x10];
    void *nodes;
};

typedef u32 (*NodeVisitor)(struct BattleNode *, struct NodeSearch *);

extern s8 FindDisplacementDirection(s8 dx, s8 dy) __asm__("func_0809D6BC");
extern void WriteDirectionStep(s8 direction, u8 *dx, u8 *dy) __asm__("func_0809D66C");
extern u8 UnitStateEAHasBit3(struct BattleUnit *unit) __asm__("func_080CDBCC");
extern void VisitLinkedNodes(void *nodes, NodeVisitor visitor, struct NodeSearch *search)
    __asm__("func_080C7CC0");
extern u32 MatchNodeUnit(struct BattleNode *, struct NodeSearch *) __asm__("func_0809AB5C");
extern u32 MatchNodeCoordinates(struct BattleNode *, struct NodeSearch *) __asm__("func_0809ABB0");
extern s32 CollectContextNodes(struct BattleContext *context, struct BattleNode **nodes)
    __asm__("func_08099CDC");
extern u8 ReadUnitCounterE6(struct BattleUnit *unit) __asm__("func_080CE410");
extern u8 CanBattleUnitTakeTurn(struct BattleUnit *unit) __asm__("func_0812E4A8");
extern u32 ReadEquipmentScaled(struct BattleUnit *unit) __asm__("func_080CA3EC");
extern u8 CanUnitOccupyPoint(struct BattleUnit *unit, s32 x, s32 y) __asm__("func_0812E3E8");
extern s32 ReadUnitPointHeight(struct BattleUnit *unit, s32 x, s32 y) __asm__("func_08131BE0");


static inline struct BattleNode *FindUnitNode(struct BattleContext *context, struct BattleUnit *unit)
{
    struct NodeSearch search;

    search.unit = unit;
    search.found = 0;
    VisitLinkedNodes(context->nodes, MatchNodeUnit, &search);
    return search.found;
}

static inline struct BattleNode *FindNodeAt(struct BattleContext *context, s32 x, s32 y)
{
    struct NodeSearch search;

    search.found = 0;
    search.x = x;
    search.y = y;
    VisitLinkedNodes(context->nodes, MatchNodeCoordinates, &search);
    return search.found;
}

static inline struct BattleNode *FindLowestTurnNode(struct BattleContext *context,
    struct BattleNode *target_node)
{
    struct BattleNode *nodes[13];
    s32 count = CollectContextNodes(context, nodes);
    struct BattleNode *lowest = 0;
    s32 minimum = 1024;
    s32 index = 0;
    for (; index < count; ++index) {
        struct BattleNode **slot = &nodes[index];
        if ((*slot)->priority < minimum && (u8)UnitStateEAHasBit3((*slot)->unit)) {
            u8 *association = &target_node->unit->order_association;
            if (*association == ReadUnitCounterE6((*slot)->unit) && (u8)CanBattleUnitTakeTurn((*slot)->unit)) {
                struct BattleNode *selected = *slot;
                minimum = selected->priority;
                lowest = selected;
            }
        }
    }
    return lowest;
}

u32 FindUnoccupiedDisplacementPoint(struct BattleContext *context,
    struct BattleUnit *source, struct BattleUnit *target,
    struct BattleUnit *optional, u8 *output_x, u8 *output_y)
{
    u8 delta[2];
    u8 *target_x = &target->x;
    u8 *target_y;
    u8 *delta_y;
    u8 x_difference;
    u8 y_difference;
    s8 direction;
    u32 proposed_x, proposed_y;
    struct BattleNode *target_node;
    x_difference = *target_x - source->x;
    delta[0] = x_difference;
    target_y = &target->y;
    y_difference = (u8)(*target_y - source->y);
    delta_y = delta + 1;
    *delta_y = y_difference;
    direction = FindDisplacementDirection((s8)delta[0], (s8)y_difference);
    WriteDirectionStep(direction, delta, delta_y);
    proposed_x = (u8)(*target_x + delta[0]);
    proposed_y = (u8)(*target_y + *delta_y);
    if ((u8)UnitStateEAHasBit3(target))
        return 0;
    target_node = FindUnitNode(context, target);
    if (target_node != 0) {
        if (FindLowestTurnNode(context, target_node) != 0)
            return 0;
    }
    {
        s32 x = (s8)proposed_x;
        s32 y;
        s32 destination_height;
        if (x < 0)
            return 0;
        y = (s8)proposed_y;
        if (y < 0 || x > 15 || y > 15)
            return 0;
        if ((u16)(ReadEquipmentScaled(target) / 10) == 0)
            return 0;
        if (FindNodeAt(context, x, y) != 0 || !(u8)CanUnitOccupyPoint(target, x, y))
            return 0;
        destination_height = ReadUnitPointHeight(target, x, y);
        if (destination_height > ReadUnitPointHeight(target, (s8)target->x, (s8)target->y))
            return 0;
        if (optional != 0) {
            if (!(u8)CanUnitOccupyPoint(optional, x, y))
                return 0;
            if ((u16)(ReadEquipmentScaled(optional) / 10) == 0)
                return 0;
        }
    }
    *output_x = proposed_x;
    *output_y = proposed_y;
    return 1;
}
