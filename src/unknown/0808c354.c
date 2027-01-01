#include "ffta/unsigned_types.h"
struct EquipmentMenuOwner { u8 unknown_00[12]; u32 resource_a; u32 unknown_10; u32 resource_b; };
extern struct EquipmentMenuOwner *gEquipmentMenuOwner;
struct EquipmentBuffers { u8 unknown_00[24]; u8 *pixels; };
extern struct EquipmentBuffers gEquipmentBufferRoot;
struct EquipmentInfoDisplay {
 u8 unknown_000[0x1c9];
 u8 field_1c9;
 u8 unknown_1ca[0xc];
 u16 tile_base;
 u8 unknown_1d8[8];
 void *surface;
 u8 unknown_1e4[0xc];
 u8 x;
 u8 y;
 u8 unknown_1f2[0xa];
 u8 field_1fc;
 u8 field_1fd;
 u8 unknown_1fe[0x12];
 u8 field_210;
 u8 field_211;
 u8 field_212;
 u8 field_213;
};
extern struct EquipmentInfoDisplay gEquipmentInfoDisplay;
extern void ConfigureEquipmentInfoGroup(u32,u32,u32,u32,void*,void*,void*,void*,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32);
extern void SelectEquipmentInfoGroup(u32);
extern void ConfigureEquipmentInfoSurface(void*,u32,u32,u32,u32,u32,u32,u32);
extern u16 *ResolveEquipmentInfoTilemap(u32,u32,u32,u32);
extern void DrawEquipmentInfoText(u32,u16*,u32,u32,u32);
extern void DrawEquipmentInfoNumber(u32,u16*,u32,u32,u32);

void PrepareEquipmentItemInformation(void) __asm__("CoreGlobal36_0008C354");
void PrepareEquipmentItemInformation(void)
{
 ConfigureEquipmentInfoGroup(6,12,gEquipmentMenuOwner->resource_a,gEquipmentMenuOwner->resource_b,
      gEquipmentBufferRoot.pixels,gEquipmentBufferRoot.pixels+468,
      gEquipmentBufferRoot.pixels+936,gEquipmentBufferRoot.pixels+1404,
      0,1,13,18,0,1,13,18,13,18);
 SelectEquipmentInfoGroup(6);
 gEquipmentInfoDisplay.field_1fc=244;
 gEquipmentInfoDisplay.field_1fd=1;
 gEquipmentInfoDisplay.tile_base=0x30d;
 gEquipmentInfoDisplay.field_1c9=0;
 gEquipmentInfoDisplay.field_210=1;
 gEquipmentInfoDisplay.field_211=1;
 gEquipmentInfoDisplay.field_212=11;
 gEquipmentInfoDisplay.field_213=8;
 ConfigureEquipmentInfoSurface(gEquipmentInfoDisplay.surface,gEquipmentInfoDisplay.x,
      gEquipmentInfoDisplay.y,0x800,gEquipmentInfoDisplay.x,13,3,11);
 DrawEquipmentInfoText(6,ResolveEquipmentInfoTilemap(6,1,1,1),0x30d,11,0xb000);
 DrawEquipmentInfoText(6,ResolveEquipmentInfoTilemap(6,1,1,5),0x323,11,0xb000);
 DrawEquipmentInfoText(6,ResolveEquipmentInfoTilemap(6,1,1,9),0x339,11,0xb000);
 DrawEquipmentInfoText(6,ResolveEquipmentInfoTilemap(6,1,1,13),0x34f,11,0xb000);
 DrawEquipmentInfoNumber(6,ResolveEquipmentInfoTilemap(6,1,1,7),0x365,4,0xc000);
 DrawEquipmentInfoNumber(6,ResolveEquipmentInfoTilemap(6,1,1,11),0x36d,4,0xc000);
 DrawEquipmentInfoNumber(6,ResolveEquipmentInfoTilemap(6,1,1,15),0x375,4,0xc000);
 DrawEquipmentInfoText(6,ResolveEquipmentInfoTilemap(6,1,7,3),0x37d,5,0xe000);
}
