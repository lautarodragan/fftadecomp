typedef unsigned char u8;
typedef unsigned int u32;
struct BattleChoiceContext { u8 bytes00[24]; void *unit; };
extern struct BattleChoiceContext *BattleChoice;
extern u32 UnitStateECBit0(void *unit);
extern u32 UnitStateE9HasBit0(void *unit);
extern u32 IsAbilityAvailable(void *unit,u32 ability);

static inline u32 InlineIsAbilityAvailable(void * arg0)
{
    return IsAbilityAvailable(arg0, 26);
}

static inline u32 InlineUnitStateE9HasBit0(void * arg0)
{
    return UnitStateE9HasBit0(arg0);
}

static inline u32 InlineUnitStateECBit0(void * arg0)
{
    return UnitStateECBit0(arg0);
}

u32 CanUseBattleChoice(u32 incoming)
{
 u8 choice=incoming;
 incoming = (u8)incoming;
 choice = incoming;
 if ((u8)UnitStateECBit0(BattleChoice->unit)) {
reject:
  return 0;
 }
 if (!(u8)UnitStateE9HasBit0(BattleChoice->unit)) goto accept;
 if (incoming ==1) goto accept;
 if ((u8)incoming !=21) goto reject;
 return (u8)InlineIsAbilityAvailable(BattleChoice->unit);
accept:
 return 1;
}
