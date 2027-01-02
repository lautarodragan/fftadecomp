/* 0x08035E04 UpdateLawSetAndDay */
#include "laws/functions.h"

typedef int s32;

struct ProgressionRuntimeContext { u8 unknown_000[0x4dd]; u8 laws_per_day; };

extern u8 GetGameFlag(u16 flag);
extern s32 SignedModulo(s32 dividend, s32 divisor);
extern struct ProgressionRuntimeContext *gContextPointer_03002810
    __asm__("Import_08035E04_ContextPointer");

/* Called on the world map when a day passes. New laws come with the story, and with
 * every new set the card trader gets other cards. */
void UpdateLawSetAndDay(void)
{
    u8 old_set = gGame.law_set;
    u8 second_law;

    if (GetGameFlag(0x211))
        gContextPointer_03002810->laws_per_day = 3;
    else if (GetGameFlag(0x206))
        gContextPointer_03002810->laws_per_day = 2;
    else
        gContextPointer_03002810->laws_per_day = 1;

    if (GetGameFlag(54))
        gGame.law_set = 6;
    else if (GetGameFlag(0x215))
        gGame.law_set = 5;
    else if (GetGameFlag(0x211))
        gGame.law_set = 4;
    else if (GetGameFlag(0x20C))
        gGame.law_set = 3;
    else if (GetGameFlag(0x209))
        gGame.law_set = 2;
    else {
        second_law = GetGameFlag(0x206);
        if (second_law)
            gGame.law_set = 1;
        else
            gGame.law_set = second_law;
    }
    gGame.law_day = SignedModulo(gGame.day - 1, DAYS_PER_LAW_SET);
    if (old_set != gGame.law_set)
        RestockCardTrader();
}
