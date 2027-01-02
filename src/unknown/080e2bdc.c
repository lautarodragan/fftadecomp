typedef unsigned short u16;
typedef unsigned int u32;
struct RecordField20;
extern u16 GetTaskState(const struct RecordField20 *record);

u32 IsRecordContinuationGateOpen(const struct RecordField20 *record) __asm__("BattleStateDependency_000E2BDC");
u32 IsRecordContinuationGateOpen(const struct RecordField20 *record)
{
    u16 value = GetTaskState(record);
    if (value > 257 || value == 2)
        return 1;
    return 0;
}
