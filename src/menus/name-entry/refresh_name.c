/* 0x0812AE8C RefreshName */
#include "ffta/unsigned_types.h"
struct NativeNameTileContext {
    u8 prefix[0x300];
    u8 *tile_buffer;
    u8 unknown_304[14];
    u8 edited_name[18];
};
extern void DrawText(void *,void *,const u8 *,u32,u32,u32,u32);
extern void CpuSet(const volatile void *,void *,u32);
extern void *TakeNameEntryTransfer(struct NativeNameTileContext *);
extern void QueueDmaCopy32(void *,const void *,void *,u32);

void RefreshName(struct NativeNameTileContext *);
void RefreshName(struct NativeNameTileContext *editor)
{
    u8 index;
    volatile u16 zero;
    void *surface;
    DrawText((u8 *)editor+8,editor->tile_buffer,editor->edited_name,10,0,0,1);
    for(index=0;index<=8;index++) {
        if(editor->edited_name[index*2]==0x40 && editor->edited_name[index*2+1]==0x73) {
            zero=0;
            CpuSet(&zero,editor->tile_buffer+((u32)index<<7),0x01000040);
        }
    }
    surface=TakeNameEntryTransfer(editor);
    QueueDmaCopy32(surface,editor->tile_buffer,(void *)0x06016600,288);
}
