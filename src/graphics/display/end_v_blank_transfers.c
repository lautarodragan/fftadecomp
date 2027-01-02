/* 0x08000788 EndVBlankTransfers */
#include "graphics/display.h"

/* Restore the display and interrupt register shadows after frame work. */
void EndVBlankTransfers(void)
{
    *(volatile u16 *)0x04000004 = gInterrupts.display_status;
    gInterruptEnable = gInterrupts.enabled;
    *(volatile u16 *)0x04000200 = gInterruptEnable;
    *(volatile u16 *)0x04000000 = gSavedDisplayControl;
}
