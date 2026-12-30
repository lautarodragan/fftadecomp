#include "ffta/unsigned_types.h"
struct RowIndicator {u16 x;u16 y;u8 *asset;};
extern u8 *PairContext;
extern u8 StyleEnabledAsset[];
extern u8 StyleDisabledAsset[];

void CoreFrontier_0002E08C(u32 incoming_row,u32 input_style)
{
 u32 row=incoming_row;
 u32 predicate=input_style<<24;
 struct RowIndicator *indicator;
 u8 *context;
 indicator=(struct RowIndicator *)(PairContext+1148+row*8);
 if(predicate) indicator->asset=StyleEnabledAsset;
 else indicator->asset=StyleDisabledAsset;
 context=PairContext;
 indicator->x=(*(u16 *)context-1)*8+2;
 indicator->y=((row+1)*2+*(u16 *)(context+2))*8;
}
