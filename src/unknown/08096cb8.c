#define ADDRESS_0200F4A8 0x0200f4a8
#define ADDRESS_0200F4AC 0x0200f4ac
#define ADDRESS_0200F4B0 0x0200f4b0
#define ADDRESS_0200F4B8 0x0200f4b8
#define ADDRESS_0836D4B8 0x0836d4b8

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef void (*MemoryClear)(void *, u32);
struct BattlePhaseContext { u8 unknown_00[68]; void *route; };
extern void ReleaseBattleRouteRecord(void *);
extern void *GetContentConsumerContext(void);
extern u32 CollectBattleUnitRecordAddresses(void *, u32 *);
extern void *DisposeBattleContentActor(void *);
extern void *ReleaseBattleActionRegistry(void *);
extern void ClearFirstWord(void *);
extern void *GetManagedWorkAllocator(void);
extern void ReleaseGlobalPoolAllocation(void *);
extern u32 ComputeBattleRecordPoolBytes(u32);
extern u32 BattleObjectIndexOffset(u8);
extern void ReleasePublishedBattleIndicator(void);

void ReleasePublishedBattleRuntime(void) __asm__("CoreDependency29_00096CB8");
void ReleasePublishedBattleRuntime(void)
{
    struct BattlePhaseContext **phase_cell =
        (struct BattlePhaseContext **)ADDRESS_0200F4A8;
    u32 actor_addresses[13];
    s32 actor_count;
    MemoryClear *clear_cell;
    void **bank_cell;
    void **backing_cell;
    void *backing;
    u32 record_bytes;
    ReleaseBattleRouteRecord((*phase_cell)->route);
    *phase_cell = (struct BattlePhaseContext *)0;
    /* The native caller provides thirteen words without an added capacity guard. */
    actor_count = (s32)CollectBattleUnitRecordAddresses(
        GetContentConsumerContext(), actor_addresses);
    if (actor_count > 0) {
        u32 *cursor = actor_addresses;
        s32 remaining;
        remaining = actor_count;
        do {
            DisposeBattleContentActor((void *)*cursor++);
            remaining--;
        } while (remaining != 0);
    }
    /* Disposal may change publication; obtain the registry again. */
    ClearFirstWord(ReleaseBattleActionRegistry(GetContentConsumerContext()));
    ClearFirstWord(GetManagedWorkAllocator());
    clear_cell = (MemoryClear *)ADDRESS_0836D4B8;
    bank_cell = (void **)ADDRESS_0200F4AC;
    {
        void *bank = *bank_cell;
        u32 bank_bytes;
        MemoryClear *callback_source;
        MemoryClear clear_bytes;
        bank_bytes = 17408;
        callback_source = clear_cell;
        clear_bytes = *callback_source;
        clear_bytes(bank, bank_bytes);
    }
    ReleaseGlobalPoolAllocation(*bank_cell);
    backing_cell = (void **)ADDRESS_0200F4B8;
    backing = *backing_cell;
    record_bytes = ComputeBattleRecordPoolBytes(52);
    {
        u32 backing_bytes = BattleObjectIndexOffset(1);
        MemoryClear *callback_source;
        MemoryClear clear_bytes;
        /* Keep the actual offset return before adding the separate record span. */
        backing_bytes += record_bytes;
        backing_bytes += 0x1668;
        backing_bytes &= ~31u;
        /* This teardown adds32; its constructor's different extent is retained. */
        backing_bytes += 32;
        callback_source = clear_cell;
        clear_bytes = *callback_source;
        clear_bytes(backing, backing_bytes);
    }
    ReleaseGlobalPoolAllocation(*backing_cell);
    ReleasePublishedBattleIndicator();
    {
        void **registry_cell = (void **)ADDRESS_0200F4B0;
        u32 cleared;
        cleared = 0;
        *registry_cell = (void *)cleared;
    }
}
