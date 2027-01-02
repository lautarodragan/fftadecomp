/* 0x08011198 HideSpriteWhenFinished */
#include "engine/tasks/task_tree.h"
struct DefinitionFlagsPrefix {
    u8 unknown0[20];
    u16 flags;
};
void HideSpriteWhenFinished(struct DefinitionFlagsPrefix *resource)
{
    resource->flags |= 0x100;
}
