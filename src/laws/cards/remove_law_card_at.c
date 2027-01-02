/* 0x08038678 RemoveLawCardAt */
#include "laws/functions.h"

void RemoveLawCardAt(u16 place)
{
    gGame.law_cards[place] = 0;
}
