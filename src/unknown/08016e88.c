#include "ffta/unsigned_types.h"
typedef signed int s32;
struct NativeWindowTileContext {
    u16 *primary,*secondary;
    u8 unknown08[12];
    u16 style;
    u8 stride,palette,unknown18[5];
    u8 first_descriptor,second_descriptor;
};
extern u32 ReadWindowDescriptorSpan(u8) asm("RetailCall_080185B8");

/* Writes the window tiles of [start, end), counting up from one tile. */
#define WRITE_SPAN(tile_base) \
    { \
        u16 *cells; \
        u16 tile; \
        if(window->style&0x800) { \
            cells=window->secondary+row; \
            tile=(window->palette<<12)+74; \
        } else { \
            cells=window->primary+row+window->stride; \
            tile=(window->palette<<12)+(tile_base); \
        } \
        for(i=start;i<end;++i) cells[i]=tile++; \
    }

void Remaining38_00016E88(struct NativeWindowTileContext *window,u16 row,u8 width)
{
    u32 used=0;
    s32 start;
    s32 i;

    if(window->style&0x1420) return;
    if(window->first_descriptor) {
        s32 end;
        used=ReadWindowDescriptorSpan(window->first_descriptor&127);
        if(window->first_descriptor&128) {
            u8 extra=ReadWindowDescriptorSpan(window->second_descriptor&127);
            s32 available=width-extra;
            start=(u8)(available-used-2);
            end=(u8)(available-2);
            used+=extra;
        } else {
            start=1;
            end=(u8)(used+1);
        }
        if((s32)width>(s32)(used+1)) WRITE_SPAN(62)
    }
    if(window->second_descriptor) {
        s32 end;
        u32 span=ReadWindowDescriptorSpan(window->second_descriptor&127);
        if(window->second_descriptor&128) {
            used=0;
            start=1;
            end=(u8)(span+1);
        } else {
            start=(u8)(width-span-1);
            end=(u8)(width-1);
        }
        if((s32)width>(s32)(used+span+1)) WRITE_SPAN(68)
    }
}
