#include "engine/tasks/task_tree.h"
typedef signed short s16;
struct DefinitionPositionObject {
    u8 unknown_00[20];
    u16 flags;
    u8 unknown_16[6];
    u8 group;
    u8 mode;
    s16 x;
    s16 y;
    s16 z;
    u8 unknown_24[20];
    struct DefinitionPositionObject *previous;
    struct DefinitionPositionObject *next;
};
typedef char DefinitionPositionObjectMustBe64Bytes[sizeof(struct DefinitionPositionObject)==64?1:-1];
extern struct DefinitionPositionObject *gDefinitionObjectList0;
extern struct DefinitionPositionObject *gDefinitionObjectList1;
extern struct DefinitionPositionObject *gDefinitionObjectList2;
extern struct DefinitionPositionObject *gDefinitionObjectList3;
extern void ReinsertDefinitionObject(struct DefinitionPositionObject *);

static inline u8 IsDefinitionObjectDirect(struct DefinitionPositionObject *object)
{
    if (object->mode == 0)
        return 1;
    if (object->mode == 1 || (object->flags & 0x80))
        return 1;
    return 0;
}

static inline void UnlinkDefinitionObject(struct DefinitionPositionObject *object)
{
    struct DefinitionPositionObject **head = 0;
    struct DefinitionPositionObject *previous;
    struct DefinitionPositionObject *next;

    switch (object->group) {
    case 0: head = &gDefinitionObjectList0; break;
    case 1: head = &gDefinitionObjectList1; break;
    case 2: head = &gDefinitionObjectList2; break;
    case 3: head = &gDefinitionObjectList3; break;
    }
    previous = object->previous;
    next = object->next;
    if (previous != 0)
        previous->next = next;
    else
        *head = next;
    if (next != 0)
        next->previous = previous;
}

void SetDefinitionResourceCoordinates(void *object_pointer,u16 x,u16 y,u16 z)
{
    struct DefinitionPositionObject *object = object_pointer;
    u32 changed = 0;

    if ((s16)x != object->x || (s16)z != object->z)
        changed = 1;
    object->x = x;
    object->y = y;
    object->z = z;
    if (!IsDefinitionObjectDirect(object) && changed != 0) {
        UnlinkDefinitionObject(object);
        ReinsertDefinitionObject(object);
    }
}
