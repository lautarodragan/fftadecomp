#include "ffta/unsigned_types.h"
typedef signed char s8;
extern int ResolveMenuSelection(void *,int);
extern void SetMenuRowStyle(void *,int,u32);
void UpdateSelectedMenuRowStyle(u8 *menu,u32 selection,u32 skip_empty)
{
 u8 row=selection;
 u8 skip=skip_empty;
 u32 style=11;
 if(menu[8]==4) {
  u16 index=ResolveMenuSelection(menu+72,(s8)row);
  unsigned address=(u32)*(u8 **)menu;
  unsigned scaled_index=4*(u32)index;
  u8 *item;
  address+=0x424;
  address+=scaled_index;
  item=*(u8 **)address;
  if(*(u16 *)(item+2)!=0) style=10;
  else if(skip!=0) return;
 }
 SetMenuRowStyle(menu+72,(s8)row,style);
}
