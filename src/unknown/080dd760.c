#include "engine/tasks/task_tree.h"

typedef signed short s16;
typedef signed int s32;
struct ActorRecordReference { void *actor; };
extern void ProjectDefinitionActorPosition(void *,u16 *,u16 *);
extern void CopyDefinitionRecordCoordinates(void *,u16 *,u16 *,u16 *);
extern void ApplyActorDefaultDirection(void *);
extern void ApplyDefinitionRecordCurrentValue(void *,u16);

void *ProjectActorAndApplyValue(void *record,
    u16 *x,u16 *y,u16 *z,u16 value)
{
    s32 signed_value;
    u32 shifted_value;
    record = record != 0 ? ((struct ActorRecordReference *)record)->actor : 0;
    if (z == 0)
        ProjectDefinitionActorPosition(record,x,y);
    else
        CopyDefinitionRecordCoordinates(record,x,y,z);
    shifted_value = (u32)value << 16;
    signed_value = (s32)shifted_value >> 16;
    if (signed_value != -1) {
        if (signed_value == -2)
            ApplyActorDefaultDirection(record);
        else
            ApplyDefinitionRecordCurrentValue(record,shifted_value >> 16);
    }
    return record;
}
