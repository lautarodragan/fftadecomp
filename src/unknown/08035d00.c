
#include "ffta/unsigned_types.h"
typedef signed int s32;
extern u8 NativeCounterScratch[];
extern const u8 NativeCounterFrame[];
extern const u8 NativeCounterVariants[];
struct CounterState { u8 unknown_0000[0x2FBA]; u8 variant; u8 count; };
extern struct CounterState NativeCounterState;
extern void *NativeCounterFontOwner;
extern s32 SignedRemainder(s32,s32) asm("RetailCall_08142950");
extern void CopyCounterFrame(const void *,void *,u32,u32) asm("RetailCall_08005318");
extern void CpuSet(const void *,void *,u32) asm("RetailCall_0814186c");
extern void EncodeCounter(u32,u16) asm("RetailCall_08035cac");
extern u32 RenderNativeStream(void *,u32,const u8 *,u32,u32) asm("RetailCall_08015110");
extern void NotifyCounterMode(u32,u32) asm("RetailCall_0808a604");
/* An address inside the scratch buffer. The offset is this function's own
 * constant: written in place, 256 would share a register with the copy size. */
static inline u8 *ScratchAt(u8 *scratch, u32 offset)
{
    return scratch + offset;
}

void UpdateNativeCounterGlyphTiles(u32) asm("CoreRegion_00035D00");
void UpdateNativeCounterGlyphTiles(u32 mode)
{
    u8 *scratch = NativeCounterScratch;
    u8 *glyph_tiles = ScratchAt(scratch,256);
    const u8 *frame = NativeCounterFrame;
    const u8 *variants = NativeCounterVariants;
    u32 zero;

    CopyCounterFrame(frame,scratch,
                     variants[SignedRemainder(NativeCounterState.variant-1,6)] >> 1,12);
    CpuSet(scratch,(void *)0x06010BC0,256);
    EncodeCounter((u32)scratch,NativeCounterState.count);
    RenderNativeStream((void *)((u32)NativeCounterFontOwner+0xC4C),(u32)glyph_tiles,scratch,0,1);
    if (NativeCounterState.count <= 9) {
        zero = 0;
        CpuSet(&zero,glyph_tiles,0x05000010);
        glyph_tiles = ScratchAt(scratch,260);
    }
    CpuSet(glyph_tiles,(void *)0x06010DC0,16);
    CpuSet(glyph_tiles+32,(void *)0x06010E00,16);
    CpuSet(glyph_tiles+64,(void *)0x06010DE0,16);
    CpuSet(glyph_tiles+96,(void *)0x06010E20,16);
    if (mode == 1) NotifyCounterMode(3,2);
}
