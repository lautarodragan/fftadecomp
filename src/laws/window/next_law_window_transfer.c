/* 0x0802DFCC NextLawWindowTransfer */
#include "laws/functions.h"
#include "laws/law_window.h"

void *NextLawWindowTransfer(void)
{
    u8 index = gLawWindow->next_transfer++;
    u8 *transfer = gLawWindow->transfers[index];

    gLawWindow->next_transfer &= 15;
    return transfer;
}
