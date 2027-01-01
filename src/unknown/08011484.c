#include "engine/tasks/task_tree.h"

typedef signed short s16;

struct DefinitionObject {
    u8 state;
    u8 unknown_01[27];
    u8 group;
    u8 unknown_1d[11];
    u8 option;
    u8 unknown_29[7];
    signed char sort_key;
    u8 unknown_31[7];
    struct DefinitionObject *previous;
    struct DefinitionObject *next;
};
typedef char DefinitionObjectMustBe64Bytes[sizeof(struct DefinitionObject)==64?1:-1];
extern struct DefinitionObject *gDefinitionObjectList0;
extern struct DefinitionObject *gDefinitionObjectList1;
extern struct DefinitionObject *gDefinitionObjectList2;
extern struct DefinitionObject *gDefinitionObjectList3;
static inline u8 IsDefinitionObjectFinished(struct DefinitionObject *object)
{
    if (object->state == 2)
        return 1;
    return 0;
}

static inline void ReleaseDefinitionObject(void *pointer)
{
    struct DefinitionObject *object = pointer;
    struct DefinitionObject **head = 0;
    struct DefinitionObject *previous;
    struct DefinitionObject *next;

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
    object->state = 0;
}

struct DefinitionObject *PollAndReleaseDefinitionObject(struct DefinitionObject *object)
{
    if (object != 0 && IsDefinitionObjectFinished(object)) {
        ReleaseDefinitionObject(object);
        return 0;
    }
    return object;
}
