typedef unsigned char u8;
typedef unsigned int u32;
extern u32 *AllocateForAnimation(u32 bytes);
extern void FreeForAnimation(void *buffer);
extern void *GetBattleActionRegistry(void);
extern u32 CollectBattleRecords(void *registry,u32 *records);

u32 CopyActiveBattleRecords(u32 *output) asm("RemainingBand43_000DD434");
u32 CopyActiveBattleRecords(u32 *output)
{
    u32 *records=AllocateForAnimation(96);
    u8 count=CollectBattleRecords(GetBattleActionRegistry(),records);
    u8 index=0;
    while(index<count) {
        output[index]=records[index];
        index++;
    }
    FreeForAnimation(records);
    return count;
}
