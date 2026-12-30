#include "ffta/unsigned_types.h"
extern u8 *PairContext;
extern u8 DisplayShadow[];
extern void Call_08022854(void *);

void CoreFrontier_0002F4F4(void)
{
 if(PairContext) {
   volatile u8 *shadow;
   u32 zero;
   volatile u8 *first_field;
   volatile u8 *field;
   Call_08022854(*(void **)(PairContext+672));
   zero=0;
   PairContext=(u8 *)zero;
   shadow=DisplayShadow;
   first_field=shadow+68;
   (void)*first_field; *first_field=zero;
   field=shadow+66;
   (void)*field; *field=zero;
   field-=3;
   (void)*field; *field=zero;
   {
     u32 value=*field;
     register u32 offset __asm__("r2")=59;
     register volatile u8 *saved __asm__("ip");
     register u32 discarded __asm__("r2");
     register volatile u8 *store_field __asm__("r4");
     __asm__("" : "+r"(value), "+r"(offset), "+r"(shadow), "+r"(zero));
     field=(volatile u8 *)(offset+(u32)shadow);
     saved=field;
     discarded=*field;
     __asm__("" : "+r"(discarded), "+r"(saved), "+r"(value), "+r"(zero), "+r"(shadow));
     store_field=saved;
     *store_field=value;
   }
   field=shadow+62;
   (void)*field; *field=zero;
   {
     register u32 value __asm__("r0")=*field;
     field-=4;
     (void)*field; *field=value;
   }
   *(volatile u16 *)shadow &= 0xdfff;
 }
}
