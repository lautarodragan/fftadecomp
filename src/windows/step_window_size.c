/* 0x08016B50 StepWindowSize */
#include "windows/window.h"

void StepWindowSize(Window *window)
{
    if (window->drawn_height < window->target_height) {
        window->drawn_height += window->height_step;
        if (window->drawn_height > window->target_height)
            window->drawn_height = window->target_height;
    } else {
        window->drawn_height -= window->height_step;
        if (window->drawn_height < window->target_height)
            window->drawn_height = window->target_height;
    }
    if (window->drawn_width < window->target_width) {
        window->drawn_width += window->width_step;
        if (window->drawn_width > window->target_width)
            window->drawn_width = window->target_width;
    } else {
        window->drawn_width -= window->width_step;
        if (window->drawn_width < window->target_width)
            window->drawn_width = window->target_width;
    }
}
