#include "ffta/unsigned_types.h"
struct Resource {u8 unknown0[20];u16 flags;u8 unknown22[6];u8 list;u8 mode;u8 unknown30[26];struct Resource *previous,*next;};
extern struct Resource *gDrawnSprites;
extern struct Resource *gSpriteList0;
extern struct Resource *gSpriteList1;
extern struct Resource *gSpriteList3;
extern void ReconcileDefinitionResource(struct Resource*);

static inline u8 IsResourceDirect(struct Resource *resource)
{
    if (resource->mode == 0)
        return 1;
    if (resource->mode == 1 || (resource->flags & 128))
        return 1;
    return 0;
}

static inline void UnlinkResource(struct Resource *resource)
{
    struct Resource **head = 0;
    struct Resource *previous;
    struct Resource *next;

    switch (resource->list) {
    case 0: head = &gSpriteList0; break;
    case 1: head = &gSpriteList1; break;
    case 2: head = &gDrawnSprites; break;
    case 3: head = &gSpriteList3; break;
    }
    previous = resource->previous;
    next = resource->next;
    if (previous)
        previous->next = next;
    else
        *head = next;
    if (next)
        next->previous = previous;
}

void SetDefinitionResourceDetached(void*,u8) __asm__("Source52_00010884");
void SetDefinitionResourceDetached(void *pointer,u8 detached)
{
    struct Resource *resource = pointer;

    if (detached) {
        if (IsResourceDirect(resource))
            return;
        resource->flags |= 128;
    } else {
        if (!IsResourceDirect(resource))
            return;
        resource->flags &= 0xff7f;
    }
    UnlinkResource(resource);
    ReconcileDefinitionResource(resource);
}
