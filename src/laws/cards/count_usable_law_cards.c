/* 0x0802E338 CountUsableLawCards */
#include "laws/functions.h"
#include "laws/law_window.h"

struct BattleActor {
    Unit *unit;
    u8 unknown_04[44];
    u32 flags;
};

#define FLAG_LAW_CARDS_UNLOCKED 0x207

extern struct BattleActor *GetContentContextPointerAt4(void);
extern void *GetContentConsumerContext(void);
extern u8 GetGameFlag(u32 flag);
extern void *FindContentEntryWithUnitFlag12(void *battle);
extern u8 UnitField27HasBit15(const Unit *unit);
extern u8 Predicate8260(const Unit *unit);
extern int CheckContextUnit(void *battle, const Unit *unit);
extern u8 CheckOption(int option);

/* The number of cards carried, or 0 when the unit at turn may not use one now. */
u32 CountUsableLawCards(void)
{
    struct BattleActor *actor = GetContentContextPointerAt4();
    int i;

    if (!GetGameFlag(FLAG_LAW_CARDS_UNLOCKED))
        goto unavailable;
    for (i = 0; i < gGame.battle.law_slots; i++) {
        switch (gGame.battle.laws[i]) {
        case LAW_NONE:
            break;
        case LAW_CARDS:
            goto unavailable;
        }
    }
    if (!FindContentEntryWithUnitFlag12(GetContentConsumerContext()))
        goto unavailable;
    if (UnitField27HasBit15(actor->unit))
        goto unavailable;
    if (Predicate8260(actor->unit))
        goto unavailable;
    if (actor->flags & 0x8000)
        goto unavailable;
    if (CheckContextUnit(GetContentConsumerContext(), actor->unit))
        goto unavailable;
    if (CheckOption(1))
        goto unavailable;
    return gLawWindow->card_count;
unavailable:
    return 0;
}
