/* 0x081337F4 EffectGiveYellowCard */
#include "laws/functions.h"
typedef short s16;
typedef int s32;

typedef struct {
    void *actor;
    Unit *unit;
    u8 unknown_08[30];
    u16 flags;              /* 0x10: only asked, 0x100: no effect */
} EffectContext;

extern u32 RandomWord(void) __asm__("IP03_RandomWord");
extern s32 SignedRemainder(s32, s32) __asm__("IT03_SignedRemainder");
extern u32 ReadSaveByte(u32 index) __asm__("IP03_ReadProgressionField");

/* A yellow card for a law in force, chosen at random. */
void EffectGiveYellowCard(EffectContext *context)
{
    Game *game;
    u8 *law_count;
    u32 unit_id;
    s32 slot;

    if (context->flags & 0x10)
        return;
    game = &gGame;
    law_count = &game->battle.law_count;
    if (*law_count == 0) {
        context->flags |= 0x100;
        return;
    }
    context->unit->flags |= UNIT_FLAG_YELLOW_CARD;
    unit_id = context->unit->violation_id;
    slot = (s16)RandomWord();
    slot = SignedRemainder(slot, *law_count);
    RecordLawViolation(unit_id, (u8)game->battle.laws[slot], 0);
    if (context->unit->yellow_cards <= 8) {
        if ((u8)ReadSaveByte(13) != 1)
            ++context->unit->yellow_cards;
    }
}
