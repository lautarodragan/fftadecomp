/* 0x0801784C StepList */
#include "windows/window.h"

/* Returns the first visible line, two for each row, or -1 when the list cannot move. */
s32 StepList(List *list, u32 key_arg)
{
    u16 key = key_arg;

    if (!CanScrollList(list, key))
        return -1;
    if (key == KEY_DOWN)
        list->top_row++;
    else
        list->top_row--;
    return (s16)(list->top_row * 2);
}
