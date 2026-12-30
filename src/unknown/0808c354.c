#include "ffta/unsigned_types.h"
extern u8 *volatile gEquipmentMenuOwner;
extern u8 gEquipmentBufferRoot[];
extern u8 gEquipmentInfoDisplay[];
extern void ConfigureEquipmentInfoGroup(u32,u32,u32,u32,void*,void*,void*,void*,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32);
extern void SelectEquipmentInfoGroup(u32);
extern void ConfigureEquipmentInfoSurface(void*,u32,u32,u32,u32,u32,u32,u32);
extern u16 *ResolveEquipmentInfoTilemap(u32,u32,u32,u32);
extern void DrawEquipmentInfoText(u32,u16*,u32,u32,u32);
extern void DrawEquipmentInfoNumber(u32,u16*,u32,u32,u32);

void PrepareEquipmentItemInformation(void) __asm__("CoreGlobal36_0008C354");
void PrepareEquipmentItemInformation(void)
{
 u8 *owner=gEquipmentMenuOwner;
 u32 resource_a;
 u32 resource_b;
 u32 one,width;
 u32 height;
 u32 first_label;
 u32 text_base;
 u8 *display;
 resource_a=*(u32*)(owner+12);
 resource_b=*(u32*)(owner+20);
 {
  const u8 *buffer_root=gEquipmentBufferRoot;
  u8 *buffer_base;
  buffer_base=*(u8**)(buffer_root+24);
  ConfigureEquipmentInfoGroup(6,12,resource_a,resource_b,
       buffer_base,buffer_base+468,buffer_base+936,buffer_base+1404,
       /* Both retained scalars are defined at their first actual consumers. */
       0,(one=1),(width=13),18,0,1,13,18,13,18);
 }
 SelectEquipmentInfoGroup(6);
 /* Constant one/width remain ordinary known values across the calls. */
 display=gEquipmentInfoDisplay;
 display[0x1fc]=244;
 display[0x1fd]=one;
 {
  u16 *label_destination=(u16*)(display+0x1d6);
  register u32 zero __asm__("r0");
  u32 label_working;
  zero=0;
  label_working=0x30d;
  first_label=label_working;
  *label_destination=first_label;
  display[0x1c9]=zero;
 }
 display[0x210]=one;
 display[0x211]=one;
 {
  u8 *height_destination=display+0x212;
  height=11;
  *height_destination=height;
 }
 display[0x213]=8;
 {
  void *surface=*(void**)(display+0x1e0);
  u32 shared_x,y;
  shared_x=display[0x1f0];
  y=display[0x1f1];
  ConfigureEquipmentInfoSurface(surface,shared_x,y,0x800,shared_x,width,3,height);
 }
 {
  u16 *destination=ResolveEquipmentInfoTilemap(6,1,1,1);
  text_base=0xb000;
  DrawEquipmentInfoText(6,destination,first_label,11,text_base);
 }
 {
  u16 *destination=ResolveEquipmentInfoTilemap(6,1,1,5);
  DrawEquipmentInfoText(6,destination,0x323,11,text_base);
 }
 {
  u16 *destination=ResolveEquipmentInfoTilemap(6,1,1,9);
  DrawEquipmentInfoText(6,destination,0x339,11,text_base);
 }
 {
  u16 *destination=ResolveEquipmentInfoTilemap(6,1,1,13);
  DrawEquipmentInfoText(6,destination,0x34f,11,text_base);
 }
 {
  u16 *destination=ResolveEquipmentInfoTilemap(6,1,1,7);
  u32 number_label;
  number_label=0x365;
  text_base=0xc000;
  DrawEquipmentInfoNumber(6,destination,number_label,4,text_base);
 }
 {
  u16 *destination=ResolveEquipmentInfoTilemap(6,1,1,11);
  DrawEquipmentInfoNumber(6,destination,0x36d,4,text_base);
 }
 {
  u16 *destination=ResolveEquipmentInfoTilemap(6,1,1,15);
  DrawEquipmentInfoNumber(6,destination,0x375,4,text_base);
 }
 {
  u16 *destination=ResolveEquipmentInfoTilemap(6,1,7,3);
  DrawEquipmentInfoText(6,destination,0x37d,5,0xe000);
 }
}
