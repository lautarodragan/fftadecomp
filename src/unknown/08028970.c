#include "ffta/unsigned_types.h"
typedef signed char s8;
typedef signed short s16;
extern u16 InputState[];
extern u8 *ContextCell;
extern u8 *ChoiceTables[];
extern u32 Call_08017B68(u8 *,int);
extern u32 Call_08028824(u8 *,int);
extern u32 Call_080287F0(u8 *);
extern u32 Call_080287C4(u8 *);
extern void Call_08016D64(u8 *);
extern void Call_08017D18(u8 *,u32);
extern u32 Call_08028708(u8 *,u32);
extern u32 Call_08028584(u8 *,u32,u32);
extern void Call_08141540(u32);
extern void Call_08141570(u32,u32);

u32 TaskConstructor45_00028970(u8 *input_request)
{
 u8 *request=input_request;
 u8 *widget=request+12;
 u8 *row_control=request+88;
 u32 pressed=InputState[1];
 u32 repeated=InputState[2];
 u32 held=InputState[0];
 if(pressed&4) {
   u32 index=Call_08017B68(request+56,*(s8 *)(row_control+17));
   u32 value=Call_08028824(request,(s16)index);
   u8 *context=ContextCell;
   *(u16 *)(context+8)=value;
   if((u16)value) {
     *(u16 *)(context+8)=value-1;
     { u32 sentinel=0xfffe;
       *(u16 *)context=sentinel; }
     return 1;
   }
 }
 if(pressed&2) {
   if((u8)Call_080287F0(request)) goto reject;
   Call_08141570(1,105);
   Call_08016D64(widget);
   Call_08017D18(row_control,0);
   {
     u8 *context=ContextCell;
     u32 sentinel=0xffff;
     *(u16 *)context=sentinel;
   }
   return 1;
 }
 pressed &= 1;
 if(pressed) {
   u32 queried=Call_08017B68(request+56,*(s8 *)(row_control+17));
   u8 *context=ContextCell;
   u16 index;
   u32 mode;
   register u32 loaded_mode __asm__("r1");
   { u8 *initial_context=context;
     __asm__("" : "+r"(initial_context));
     *(u16 *)initial_context=queried+1; }
   index=queried;
   if((u8)Call_080287C4(request)) {
reject:
     Call_08141570(1,107);
     return 0;
   }
   {
     register u8 *mode_context __asm__("r3")=ContextCell;
     loaded_mode=mode_context[4];
     context=mode_context;
     mode=loaded_mode;
   }
   if(mode==5) {
     *(u16 *)(context+16)=index;
     *(u32 *)(context+28)=*(u32 *)(context+24);
   } else if((u8)(loaded_mode-6)<=2 || mode==15) {
     u8 *table=ChoiceTables[request[10]];
     u32 shifted=(u32)index<<16;
     u32 *entries;
     u32 id;
     u32 value;
     entries=*(u32 **)(request+148);
     shifted=(int)shifted>>14;
     shifted+=(u32)entries;
     id=*(u32 *)shifted;
     table += id*8;
     value=*(u16 *)(table+4);
     *(u32 *)(context+20)=value;
     if(mode==15) *(u16 *)(context+16)=value;
   } else if(mode==2) {
     u32 shifted=(u32)index<<16;
     u32 *entries;
     u32 value;
     entries=*(u32 **)(request+148);
     shifted=(int)shifted>>14;
     shifted+=(u32)entries;
     value=*(u32 *)shifted;
     *(u32 *)(context+20)=value;
     *(u32 *)(context+24)=value;
   } else {
     register u32 mode_delta __asm__("r0")=loaded_mode;
     if((u8)(mode_delta-13)<=1) {
     u32 shifted=(u32)index<<16;
     u32 *entries;
     entries=*(u32 **)(request+148);
     shifted=(int)shifted>>14;
     shifted+=(u32)entries;
     *(u16 *)(context+16)=*(u32 *)shifted;
   }
   }
   Call_08141540(100);
   Call_08016D64(widget);
   Call_08017D18(row_control,0);
   return 1;
 }
 {
   u32 result;
   if(ContextCell[5]!=0) {
     result=(u8)Call_08028708(request,repeated);
   } else {
     result=(u8)Call_08028584(request,repeated,held);
   }
   return result;
 }
}
