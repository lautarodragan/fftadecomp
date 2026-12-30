#include "ffta/unsigned_types.h"
extern u8 DisplayShadow[];
extern void Call_0802A2C0(u32,u32,u32,u32);
extern void Call_0802A370(u32,u32,u32,u32);

void IsolatedCore57_00028BDC(void)
{
 u8 *shadow;
 volatile u8 *field;
 Call_0802A370(0,0,0,0);
 shadow=DisplayShadow;
 field=shadow+68;
 (void)*field;
 *field=31;
 field -= 2;
 (void)*field;
 *field=63;
 field -= 7;
 (void)*field;
 *field=136;
 field += 4;
 (void)*field;
 *field=48;
 field -= 5;
 (void)*field;
 *field=248;
 field += 4;
 (void)*field;
 *field=144;
 {
  register u32 control __asm__("r1")=*(volatile u16 *)shadow;
  register u32 mask __asm__("r3")=8192;
  register u32 updated __asm__("r0");
  __asm__("" : "+r"(control), "+r"(mask), "+r"(shadow));
  updated=mask;
  *(volatile u16 *)shadow=updated|control;
 }
}
