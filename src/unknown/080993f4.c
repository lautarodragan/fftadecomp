typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef u32 (*NodeVisitor)(void *, void *);
struct RegistryWorkSlot { void *buffer; u8 unknown_04[12]; };
struct BattleActionRegistry {
    void *pool;
    void *allocation_04;
    void *queue;
    void *allocation_0c;
    void *entities;
    void *container_14;
    void *container_18;
    void *battle_object;
    void *allocation_20;
    u8 unknown_024[880];
    struct RegistryWorkSlot work_slots[2];
};
extern void ReleaseManagedTaskWorkBuffer(void *);
extern void FreeMemory(void *, void *);
extern void *DestroyActorQueueLists(void *);
extern void DisposeHeap(void *);
extern void *DestroyTreeContainer(void *);
extern void VisitLinkedNodes(void *, NodeVisitor, void *);
extern u32 ReleaseRegistryNodePayload(void *, void *);
extern void FreePathSearch(void *);

void *ReleaseBattleActionRegistry(struct BattleActionRegistry *input)
    __asm__("CoreDependency29_000993F4");
void *ReleaseBattleActionRegistry(struct BattleActionRegistry *context)
{
    void *pool;
    s32 index;

    for (index = 0; index < 2; index++)
        ReleaseManagedTaskWorkBuffer(context->work_slots[index].buffer);
    FreeMemory(context->pool, context->allocation_20);
    pool = DestroyActorQueueLists(context->queue);
    DisposeHeap(pool);
    FreeMemory(context->pool, context->allocation_04);
    DestroyTreeContainer(context->container_18);
    DestroyTreeContainer(context->container_14);
    VisitLinkedNodes(context->entities, ReleaseRegistryNodePayload, context);
    pool = DestroyTreeContainer(context->entities);
    DisposeHeap(pool);
    FreeMemory(context->pool, context->allocation_0c);
    FreePathSearch(context->battle_object);
    pool = context->pool;
    FreeMemory(pool, context);
    return pool;
}
