/* 0x08016E88 DrawWindowLabels */
#include "windows/window.h"

enum { LABEL_NUMBER = 0x7F, LABEL_OTHER_SIDE = 0x80 };
enum { FIRST_LABEL_TILE = 62, SECOND_LABEL_TILE = 68, NOTICE_LABEL_TILE = 74 };

extern u32 GetWindowLabelWidth(u8);

#define WRITE_LABEL(tile_base) \
    { \
        u16 *cells; \
        u16 tile; \
        if(window->flags & WINDOW_NOTICE) { \
            cells=window->inner_tilemap+row; \
            tile=(window->palette<<12) + NOTICE_LABEL_TILE; \
        } else { \
            cells=window->tilemap+row+window->stride; \
            tile=(window->palette<<12)+(tile_base); \
        } \
        for(i=start;i<end;++i) cells[i]=tile++; \
    }

/* The first label is at the left, the second at the right, unless LABEL_OTHER_SIDE. A
 * window that is still too narrow gets none. row: offset of the window in the tilemap. */
void DrawWindowLabels(Window *window, u16 row, u8 width)
{
    u32 used=0;
    s32 start;
    s32 i;

    if(window->flags & (WINDOW_INVISIBLE | WINDOW_CAPTION | WINDOW_BUBBLE)) return;
    if(window->first_label) {
        s32 end;
        used=GetWindowLabelWidth(window->first_label & LABEL_NUMBER);
        if(window->first_label & LABEL_OTHER_SIDE) {
            u8 extra=GetWindowLabelWidth(window->second_label & LABEL_NUMBER);
            s32 available=width-extra;
            start=(u8)(available-used-2);
            end=(u8)(available-2);
            used+=extra;
        } else {
            start=1;
            end=(u8)(used+1);
        }
        if((s32)width>(s32)(used+1)) WRITE_LABEL(FIRST_LABEL_TILE)
    }
    if(window->second_label) {
        s32 end;
        u32 span=GetWindowLabelWidth(window->second_label & LABEL_NUMBER);
        if(window->second_label & LABEL_OTHER_SIDE) {
            used=0;
            start=1;
            end=(u8)(span+1);
        } else {
            start=(u8)(width-span-1);
            end=(u8)(width-1);
        }
        if((s32)width>(s32)(used+span+1)) WRITE_LABEL(SECOND_LABEL_TILE)
    }
}
