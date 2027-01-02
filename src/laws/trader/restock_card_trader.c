/* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/080CBF34.c; SHA256 8b2e6399a6b5c64df85e808b4d83c3bec12e6aa3c9df58268e6930696e1ccc4e; original notices retained. Local adaptation: hex dump removed from a comment. */
/* 0x080CBF34 RestockCardTrader */
#include "laws/functions.h"

typedef short s16;

typedef struct {
    u8 law_set;
    u8 unknown_001[0xEF9];
    u8 stock[20];
} TraderState;

extern u8 gEwram[] __asm__("g_state_02000000");
/* gGame.law_set and gGame.card_trader_stock. The ROM loads the address of the first
 * in each arm and reaches the stock from it, which gGame does not reproduce. */
#define TRADER ((TraderState *)(gEwram + 0x1F6A))

extern u8 gCardTraderPool[][58];
extern u32 NextRandom15(void) __asm__("func_08002804");

/* Draws from columns [base, base + range) of the row until there is a card. */
#define DRAW_CARD(place, range, base)                                   \
    do {                                                                \
        *(place) = gCardTraderPool[TRADER->law_set]                     \
            [(s16)((s16)NextRandom15() % (range)) + (base)];            \
    } while (*(place) == 0)

/* 10 to 20 new cards: 65 % common, 25 % and 5 % rarer, and 5 % the rarest. */
void RestockCardTrader(void)
{
    u8 count;
    u8 i;
    u8 roll;
    const Law *law;

    count = (s16)NextRandom15() % 11 + 10;
    for (i = 0; i < 20; i++) {
        if (i < count) {
            roll = (s16)NextRandom15() % 100;
            if (roll <= 64)
                DRAW_CARD(&TRADER->stock[i], 20, 0);
            else if (roll <= 89)
                DRAW_CARD(&TRADER->stock[i], 20, 20);
            else if (roll <= 94)
                DRAW_CARD(&TRADER->stock[i], 5, 40);
            else
                TRADER->stock[i] = gCardTraderPool[TRADER->law_set][45];

            /* Turn a law into its antilaw card, if it has one. */
            law = &gLaws[TRADER->stock[i]];
            if (TRADER->stock[i] <= LAW_LAST) {
                if ((law->card_sources & (LAW_CARD_EXISTS | ANTILAW_CARD_EXISTS))
                        == (LAW_CARD_EXISTS | ANTILAW_CARD_EXISTS)) {
                    if ((s16)((s16)NextRandom15() % 2) == 1)
                        TRADER->stock[i] += ANTILAW_OF_LAW;
                } else if (!(law->card_sources & LAW_CARD_EXISTS)) {
                    TRADER->stock[i] += ANTILAW_OF_LAW;
                }
            }
        } else {
            TRADER->stock[i] = 0;
        }
    }
}
