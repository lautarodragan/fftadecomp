/* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080CC218.c; SHA256 a4d1d24e65f043af0ade73cec8665d3bf5e5165865da68ebd1140e829ba0b3e4; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */
/* 0x080CC218 GetLawCardTradeValue */
#include "laws/functions.h"

#define TRADE_CATEGORY_GRADE_CARDS 9

/* Twice the grade; the trader pays double for the category he likes most, and
 * asks half for the second. Cards 0xAB and up count twice. */
u8 GetLawCardTradeValue(u16 card)
{
    u8 value;
    u16 law;

    if (card > ANTILAW_OF_LAW_LAST) {
        value = gGradeCards[card - ANTILAW_OF_LAW_LAST - 1].grade << 2;
        if (gGame.card_trader_likes[0] == TRADE_CATEGORY_GRADE_CARDS)
            value = gGradeCards[card - ANTILAW_OF_LAW_LAST - 1].grade << 3;
        else if (gGame.card_trader_likes[1] == TRADE_CATEGORY_GRADE_CARDS)
            value = gGradeCards[card - ANTILAW_OF_LAW_LAST - 1].grade << 1;
        return value;
    }

    law = card > LAW_LAST ? card - ANTILAW_OF_LAW : card;
    value = gLaws[law].grade << 1;
    if (gLaws[law].trade_category == gGame.card_trader_likes[0])
        value = gLaws[law].grade << 2;
    else if (gLaws[law].trade_category == gGame.card_trader_likes[1])
        value = gLaws[law].grade;
    return value;
}
