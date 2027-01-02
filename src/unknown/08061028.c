#define ADDRESS_030008B0 0x030008b0
#define ADDRESS_03000990 0x03000990

typedef unsigned char u8;
typedef unsigned int u32;
extern void StartDialog(u32,u32,u32,void*,void*,int,u32,u32,u32,u32);
extern u32 GetText(u32) asm("RetailCall_080c83cc");
extern void SetDialogUnitPortrait(u32,u32);
extern void SetWindow(u8,u8,u8,u8) asm("RetailCall_0802a2c0");
extern void SetDialogConfirmKeys(u32);
void InitializeKindHeader(u32 text,u8 kind) asm("CoreFrontier_00061028");
void InitializeKindHeader(u32 text,u8 kind) {
 StartDialog(text,4,kind,(void*)ADDRESS_030008B0,(void*)ADDRESS_03000990,-1,0,22,6,256);
 SetDialogUnitPortrait(GetText(53),1);SetWindow(0,0,30,10);
 switch(kind) {case 64:case 67:case 68:case 76:case 82:case 83:case 85:case 86:SetDialogConfirmKeys(2);break;}
}
