/* 0x08016E1C SetWindowLabels */
#include "windows/window.h"

void SetWindowLabels(Window *window, u8 first, u8 second)
{
    if (first == 0 && second == 0) {
        window->state &= 0xFF & ~WINDOW_LABELED;
    } else {
        window->state |= WINDOW_LABELED;
        window->first_label = first;
        window->second_label = second;
    }
}
