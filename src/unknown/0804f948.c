#define ADDRESS_08017E81 0x08017e81
#define ADDRESS_08017F05 0x08017f05
#define ADDRESS_0804FAE5 0x0804fae5
#define ADDRESS_0804FB39 0x0804fb39
#define ADDRESS_0804FB85 0x0804fb85

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
struct MenuDescriptor {u8 p0[4];u16 count;u8 p6[8];u16 tile;};
struct MenuPanel {u8 observed[44];};
struct MenuList {u8 observed0[22];u8 visible;u8 observed23[3];u16 value;u8 observed28[4];};
struct MenuCursor {u8 observed[44];};
struct MenuRecord {u16 value;u8 selected;u8 unknown3;};
struct MenuRoot {u8 prefix[0x53c];struct MenuRecord records[0];};
struct MenuContext {struct MenuRoot *root;u16 flags;u8 unknown6[2];u8 mode;u8 unknown9;u8 count;u8 unknown11;struct MenuDescriptor descriptor;struct MenuPanel panel;struct MenuList list;struct MenuCursor cursor;void *handle;};
extern void InitializeMenuListForWindow(void *,void *,unsigned,unsigned);
extern void SetListRowPaletteCallback(void *,void *,void *);
extern unsigned CountVisibleListRows(void *);
extern void PopulatePolicyRow(void *,int);
extern void RedrawList(void *);
extern void SetListRowPalette(void *,int,unsigned);
extern void AdjustPolicyRow(void *,unsigned,unsigned);
extern void InitializeMenuCursors(void *,void *,void *);
extern void SetListCursorRow(void *,unsigned);
extern void UpdateMenuCursors(void *);
extern void SetListCursorFlags(void *,unsigned);
extern void InitializePolicyAlternate(void *);
extern void InitializePolicyModeEight(void *);

void InitializeMenuRowPolicy(struct MenuContext *ctx)
{
 struct MenuPanel *panel;
 struct MenuDescriptor *descriptor;
 struct MenuList *list;
 struct MenuCursor *cursor;
 void *continuation;
 struct MenuCursor *shown;
 struct MenuRecord *record;
 int i;
 int mode;

 switch(ctx->mode) {
 case 1:case 3:case 4:case 5:case 6:
  panel=&ctx->panel;
  descriptor=&ctx->descriptor;
  list=&ctx->list;
  cursor=&ctx->cursor;
  continuation=0;
  record=&ctx->root->records[ctx->mode];
  InitializeMenuListForWindow(panel,ctx->handle,(u16)(320+descriptor->tile),descriptor->count);
  mode=ctx->mode;
  shown=cursor;
  switch(mode) {
   case 3:SetListRowPaletteCallback(list,(void *)ADDRESS_0804FAE5,ctx);break;
   case 4:SetListRowPaletteCallback(list,(void *)ADDRESS_0804FB39,ctx);break;
   case 5:SetListRowPaletteCallback(list,(void *)ADDRESS_0804FB85,ctx);break;
  }
  list->value=record->value;
  ctx->count=CountVisibleListRows(list);
  for(i=0;i<ctx->count;i++) PopulatePolicyRow(ctx,(s16)i);
  RedrawList(list);
  SetListRowPalette(list,(s8)record->selected,11);
  if(ctx->mode==4) {
   for(i=0;i<ctx->count;i++) AdjustPolicyRow(ctx,(u8)i,1);
  }
  if(list->visible<descriptor->count) continuation=(void *)ADDRESS_08017F05;
  else ctx->flags|=16;
  InitializeMenuCursors(panel,(void *)ADDRESS_08017E81,continuation);
  SetListCursorRow(cursor,record->selected);
  UpdateMenuCursors(panel);
  if((u8)ctx->flags&1) SetListCursorFlags(shown,1);
  break;
 case 2:case 7:InitializePolicyAlternate(ctx);break;
 case 8:InitializePolicyModeEight(ctx);break;
 }
}
