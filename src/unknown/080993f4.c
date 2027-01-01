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
extern void ReleasePoolAllocation(void *, void *);
extern void *DestroyActorQueueLists(void *);
extern void ClearFirstWord(void *);
extern void *DestroyTreeContainer(void *);
extern void VisitLinkedNodes(void *, NodeVisitor, void *);
extern u32 ReleaseRegistryNodePayload(void *, void *);
extern void ClearBattleObjectStateFlag(void *);

void *ReleaseBattleActionRegistry(struct BattleActionRegistry *input)
    __asm__("CoreDependency29_000993F4");
void *ReleaseBattleActionRegistry(struct BattleActionRegistry *context)
{
    void *pool;
    s32 index;

    for (index = 0; index < 2; index++)
        ReleaseManagedTaskWorkBuffer(context->work_slots[index].buffer);
    ReleasePoolAllocation(context->pool, context->allocation_20);
    pool = DestroyActorQueueLists(context->queue);
    ClearFirstWord(pool);
    ReleasePoolAllocation(context->pool, context->allocation_04);
    DestroyTreeContainer(context->container_18);
    DestroyTreeContainer(context->container_14);
    VisitLinkedNodes(context->entities, ReleaseRegistryNodePayload, context);
    pool = DestroyTreeContainer(context->entities);
    ClearFirstWord(pool);
    ReleasePoolAllocation(context->pool, context->allocation_0c);
    ClearBattleObjectStateFlag(context->battle_object);
    pool = context->pool;
    ReleasePoolAllocation(pool, context);
    return pool;
}
