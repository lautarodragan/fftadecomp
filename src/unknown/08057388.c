#include "ffta/unsigned_types.h"
typedef signed char s8;
typedef struct NativeTextList { u8 opaque00[21]; u8 row_width; } NativeTextList;
typedef struct NativeRowWorkspace { u8 opaque00[16]; u8 *buffer; } NativeRowWorkspace;
extern NativeRowWorkspace NativeRowBufferWorkspace;
extern u8 *NativeRowTextRoot;
extern u32 GetNativeListRow(NativeTextList *,u32) asm("RetailCall_08017b9c");
extern void ClearNativeTextRow(void *,u16) asm("RetailCall_08013a88");
extern u32 ProcessNativeRowText(void *,u32,const u8 *,u32,u32) asm("RetailCall_08015110");
static inline void DrawTextRow(const u8 *content,NativeTextList *list,s8 row,u8 style)
{
    u8 *buffer = NativeRowBufferWorkspace.buffer + ((u32)(u16)GetNativeListRow(list,row) << 5);
    ClearNativeTextRow(buffer,2*list->row_width);
    ProcessNativeRowText(NativeRowTextRoot+6600,(u32)buffer,content,style,1);
}
void DrawAlternateNativeListTextRow(const u8 *,NativeTextList *,u32,u32) asm("SceneTaskDependency_00057388");
void DrawAlternateNativeListTextRow(const u8 *encoded_text,NativeTextList *list,
                         u32 row_input,u32 style_input)
{
    DrawTextRow(encoded_text,list,row_input,style_input);
}
