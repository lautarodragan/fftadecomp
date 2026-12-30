#include "ffta/unsigned_types.h"
typedef signed char s8;
typedef signed int s32;
extern const s8 gSelectedRecordStatTable[];
extern u32 ResolveSelectedRecordOrdinal(void*,s32);
extern const u8 *ResolveSelectedRecordControl(u32);
extern void DrawSelectedRecordStat(u32,u32,u32,u32);

void RenderSelectedRecordSignedStats(u8 *panel) __asm__("RemainingCore48_00068548");
void RenderSelectedRecordSignedStats(u8 *panel)
{
 u8 *list_root=*(u8**)panel;
 void *cursor;
 const u8 *row_address;
 u32 ordinal;
 const u8 *selected;
 const s8 *stats;
 cursor=panel+80;
 row_address=panel+129;
 ordinal=ResolveSelectedRecordOrdinal(cursor,(s8)*row_address);
 {
  u32 selected_offset=(u32)(u16)ordinal<<2;
  list_root+=0x424;
  list_root+=selected_offset;
  selected=*(u8**)list_root;
 }
 {
  u32 record_offset=(u32)*(u16*)selected<<5;
  const s8 *table;
  table=gSelectedRecordStatTable;
  stats=(const s8*)(record_offset+(u32)table);
 }
 DrawSelectedRecordStat(88,92,3,(u16)stats[16]);
 DrawSelectedRecordStat(88,104,3,(u16)stats[17]);
 DrawSelectedRecordStat(88,116,3,(u16)stats[18]);
 DrawSelectedRecordStat(88,128,3,(u16)stats[19]);
 DrawSelectedRecordStat(88,140,3,(u16)stats[20]);
 {
  register u32 flags __asm__("r1")=ResolveSelectedRecordControl(*(u32*)(panel+16))[9];
  if((flags&1)==0){
   DrawSelectedRecordStat(168,88,1,(u16)stats[22]);
   DrawSelectedRecordStat(168,100,1,(u16)stats[23]);
   DrawSelectedRecordStat(216,100,2,(u16)stats[21]);
  }
 }
}
