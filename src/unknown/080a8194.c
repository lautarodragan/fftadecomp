#include "abi/interfaces/080a8194_bindings.h"
struct BattleRecordEntry { u8 unknown_000[28]; u8 marker; u8 unknown_01d[679]; };

static inline void ResetEntry(struct BattleRecordEntry *entry)
{
 ClearBytesCell(entry,sizeof(struct BattleRecordEntry));
 entry->marker=255;
}

BattleRecord *BattleCallbackProducer_000A8194(void *actor,u16 first,u16 second,u32 x,u32 y,u32 mode,u32 extra)
{
 BattleRecord *record;
 u8 cell_x=x;
 u8 cell_y=y;
 u8 option=extra;
 int i;

 record=AllocateRecord(0x3498);
 ClearBytesCell(record,0x3498);
 for (i=0;i<14;i++) ResetEntry(&((struct BattleRecordEntry *)record->bytes)[i]);
 ProcessRecords(record,actor,(s8)cell_x,(s8)cell_y,first,second,(u8)mode,option);
 if (record->bytes[0x26bd]==0) {
  FreeRecord(record);
  record=0;
 }
 return record;
}
