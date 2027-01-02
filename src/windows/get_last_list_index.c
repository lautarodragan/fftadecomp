/* 0x08017BE8 GetLastListIndex */
#include "windows/window.h"

s16 GetLastListIndex(const List *list)
{
    return (s16)(list->row_count - 1);
}
