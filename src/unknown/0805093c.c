#include "ffta/unsigned_types.h"
typedef signed char s8;
typedef signed short s16;
extern u8 gInputState[];
extern void ResetInputRepeat(u8*);
extern u32 QueryClampedRow(u8*,u32);
extern u32 GetDataEndRaw(u8*);
extern u32 GetVisibleCount(u8*);
extern u32 CanShiftSelection(u8*,u32);
extern void MarkMenuRow(u8*,u8);
extern void MoveMenuCursor(u8*,u8,u32,u8);
extern void MoveMenuPage(u8*,u8);
extern void RequestMenuFeedback(u32);

struct MenuCursor { u8 unknown_00[17]; u8 row; };
u32 HandleMenuVerticalSelection(u8 *context,u16 pressed,u16 modifier) __asm__("CoreRegion_0005093C");
u32 HandleMenuVerticalSelection(u8 *context,u16 pressed,u16 modifier)
{
    u8 *list=context+72;
    struct MenuCursor *cursor=(struct MenuCursor *)(context+104);
    s8 row;
    s8 next_row;

    if (pressed&128) {
        ResetInputRepeat(gInputState);
        if ((modifier&512) && context[8]!=1) {
            MoveMenuPage(context,128);
            return 0;
        }
        row=cursor->row;
        if ((u16)QueryClampedRow(list,row)<(s16)GetDataEndRaw(list))
            MarkMenuRow(context,(u8)row);
        next_row=row+1;
        if (next_row<(u16)GetVisibleCount(list)) {
            if (context[10]>1)
                RequestMenuFeedback(109);
            MoveMenuCursor(context,128,next_row,0);
            return 0;
        }
        if ((u8)CanShiftSelection(list,128)==0)
            return 0;
        RequestMenuFeedback(109);
        MoveMenuCursor(context,128,next_row,1);
        {
            u32 committed=0xfffd;

            *(u16*)(context+6)=committed;
        }
        return 1;
    }
    if (pressed&64) {
        ResetInputRepeat(gInputState);
        if (modifier&512) {
            MoveMenuPage(context,64);
            return 0;
        }
        row=cursor->row;
        if ((u16)QueryClampedRow(list,row)!=0)
            MarkMenuRow(context,(u8)row);
        next_row=row-1;
        if (next_row>=0) {
            if (context[10]>1)
                RequestMenuFeedback(109);
            MoveMenuCursor(context,64,next_row,0);
            return 0;
        }
        if ((u8)CanShiftSelection(list,64)==0)
            return 0;
        RequestMenuFeedback(109);
        MoveMenuCursor(context,64,next_row,1);
        {
            u32 committed=0xfffd;

            *(u16*)(context+6)=committed;
        }
        return 1;
    }
    return 0;
}
