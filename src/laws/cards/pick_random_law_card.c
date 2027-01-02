/* Source reuse: shubshub/fftadecomp a36df49823c136dff16ff4dca748caa6d83a113d, src/080D21A8.c; original notices retained, no additional license grant. */
/* 0x080D21A8 PickRandomLawCard */
#include "laws/functions.h"

typedef short s16;
typedef int s32;

extern u8 GetGameFlag(u16 flag) __asm__("func_080C9540");
extern u32 NextRandom15(void) __asm__("func_08002804");

/* Any card for a law of the sets that the story has reached, each as likely: per
 * set one antilaw card for a grade, and the law and antilaw cards that exist. */
u16 PickRandomLawCard(void)
{
    s32 last_set;
    s32 count;
    s32 set;
    s32 day;
    s32 selected;
    u16 law;

    last_set = 0;
    if (GetGameFlag(0x206))
        last_set = 1;
    if (GetGameFlag(0x209))
        last_set = 2;
    if (GetGameFlag(0x20C))
        last_set = 3;
    if (GetGameFlag(0x211))
        last_set = 4;
    if (GetGameFlag(0x215))
        last_set = 5;
    if (GetGameFlag(0x21D))
        last_set = 6;

    count = 0;
    for (set = 0; set < last_set + 1; set++) {
        count++;
        for (day = 0; day < DAYS_PER_LAW_SET; day++) {
            law = gDayLaws[set][day];
            if (gLaws[law].card_sources & LAW_CARD_EXISTS)
                count++;
            if (gLaws[law].card_sources & ANTILAW_CARD_EXISTS)
                count++;
        }
    }

    selected = (s16)NextRandom15() % count;
    for (set = 0; set < last_set + 1; set++) {
        if (selected == 0)
            return set + ANTILAW_OF_GRADE + 1;
        selected--;
        for (day = 0; day < DAYS_PER_LAW_SET; day++) {
            law = gDayLaws[set][day];
            if (gLaws[law].card_sources & LAW_CARD_EXISTS) {
                if (selected == 0)
                    return law;
                selected--;
            }
            if (gLaws[law].card_sources & ANTILAW_CARD_EXISTS) {
                if (selected == 0)
                    return law + ANTILAW_OF_LAW;
                selected--;
            }
        }
    }
    return 0;
}
