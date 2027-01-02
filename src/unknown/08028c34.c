#include "ffta/unsigned_types.h"
extern u8 gDisplayRegisters[];
extern void Call_0802A2C0(u32,u32,u32,u32);
extern void Call_0802A370(u32,u32,u32,u32);

void IsolatedCore57_00028C34(void)
{
 u8 *shadow;
 volatile u8 *field;
 shadow=gDisplayRegisters;
 field=shadow+67;
 (void)*field;
 *field=19;
 field -= 6;
 (void)*field;
 *field=16;
 field += 4;
 (void)*field;
 *field=8;
 field -= 5;
 (void)*field;
 *field=224;
 field += 4;
 (void)*field;
 *field=32;
 {
  u32 control=*(volatile u16 *)shadow;
  *(volatile u16 *)shadow=16384|control;
 }
 Call_0802A2C0(2,2,26,6);
}
