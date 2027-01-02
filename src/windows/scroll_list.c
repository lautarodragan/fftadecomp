/* 0x08017884 ScrollList */
#include "windows/window.h"

void ScrollList(List *list, u16 key)
{
    u32 line = StepList(list, key);

    if ((s16)line >= 0)
        DrawList(list, (u16)line);
}
