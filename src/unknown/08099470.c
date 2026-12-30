#ifndef BATTLE_ELIGIBLE_UNIT_FLAG_INTERFACES_H
#define BATTLE_ELIGIBLE_UNIT_FLAG_INTERFACES_H
typedef unsigned char u8;
struct BattleContext;
struct BattleUnit;
struct BattleNode { struct BattleUnit *unit; };
extern struct BattleNode *SelectEligibleContextListNode(const struct BattleContext *,struct BattleUnit **);
extern void SetUnitStateEABit3(struct BattleUnit *,u8 enabled);

#endif


/* Selection consumes the existing context and referenced unit; each returned
 * node supplies the unit whose EA bit3 is cleared before selecting again. */
void ClearEligibleUnitsStateEABit3(const struct BattleContext *context,
                                  struct BattleUnit **selected_unit)
{
    const struct BattleContext *saved_context = context;
    struct BattleUnit **saved_selection;
    struct BattleNode *node;
    saved_selection = selected_unit;
    while ((node = SelectEligibleContextListNode(saved_context,saved_selection)) != 0)
        SetUnitStateEABit3(node->unit,0);
}
