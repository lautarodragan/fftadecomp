typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
extern u8 *gContext asm("Context");
extern void SetRequestFlag(void *,u32) asm("RetailCall_08017fbc");
extern u32 GetListIndex(void *,int);
extern void SetListRowPalette(void *,int,u32);
extern void SetListCursorRow(void *,u32);
extern void RefreshRow(u32,int) asm("RetailCall_08037df0");
extern void RefreshRowMode(u32,int,void *) asm("RetailCall_08040b70");
extern void ScrollList(void *,u32,u32);
void UpdateMenuRowMode(u32 slot,u8 flags,u8 rowArgument,u8 mode) asm("CoreRegion_000406D4");
void UpdateMenuRowMode(u32 slot,u8 flags,u8 rowArgument,u8 mode) {
 int row;
 u32 shifted;
 u32 working;
 void *request;
 SetRequestFlag(gContext+0x954+204*slot+172,flags);
 request=gContext+0x954+204*slot+120;
 working=(u32)rowArgument<<24;
 shifted=working;
 row=(int)working>>24;
 GetListIndex(request,row);
 if(!mode) {
  SetListRowPalette(gContext+0x954+204*slot+120,row,11);
  SetListCursorRow(gContext+0x954+204*slot+152,shifted>>24);
  RefreshRow(slot,row);
 } else {
  u8 *root;
  RefreshRowMode(slot,row,gContext+0x954+204*slot+120);
  RefreshRow(slot,row);
  ScrollList(gContext+0x954+204*slot+120,flags,1);
  root=gContext;
  SetListRowPalette(root+0x954+204*slot+120,(s8)root[204*slot+0x9fd],11);
 }
}
