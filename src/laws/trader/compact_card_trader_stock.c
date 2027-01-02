/* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080CC300.c; SHA256 b978f04ded71cb920cb7185aaf6d22b8f2365f6ae7903269485f2e63a644a4c3; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */
/* 0x080CC300 CompactCardTraderStock */
#include "laws/functions.h"

void CompactCardTraderStock(void)
{
    u8 i;
    u8 next;

    for (i = 0; i < 20; i++) {
        if (gGame.card_trader_stock[i] == 0) {
            for (next = i + 1; next < 20; next++) {
                if (gGame.card_trader_stock[next] != 0) {
                    gGame.card_trader_stock[i] = gGame.card_trader_stock[next];
                    gGame.card_trader_stock[next] = 0;
                    break;
                }
            }
        }
    }
}
