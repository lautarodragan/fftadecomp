typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
struct ProjectedPoint { u16 x, y, depth; };
struct BattleCoordinateNode { u8 unknown00[8]; s16 x, height, y; };
struct CoordinateStep { s32 target_x,target_y,current_x,current_y,angle,rate,step; };
struct BattleCoordinateProgress {
    s16 x,y;
    struct CoordinateStep interpolation;
    struct BattleCoordinateNode *node;
    s32 divisor;
    u16 offset_x,offset_y;
    u8 flags;
};
extern struct BattleCoordinateProgress BattleCoordinateProgress;
extern void ProjectBattleCoordinate(s32,s32,s32,u16 *,u16 *,u16 *);
extern u32 GetBattleCoordinateAngle(s16,s16);
extern s32 DivideBattleCoordinate(s32,s32);
extern void AdvanceBattleCoordinateInterpolation(struct CoordinateStep *);
extern void PublishBattleCoordinates(s32,s16);
#define ABS(value) ((value)<0 ? -(value) : (value))

static inline u16 WrappedCoordinateMagnitude(s32 delta)
{
    u16 magnitude;
    if(delta<0) magnitude=-delta;
    else magnitude=delta;
    /* The native helper-shaped result is first LOW16 unsigned, then the
     * caller interprets that result as signed16 (including -32768). */
    return magnitude;
}
/* This operational pending step is called by the battle controller; the
   projection/interpolation implementations stay behind their existing ABI. */
u32 AdvanceProjectedBattleCoordinate(void) __asm__("CoreFrontier_0009CAF4");
u32 AdvanceProjectedBattleCoordinate(void)
{
    u16 projected_x,projected_y,depth;
    s16 delta_x,delta_y;
    s16 largest;

    ProjectBattleCoordinate(BattleCoordinateProgress.node->x,BattleCoordinateProgress.node->height,BattleCoordinateProgress.node->y,
                            &projected_x,&projected_y,&depth);
    projected_x+=BattleCoordinateProgress.offset_x;
    projected_y+=BattleCoordinateProgress.offset_y;
    BattleCoordinateProgress.interpolation.target_x=(s16)projected_x<<8;
    BattleCoordinateProgress.interpolation.target_y=(s16)projected_y<<8;
    delta_x=projected_x-BattleCoordinateProgress.x;
    delta_y=projected_y-BattleCoordinateProgress.y;
    if(ABS(delta_x)>ABS(delta_y)) largest=ABS(delta_x);
    else largest=ABS(delta_y);
    if(largest<=1) {
        BattleCoordinateProgress.flags&=0xFE;
        return 0;
    }
    if(!(BattleCoordinateProgress.flags&1)) {
        BattleCoordinateProgress.interpolation.angle=(u16)GetBattleCoordinateAngle(delta_x>>8,delta_y>>8)>>8;
        BattleCoordinateProgress.interpolation.current_x=BattleCoordinateProgress.x<<8;
        BattleCoordinateProgress.interpolation.current_y=BattleCoordinateProgress.y<<8;
        BattleCoordinateProgress.flags|=1;
    }
    BattleCoordinateProgress.x=BattleCoordinateProgress.interpolation.current_x>>8;
    BattleCoordinateProgress.y=BattleCoordinateProgress.interpolation.current_y>>8;
    BattleCoordinateProgress.interpolation.step=DivideBattleCoordinate(largest<<8,BattleCoordinateProgress.divisor);
    if(BattleCoordinateProgress.interpolation.step<=255)
        BattleCoordinateProgress.interpolation.step=256;
    if(largest<=7) {
        BattleCoordinateProgress.interpolation.rate=100-(largest*100)/8;
        if(BattleCoordinateProgress.interpolation.rate<=9)
            BattleCoordinateProgress.interpolation.rate=10;
    } else BattleCoordinateProgress.interpolation.rate=10;
    {
        struct BattleCoordinateProgress *state=&BattleCoordinateProgress;
        s16 x,y;

        AdvanceBattleCoordinateInterpolation(&state->interpolation);
        x=state->interpolation.current_x>>8;
        y=state->interpolation.current_y>>8;
        PublishBattleCoordinates(x,y);
    }
    return 1;
}
