#include "ffta/types.h"
extern u8 *ContextCell;
extern u32 GetLastListIndex(u8 *);
extern u32 GetListIndex(u8 *,int);
extern void Call_08141540(u32);
extern void Call_08025DC8(u8 *,u32);

void TaskConstructor45_000284A0(u8 *request,u32 input_direction)
{
 u8 direction=input_direction;
 u8 *widget=request+56;
 u8 *control=request+88;
 u16 *cell=(u16 *)(ContextCell+0x444+request[8]*4);
 s32 old_base=*(s16 *)(widget+26);
 u32 base=old_base;
 s32 total=(s16)GetLastListIndex(widget)+1;
 u32 row=control[17];
 u32 remaining=*(s8 *)(request+9);
 while(remaining!=0) {
   remaining--;
   if(direction==128) {
     s32 count=*(s8 *)(request+9);
     if((s32)(base+count)<total) base++;
     else {
       remaining=0;
       if(old_base==total-count) row=count-1;
     }
   } else {
     if((s32)base>0) base--;
     else {
       remaining=0;
       if(old_base==0) row=0;
     }
   }
 }
 if((u32)old_base!=base || control[17]!=row) {
   cell[0]=base;
   cell[1]=row;
   Call_08141540(109);
   Call_08025DC8(request,0);
   if(ContextCell[4]==2) {
     u32 index=GetListIndex(widget,(s8)row);
     u8 *context=ContextCell;
     u32 *entries;
     index <<= 16;
     entries=*(u32 **)(request+148);
     index >>= 14;
     index += (u32)entries;
     *(u32 *)(context+24)=*(u32 *)index;
   }
 }
}
