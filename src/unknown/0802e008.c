#include "ffta/unsigned_types.h"
struct PairContext {
    u8 first;
    u8 unknown_001;
    u8 second;
    u8 unknown_003[5];
    u8 count;
    u8 unknown_009[1116];
    u8 remaining;
    u8 cursor;
};
extern struct PairContext *PairContext;
extern u32 TransferBankB[];
extern u8 MarkerData[];
extern void *Call_0802DFCC(void);
extern u32 Call_080161A0(u32,u32,u32);
extern void Call_08000BAC(void *,u32,u32,u16,u16,u16,u16);

void CoreFrontier_0002E008(void)
{
 void *request;
 u32 offset;
 u32 target;
 PairContext->remaining=PairContext->count;
 PairContext->cursor=0;
 request=Call_0802DFCC();
 offset=Call_080161A0(PairContext->first,PairContext->second,32);
 target=TransferBankB[5]+(u16)offset*2;
 Call_08000BAC(request,(u32)MarkerData,target,26,2,52,64);
}
