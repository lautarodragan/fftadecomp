#include "ffta/types.h"
struct PathPoint { s32 x:8; s32 unknown_1:8; s32 y:8; s32 unknown_3:8; };
struct PathDelta { s16 x; s16 y; };
extern u32 *ReadPathSample(u32 *,u32,u32,u32);
extern u32 BiosPathArcTan2(s32,s32);

u32 GetPathSegmentOrientation(u32 incoming_reverse,u32 incoming_table,u32 incoming_start) __asm__("CoreRegion_00044D90");
u32 GetPathSegmentOrientation(u32 incoming_reverse,u32 incoming_table,u32 incoming_start)
{
    u32 current;
    u32 next;
    struct PathDelta total;
    u8 reverse = incoming_reverse;
    u8 table = incoming_table;
    u8 start = incoming_start;
    u8 index;
    u32 point;

    total.x = 0;
    total.y = 0;
    for (index = 0; index < 5; index++) {
        ReadPathSample(&current,reverse,table,(u8)(start+index));
        point = current;
        if (point == 0)
            break;
        ReadPathSample(&next,reverse,table,(u8)(start+index+1));
        if (next == 0)
            break;
        total.x += (s8)next-(s8)point;
        total.y += (s8)(next>>16)-(s8)(point>>16);
    }
    return (((u32)(u16)BiosPathArcTan2(total.x,total.y)>>13)-2)&7;
}
