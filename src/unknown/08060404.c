#include "ffta/unsigned_types.h"
extern u8 *gPanelOwner asm("PanelOwner");
extern u32 IsReady(u32) asm("RetailCall_080099a4");
extern void InitializePanel(void *) asm("RetailCall_0806025c");
extern void *StartChild(void *,u32) asm("RetailCall_0805f670");
u32 InitializeReadyPanel(u8 *object) asm("CoreRegion30_00060404");
u32 InitializeReadyPanel(u8 *object) {
 if((u8)IsReady(object[7])) {
  InitializePanel(object);
  if(object[0]==4) {
   u8 *root=gPanelOwner;
   const u16 *counts=(const u16 *)(root+312);
   u32 offset;
   u8 *itemAddress;
   offset=(counts[0]+counts[1])*4;
   itemAddress=root+32;
   itemAddress+=offset;
   *(void **)(object+12)=StartChild(*(void **)itemAddress,4);
  }
  return 1;
 }
 return 0;
}
