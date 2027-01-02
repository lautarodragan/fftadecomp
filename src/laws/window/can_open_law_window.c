/* 0x0802FB64 CanOpenLawWindow */
#include "laws/functions.h"

extern unsigned int ReadSaveByte13Equals(u8 value) __asm__("CheckCurrentContentMode");

/* Asked when SELECT is pressed before a battle. */
int CanOpenLawWindow(void)
{
    int open;

    if ((u8)ReadSaveByte13Equals(1))            /* link battle */
        return 0;
    open = 0;
    if (gGame.battle.law_slots > 1)             /* the last one is the free slot */
        open = 1;
    return open;
}
