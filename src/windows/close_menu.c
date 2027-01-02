/* 0x0802A290 CloseMenu */
typedef unsigned char u8;
typedef unsigned int u32;
extern void CloseWindow(void *,u32);
extern void SetListCursorFlags(void *,u8);
void CloseMenu(u8 *control,u32 mode);
void CloseMenu(u8 *control,u32 mode) { CloseWindow(control,(u8)mode); SetListCursorFlags(control+76,0); SetListCursorFlags(control+96,0); }
