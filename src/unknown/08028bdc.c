#include "ffta/unsigned_types.h"
extern u8 gDisplayRegisters[];
extern void Call_0802A2C0(u32,u32,u32,u32);
extern void Call_0802A370(u32,u32,u32,u32);

void IsolatedCore57_00028BDC(void)
{
 u8 *shadow;
 volatile u8 *field;
 Call_0802A370(0,0,0,0);
 shadow=gDisplayRegisters;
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
  u32 control=*(volatile u16 *)shadow;
  *(volatile u16 *)shadow=8192|control;
 }
}
