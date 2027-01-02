/* 0x08011120 SetSpriteFlipY */
#include "engine/tasks/task_tree.h"

void SetSpriteFlipY(void *object,u8 option)
{
    ((u8 *)object)[41] = option;
}
