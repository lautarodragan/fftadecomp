#define ADDRESS_0804F939 0x0804f939

typedef unsigned char u8;
struct MenuExitContext {u8 unknown0[9];u8 continuation;u8 unknown10[10];u8 mode;u8 unknown21[7];u8 panel[76];u8 cursor[0];};
extern void CloseWindow(void *,unsigned);
extern void SetListCursorFlags(void *,unsigned);
extern unsigned RegisterMenuExit(void *,void *);

void BeginMenuPanelExit(struct MenuExitContext *ctx) {
 CloseWindow(ctx->panel,ctx->mode);
 SetListCursorFlags(ctx->cursor,0);
 ctx->continuation=RegisterMenuExit((void *)ADDRESS_0804F939,ctx);
}
