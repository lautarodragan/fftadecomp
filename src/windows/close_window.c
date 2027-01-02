/* 0x08017508 CloseWindow */
#include "windows/window.h"

extern void StartWindowClosing(Window *window);

/* Then pass UpdateWindow to StartVBlankJob. */
void CloseWindow(Window *window, u32 motion)
{
    window->motion = motion;
    StartWindowClosing(window);
}
