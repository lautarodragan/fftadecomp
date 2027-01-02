typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef struct {u16 actor[2];u16 target[2];} EquipmentOutputs;
u32 GetEquipmentItemsForUnit(void *,u16 *) __asm__("ReactionPolicyCall_0812E55C");
u32 IsUnitStateEABit5Set(void *) __asm__("RetailCall_080cdaac");
u32 IsUnitStateE8Bit7Set(void *) __asm__("RetailCall_080cd944");
u32 UnitStateE8HasBit1(void *) __asm__("RetailCall_080cd8b4");
u32 IsUnitStateE8Bit3Set(void *) __asm__("RetailCall_080cd8e4");
u32 IsUnitStateE8Bit2Set(void *) __asm__("RetailCall_080cd8cc");
u32 GetAbilityProperty(u32,u32) __asm__("BattleRecordProperty_080CCD50");
u32 TestActionSimulationFeasible(void *,void *,u32) __asm__("ReactionPolicyCall_081306E0");
s32 EvaluateBattleActionEffectValue(void *,void *,u32,u32,u32,u32) __asm__("RetailCall_08130200");
u32 UnitField27HasBit15(void *) __asm__("RetailCall_080c8240");
u32 GetItemProperty(u32,u32) __asm__("RetailCall_080ca7a4");
s32 EvaluateBattleTargetGeometry(void *,u8,u8,u8,u8,u16,u8) __asm__("ReactionPolicyCall_0812E1A8");
u32 ReadUnitField(void *,u32) __asm__("RetailCall_080c7ea4");


#define UNIT_X(unit) (((u8 *)(unit))[246])
#define UNIT_Y(unit) (((u8 *)(unit))[247])

/* The two held items of a unit, stored at items. */
static inline void ReadHeldItems(void *unit, u16 *items)
{
 GetEquipmentItemsForUnit(unit, items);
}

u32 CanApplyBattleReaction(void *actor, void *target, u16 action, u16 reaction)
{
 u16 actor_items[2];
 u16 target_items[2];

 if (actor == target)
  return 0;
 ReadHeldItems(actor, actor_items);
 ReadHeldItems(target, target_items);
 if (action == 0x109)
  return 0;
 switch (reaction) {
 case 1:
 case 2:
 case 3:
  if ((u8)IsUnitStateEABit5Set(target) && reaction == 2)
   break;
  if ((u8)IsUnitStateE8Bit7Set(target) && reaction == 3)
   break;
  if ((u8)UnitStateE8HasBit1(target) && reaction == 1)
   break;
  if (action != 0 && GetAbilityProperty(action, 17) != 0)
   break;
  if (!(u8)TestActionSimulationFeasible(actor, target, action))
   break;
  if (action == 0x120 || EvaluateBattleActionEffectValue(actor, target, action, actor_items[0], 0, 2) > 0)
   return 1;
  break;
 case 4: {
  u32 actor_status;
  u32 target_status;

  if (action == 0)
   break;
  actor_status = UnitField27HasBit15(actor);
  target_status = UnitField27HasBit15(target);
  if ((u8)actor_status == (u8)target_status)
   break;
  if (GetAbilityProperty(action, 27) == 0)
   break;
  return 1;
 }
 case 5:
  if (action != 0)
   break;
  return 1;
 case 6: {
  u8 category;

  if (actor_items[0] == 0)
   return 0;
  category = GetItemProperty(actor_items[0], 3);
  if (category != 13 && category != 14)
   return 0;
  if (action == 0)
   return 1;
  if (GetAbilityProperty(action, 3) == 0)
   return 0;
  if (GetAbilityProperty(action, 17) != 0)
   return 0;
  return 1;
 }
 case 7:
  if (action != 0)
   break;
  if (EvaluateBattleTargetGeometry(target, UNIT_X(target), UNIT_Y(target), UNIT_X(actor), UNIT_Y(actor), target_items[0], 1) == 0)
   break;
  return 1;
 case 8:
 case 10:
  if (action != 0) {
   if (GetAbilityProperty(action, 29) == 0)
    break;
   if (GetAbilityProperty(action, 17) != 0)
    break;
  }
  if (actor == target)
   break;
  if (EvaluateBattleTargetGeometry(target, UNIT_X(target), UNIT_Y(target), UNIT_X(actor), UNIT_Y(actor), target_items[0], 1) == 0)
   break;
  return 1;
 case 9:
  if (action != 0)
   break;
  if (GetItemProperty(actor_items[0], 3) - 13 > 1)
   break;
  if (EvaluateBattleTargetGeometry(target, UNIT_X(target), UNIT_Y(target), UNIT_X(actor), UNIT_Y(actor), actor_items[0], 1) == 0)
   break;
  return 1;
 case 11:
  if (action == 0)
   break;
  if (GetAbilityProperty(action, 17) != 0)
   break;
  if (GetAbilityProperty(action, 26) == 0)
   break;
  return 1;
 case 12:
  if (action != 0) {
   if (GetAbilityProperty(action, 29) == 0)
    break;
   if (GetAbilityProperty(action, 17) != 0)
    break;
  }
  if (!(u8)TestActionSimulationFeasible(actor, target, action))
   break;
  if (EvaluateBattleActionEffectValue(actor, target, action, actor_items[0], 0, 2) <= 0)
   break;
  if ((u8)IsUnitStateE8Bit2Set(target))
   break;
  return 1;
 case 13:
  if (ReadUnitField(target, 21) == 0)
   break;
  if (EvaluateBattleActionEffectValue(actor, target, action, actor_items[0], 0, 2) <= 0)
   break;
  if (action == 0)
   return 1;
  if (GetAbilityProperty(action, 17) != 0)
   break;
  if (!(u8)TestActionSimulationFeasible(actor, target, action))
   break;
  return 1;
 case 14:
  if ((u8)IsUnitStateE8Bit3Set(target))
   break;
  if (!(u8)TestActionSimulationFeasible(actor, target, action))
   break;
  if (EvaluateBattleActionEffectValue(actor, target, action, actor_items[0], 0, 2) <= 0)
   break;
  if (action != 0 && GetAbilityProperty(action, 17) != 0)
   break;
  return 1;
 case 15:
  if (action == 0)
   break;
  if (GetAbilityProperty(action, 28) == 0)
   break;
  if (GetAbilityProperty(action, 17) != 0)
   break;
  return 1;
 }
 return 0;
}
