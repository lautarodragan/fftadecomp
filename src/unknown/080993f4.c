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
void *ReleaseBattleActionRegistry(struct BattleActionRegistry *input)
{
    struct BattleActionRegistry *context = input;
    struct RegistryWorkSlot *slot;
    s32 remaining;
    void *final_pool;
    slot = context->work_slots;
    remaining = 1;
    do {
        ReleaseManagedTaskWorkBuffer(slot->buffer);
        slot++;
        remaining--;
    } while (remaining >= 0);
    {
        void *allocation_pool = context->pool;
        /* Native loads the allocator before forming the allocation argument. */
        ReleasePoolAllocation(allocation_pool, context->allocation_20);
    }
    {
        void *queue_pool = DestroyActorQueueLists(context->queue);
        register void *retained_pool __asm__("r4") = queue_pool;
        /* Native retains this initialized return snapshot before its clear. */
        __asm__ volatile("" : "+r"(retained_pool) : "r"(queue_pool));
        ClearFirstWord(queue_pool);
    }
    {
        void *allocation_pool = context->pool;
        /* Native loads the allocator before forming the allocation argument. */
        ReleasePoolAllocation(allocation_pool, context->allocation_04);
    }
    DestroyTreeContainer(context->container_18);
    DestroyTreeContainer(context->container_14);
    VisitLinkedNodes(context->entities, ReleaseRegistryNodePayload, context);
    {
        void *list_pool = DestroyTreeContainer(context->entities);
        register void *retained_pool __asm__("r4") = list_pool;
        __asm__ volatile("" : "+r"(retained_pool) : "r"(list_pool));
        ClearFirstWord(list_pool);
    }
    {
        void *allocation_pool = context->pool;
        /* Native loads the allocator before forming the allocation argument. */
        ReleasePoolAllocation(allocation_pool, context->allocation_0c);
    }
    ClearBattleObjectStateFlag(context->battle_object);
    final_pool = context->pool;
    ReleasePoolAllocation(final_pool, context);
    return final_pool;
}
