/* 0x080111A8 SetSpriteFlicker */
#include "engine/tasks/task_tree.h"

struct DefinitionResourceFlags {
    u8 unknown_00[20];
    u16 flags;
};
void SetSpriteFlicker(struct DefinitionResourceFlags *,u8);
void SetSpriteFlicker(struct DefinitionResourceFlags *resource,u8 enabled)
{
    if (enabled!=0)
        resource->flags|=8;
    else
        resource->flags&=0xfff7;
}
