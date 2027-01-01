#include "ffta/unsigned_types.h"
typedef signed char s8;
typedef signed int s32;
struct BattleActor;
/* These call-site declarations retain the original full signed projection;
 * the existing implementations consume the low byte of direction. */
extern void ApplyExistingActorVisual(struct BattleActor *, u16, s32, u32);
extern void RefreshExistingActorValues(struct BattleActor *, u16, s32);
static inline void InlineRefreshExistingActorValues(struct BattleActor * arg0, u16 arg1, s8 arg2)
{
    RefreshExistingActorValues(arg0, arg1, arg2);
}

static inline void UpdateActorAction(struct BattleActor *actor, u16 value, s8 direction, u32 automatic)
{
    ApplyExistingActorVisual(actor, value, direction, automatic);
    InlineRefreshExistingActorValues(actor, value, direction);
}

void UpdateBattleActorActionAutomatic(struct BattleActor *actor, u32 value, s32 direction)
{
    UpdateActorAction(actor, value, direction, 1);
}
