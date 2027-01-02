/* 0x080006D0 BeginVBlankTransfers */
#include "graphics/display.h"

/* Force blank and mask display interrupts while frame work is in progress. */
void BeginVBlankTransfers(void)
{
    gSavedDisplayControl = *(volatile u16 *)0x04000000;
    *(volatile u16 *)0x04000000 = 0x80;
    gInterruptEnable = gInterrupts.enabled & 0xfff8;
    *(volatile u16 *)0x04000200 = gInterruptEnable;
}
