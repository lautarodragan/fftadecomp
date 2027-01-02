/* 0x0802F35C DrawLawWindowCursor */
#include "ffta/unsigned_types.h"
typedef signed short s16;
extern u8 *gLawWindow;
extern u8 IndicatorAsset[];
extern void DrawCursorSprite(void *);
extern void DrawFrontSprite(const void *,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32);

void DrawLawWindowCursor(u32 advance)
{
 u8 *context;
 if((u8)advance) {
   u32 next;
   u32 zero;
   context=gLawWindow;
   next=*(u16 *)(context+4694)+1;
   zero=0;
   *(u16 *)(context+4694)=next;
   if((s16)next>5) {
     *(u16 *)(context+4694)=zero;
     next=*(u16 *)(context+4688)+1;
     *(u16 *)(context+4688)=next;
     if((s16)next>2) *(u16 *)(context+4688)=zero;
   }
   {
     u8 *row_context=gLawWindow;
     u32 position=*(s16 *)(row_context+12)*16;
     *(u16 *)(row_context+4690)=position;
   }
 }
 DrawCursorSprite(gLawWindow+4680);
 {
   u8 *indicator_context=gLawWindow;
   u32 flag_offset=1127;
   u8 *flag_field;
   flag_field=indicator_context+flag_offset;
   if(*flag_field)
     DrawFrontSprite(IndicatorAsset,(*(u16 *)indicator_context+1)*8,*(u16 *)(indicator_context+2)*8-4,0,0,0,0,0,0,0,0);
 }
}
