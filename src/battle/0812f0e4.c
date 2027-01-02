#include "battle/interfaces/0812f0e4_bindings.h"
u32 BattleDependency_0012F0E4(const struct ActorRule *actor,u32 incoming_x,u32 incoming_y)
{
 u8 x=incoming_x,y=incoming_y;
 if((u8)IsMapCell(x,y)) {
  if(actor->candidate_mode!=2 || !(GetCellFlags(x,y)&2))return 1;
 }
 return 0;
}
