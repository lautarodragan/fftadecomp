typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;
struct MenuTarget {u8 x,y;u8 opaque[18];};
struct TargetContext {
    u8 unknown_000[0x67c];
    struct MenuTarget *targets;
    u8 unknown_680[0xf3c-0x680];
    u8 dwell;
};
extern struct TargetContext *gTargetContext;
extern u8 gTargetFeatures;

static inline u8 HasFirstRegion(const u8 *features) { return *features&1; }

/* Finds the menu target whose box holds (x, y), moves the position one step
 * towards the target and returns its number, or 0. */
unsigned CoreRegion_0003616C(s16 *x,s16 *y)
{
    int i;

    for(i=0;i<30;++i) {
        int tx=gTargetContext->targets[i].x*8;
        int ty;
        if(*x<tx-4 || *x>tx+20) continue;
        ty=gTargetContext->targets[i].y*8;
        if(*y<ty-8 || *y>ty+16) continue;
        if(!HasFirstRegion(&gTargetFeatures) && i==8) return 0;
        if(!(gTargetFeatures&2) && i==27) return 0;
        if(*x==tx+8 && *y==ty+8) {
            if(gTargetContext->dwell<=29) ++gTargetContext->dwell;
            return i+1;
        } else if(gTargetContext->dwell==0) {
            if(*x<tx+8) ++*x;else if(*x>tx+8) --*x;
            if(*y<ty+8) ++*y;else if(*y>ty+8) --*y;
        }
        return i+1;
    }
    return 0;
}
