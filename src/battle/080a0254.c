
#include "battle/interfaces/080a0254_bindings.h"


static inline u32 WithinManhattanRange(u8 source_x,u8 source_y,u8 target_x,u8 target_y,int range)
{
    u32 within=0;
    int delta_x=target_x-source_x;
    int delta_y;
    if (delta_x<0) delta_x=-delta_x;
    delta_y=target_y-source_y;
    if (delta_y<0) delta_y=-delta_y;
    if (delta_x+delta_y<=range) within=1;
    return within;
}

static inline int AbsoluteDifference(u8 first,u8 second)
{
    int difference=first-second;

    if (difference<0) difference=-difference;
    return difference;
}

u32 IsAbilityTargetWithinGeometry(const void *unit,u8 source_x,u8 source_y,u8 target_x,u8 target_y,u16 ability,u16 constraint,u8 mode) __asm__("CoreRegion30_000A0254");
u32 IsAbilityTargetWithinGeometry(const void *unit,u8 source_x,u8 source_y,u8 target_x,u8 target_y,u16 ability,u16 constraint,u8 mode)
{
    u16 shape;
    s16 height_limit,range;
    u8 cell_flags;
    /* First the populated flag, later the source cell's height. */
    u8 value;
    s16 delta_x,delta_y;
    u16 maximum;

    if (ReadValidatedGridHeight((s8)target_x,(s8)target_y)<=0) return 0;
    if (ReadValidatedGridHeight((s8)source_x,(s8)source_y)<=0) return 0;
    value=IsGridCellPopulated(target_x,target_y);
    if (!value) return 0;
    cell_flags=ReadGridFlags(target_x,target_y);
    if (cell_flags&1) return 0;
    if (cell_flags&8) return 0;
    if (ability) {
        if (GetAbilityProperty(ability,4)&128) ability=0;
    }
    if (!ability)
        return CheckWeaponTargetRange(unit,(s8)source_x,(s8)source_y,(s8)target_x,(s8)target_y,constraint,mode);
    shape=ReadAbilityTargetShape(unit,ability,constraint,1);
    height_limit=GetAbilityProperty(ability,8);
    range=GetAbilityProperty(ability,7)&0xff3f;
    if (height_limit!=0) {
        int difference;

        value=ReadGridHeight(source_x,source_y);
        difference=value-(u8)ReadGridHeight(target_x,target_y);
        if (difference<0) difference=-difference;
        if (difference>height_limit) return 0;
    }
    switch(shape&112) {
    case 0: case 16: case 48: {
        u16 delta_x=AbsoluteDifference(source_x,target_x);
        u16 delta_y=AbsoluteDifference(source_y,target_y);

        if (delta_x!=0 && delta_y!=0) return 0;
        if (range==0) return 1;
        return WithinManhattanRange(source_x,source_y,target_x,target_y,range);
    }
    case 32: {

        delta_x=AbsoluteDifference(source_x,target_x);
        delta_y=AbsoluteDifference(source_y,target_y);
        if (delta_x>=delta_y) maximum=delta_x;
        else maximum=delta_y;
        if (delta_x==delta_y) return 0;
        if ((s16)maximum<=range) return 1;
        return 0;
    }
    case 64:
        if (range==0) return 1;
        return WithinManhattanRange(source_x,source_y,target_x,target_y,range);
    default:
        return 1;
    }
}
