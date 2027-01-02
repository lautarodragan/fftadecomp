/* Source reuse: shubshub/fftadecomp aac1e1343862fc1cfc96148120ca2c6e1336334b, src/08133758.c; original notices retained, no additional license grant. */
/* 0x08133758 EffectRemoveYellowCard */
#include "game/state.h"

typedef struct {
    u32 unknown_00;
    Unit *unit;
    u8 unknown_08[0x1E];
    u16 flags;              /* 0x10: only asked */
} EffectContext;

extern void (*const gClearBytes[])(void *destination, u32 size) __asm__("g_callbacks_0836D4B8");
extern u8 UnitHasYellowCard(Unit *unit) __asm__("func_080C832C");
extern u8 ReadSaveByte(u16 index) __asm__("func_080C95A8");

void EffectRemoveYellowCard(EffectContext *context)
{
    int i;

    if (!(context->flags & 0x10) && UnitHasYellowCard(context->unit)) {
        context->unit->flags &= ~UNIT_FLAG_YELLOW_CARD;
        for (i = 0; i < VIOLATIONS_MAX; i++) {
            if (gGame.battle.violations[i].unit_id == context->unit->violation_id) {
                gClearBytes[0](&gGame.battle.violations[i], sizeof(LawViolation));
                if (context->unit->yellow_cards != 0 && ReadSaveByte(13) != 1)
                    context->unit->yellow_cards--;
                return;
            }
        }
    }
}
