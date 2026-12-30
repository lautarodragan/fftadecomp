#include "ffta/unsigned_types.h"
extern u8 *volatile gEquipmentMenuOwner;
extern u8 gEquipmentSurfaceRoot[];
extern const u8 gEquipmentSelectionTableA[];
extern const u8 gEquipmentSelectionTableB[];
extern u32 ReadEquipmentDisplayProperty(u32);
extern u16 *ResolvePreviewTilemap(u32,u32,u32,u32);
extern void TransferPreviewResource(u32,u16*,u32,u32);
extern void FillPreviewHeader(u16*,u32,u32,u32);
extern void DrawEquipmentSelectionMarker(void*,u32,u32,u32,u32,u32,u32,const void*,const void*,u32);

void RenderEquipmentRowSelection(u32) __asm__("CoreScene34_00076420");
void RenderEquipmentRowSelection(u32 selected_row)
{
 u32 original_selection;
 u8 *volatile *owner_slot;
 register u32 header_selection __asm__("r6");
 u32 header_tag;
 register u32 loop_selection __asm__("r6");
 int index;
 /* Ordinary cross-call root: allocator must account for its callee-saved home. */
 const u8 *surface_root;
 u32 zero;
 original_selection=selected_row;
 owner_slot=&gEquipmentMenuOwner;
 if((*owner_slot)[0x44d]==4)
  return;
 if((u8)ReadEquipmentDisplayProperty(51)!=6) {
  header_selection=original_selection;
 } else {
  u8 *mapping=*owner_slot;
  mapping+=0x9ba;
  mapping+=original_selection;
  header_selection=*mapping;
 }
 header_tag=0xd0bf;
 {
  u16 *resource_tilemap=ResolvePreviewTilemap(0,1,26,19);
  TransferPreviewResource(header_tag,resource_tilemap,2,1);
 }
 {
  u16 *header_tilemap=ResolvePreviewTilemap(0,1,28,19);
  FillPreviewHeader(header_tilemap,2,header_selection+1,0xf000);
 }
 /* Mapping affects only the header, not the original full-row comparison. */
 loop_selection=original_selection;
 index=0;
 if(index>=(int)gEquipmentMenuOwner[0x95c])
  return;
 /* Constant real root only: no nullable R7 predicate or SP-derived address. */
 surface_root=gEquipmentSurfaceRoot;
 zero=0;
 do {
  if((u32)index!=loop_selection) {
   u16 *row_tilemap;
   register u32 tile_word __asm__("r2");
   register u32 stored_word __asm__("r1");
   row_tilemap=ResolvePreviewTilemap(0,1,index+2,19);
   tile_word=0xd0be;
   __asm__("" : "+r"(tile_word));
   stored_word=tile_word;
   *row_tilemap=stored_word;
  } else {
   const volatile u8 *count_address=gEquipmentMenuOwner+0x95c;
   u32 style;
   u8 *workspace;
   if(*count_address==1) {
    style=3;
   } else if(index>0) {
    int last=(int)*count_address-1;
    style=2;
    if(index<last)
     style=0;
   } else {
    style=1;
   }
   workspace=*(u8 *volatile *)(surface_root+4);
   workspace+=728;
   *(u16*)(workspace+20)=1;
   DrawEquipmentSelectionMarker(*(u8 *volatile *)(surface_root+4),26,style,
        (((u32)index<<27)+0x10000000u)>>24,160,zero,zero,
        gEquipmentSelectionTableA,gEquipmentSelectionTableB,444);
  }
  index++;
 } while(index<(int)gEquipmentMenuOwner[0x95c]);
}
