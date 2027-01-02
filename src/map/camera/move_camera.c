/* 0x0801B938 MoveCamera */
#include "ffta/unsigned_types.h"
typedef signed short s16;
struct Curve {int words[11];};
struct CoordinateMotion {
    u8 unknown0[36];u16 x,y;u8 unknown40[12];
    u8 moving,done;u16 target_x,target_y,speed;
    struct Curve x_curve,y_curve;
};
typedef char CurveSize[sizeof(struct Curve)==44?1:-1];
extern struct CoordinateMotion gMapView;
extern u32 BiosSquareRoot(u32);
extern int BiosDivide(int,int);
extern int BiosRemainder(int,int);
extern void InitializeCurve(struct Curve *,int,int,int,int);
u32 MoveCamera(u16 target_x,u16 target_y)
{
    s16 dx,dy;
    int x,y;
    u16 current_x,current_y;
    u16 distance,duration;
    if((s16)target_x == (s16)gMapView.x &&
       (s16)target_y == (s16)gMapView.y)return 0;
    current_x=gMapView.x;
    x=(s16)target_x;
    dx=(s16)(x-current_x);
    current_y=gMapView.y;
    y=(s16)target_y;
    dy=(s16)(y-current_y);
    distance=(u16)BiosSquareRoot(((u32)(dx*dx)+(u32)(dy*dy))<<8);
    distance>>=4;
    duration=BiosDivide(distance,gMapView.speed);
    if(BiosRemainder(distance,gMapView.speed))duration++;
    gMapView.target_x=target_x;
    gMapView.target_y=target_y;
    InitializeCurve(&gMapView.x_curve,(s16)gMapView.x,0,
                    x,duration-1);
    InitializeCurve(&gMapView.y_curve,(s16)gMapView.y,0,
                    y,duration-1);
    gMapView.moving=1;
    gMapView.done=0;
    return duration;
}
