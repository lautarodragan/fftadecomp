#include "ffta/unsigned_types.h"
extern u8 *PairContext;
extern u32 TransferBankB[];
extern u8 MarkerData[];
extern void *Call_0802DFCC(void);
extern u32 Call_080161A0(u32,u32,u32);
extern void Call_08000BAC(void *,u32,u32,u16,u16,u16,u16);

void CoreFrontier_0002E008(void)
{
 void *request;
 u8 *context;
 u32 offset;
 u32 target;
 {
  u8 *state=PairContext;
  register u32 count __asm__("r1")=state[8];
  u32 zero;
  state +=1125;
  zero=0;
  *state=count;
  state=PairContext+1126;
  *state=zero;
 }
 request=Call_0802DFCC();
 context=PairContext;
 offset=Call_080161A0(context[0],context[2],32);
 target=TransferBankB[5]+(u16)offset*2;
 Call_08000BAC(request,(u32)MarkerData,target,26,2,52,64);
}
