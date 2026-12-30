#include "ffta/unsigned_types.h"
extern u8 *NativeWindowContext;
extern u8 NativeWindowBufferState[];
extern u8 NativeWindowLayouts[];
extern void *ConfigureNativeWindowRecord(u32,u8,u32,u32,u8 *,u8 *,u8 *,u8 *,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32) asm("RetailCall_0808a268");
extern void RenderNativeFixedPanelFrame(volatile u16 *,u32,u32,u32,u32,u32,u32) asm("RetailCall_08016344");
extern void FillNativeFixedPanelRows(volatile u16 *,u32,u32,u32,u32,u32,u32) asm("RetailCall_08016560");
extern u32 BeginNativeFixedPanelOperation(u32,u16) asm("RetailCall_0808a604");
extern u16 *ResolveNativeWindowTilemap(u32,u32,u32,u32) asm("RetailCall_0808b8e4");
extern void WriteNativeWindowTilePairs(u32,u16 *,u16,u16,u16) asm("RetailCall_0808b7c0");
extern void FillNativeWindowHalfwords(const void *,void *,u32) asm("RetailCall_0814186c");
void InitializeNativeFixedPanelWindow(void) asm("CoreRegion_00039D1C");
void InitializeNativeFixedPanelWindow(void)
{
    u8 *context=NativeWindowContext;
    u32 context_148=*(u32 *)(context+148);
    u32 context_144=*(u32 *)(context+144);
    u8 *buffer_state;
    u8 *layout_state;
    register volatile u16 *frame_output asm("r0");
    u16 *zero_address;
    void *fill_destination;
    u8 *buffer;
    u32 columns;
    u32 rows;
    u16 zero;
    u16 *tiles;
    buffer_state=NativeWindowBufferState;
    buffer=*(u8 **)(buffer_state+20);
    ConfigureNativeWindowRecord(5,12,context_148,context_144,
        buffer,buffer+120,0,0,9,9,12,5,9,9,12,5,12,5);
    layout_state=NativeWindowLayouts;
    frame_output=*(volatile u16 **)(layout_state+408);
    columns=layout_state[420];
    rows=layout_state[421];
    RenderNativeFixedPanelFrame(frame_output,columns,rows,192,columns,5,12);
    frame_output=*(volatile u16 **)(layout_state+404);
    FillNativeFixedPanelRows(frame_output,12,5,192,12,1,12);
    zero_address=&zero;
    *zero_address=0;
    fill_destination=(void *)0x0600afe0;
    FillNativeWindowHalfwords(zero_address,fill_destination,0x01000180);
    tiles=ResolveNativeWindowTilemap(5,1,1,2);
    WriteNativeWindowTilePairs(5,tiles,0x185,10,0xc000);
    BeginNativeFixedPanelOperation(5,2);
}
