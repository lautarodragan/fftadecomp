/* 0x0801115C SetSpriteVisible */
#include "engine/tasks/task_tree.h"

struct DefinitionResourceFlags {
    u8 unknown_00[20];
    u16 flags;
};
void SetSpriteVisible(struct DefinitionResourceFlags *,u8);
void SetSpriteVisible(struct DefinitionResourceFlags *resource,u8 hidden)
{
    if (hidden!=0)
        resource->flags&=0xfffe;
    else
        resource->flags|=1;
}
