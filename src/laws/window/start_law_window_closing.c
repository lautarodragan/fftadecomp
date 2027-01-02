/* 0x0802E070 StartLawWindowClosing */
#include "laws/functions.h"
#include "laws/law_window.h"

void StartLawWindowClosing(void)
{
    LawWindow *window = gLawWindow;

    window->slide_row = window->rows_to_slide;
}
