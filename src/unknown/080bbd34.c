typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
struct Task;
struct CoordinateCadence {
    s16 x;
    s16 height;
    s16 y;
    /* Physical ordinary-RAM byte; actual signed-value/read boundaries
     * are retained at the use sites, not by global volatile storage. */
    s8 ticks;
    u8 reserved7;
};
/* Raw caller words preserve signed coordinates/phase before the existing
 * implementation consumes LOW16 coordinates and LOW8 parameters. */
extern void EmitCoordinateCadenceEffect(struct Task *,s32,s32,s32,u32,s32);
extern u32 PollTaskStateByte(const struct Task *);

u32 UpdateCoordinateEffectCadence(struct CoordinateCadence *rows,s32 count,
                                   struct Task *owner)
    __asm__("CoreFrontier_000BBD34");
u32 UpdateCoordinateEffectCadence(struct CoordinateCadence *rows,s32 count,
                                   struct Task *owner)
{
    u32 pending=0;
    s32 index;

    if(owner==0)
        return 0;
    for(index=0;index<count;index++,rows++) {
        if(rows->ticks!=0) {
            pending=1;
            switch(rows->ticks) {
            case 16:
                EmitCoordinateCadenceEffect(owner,rows->x,rows->height,rows->y,4,4);
                break;
            case 12:
                EmitCoordinateCadenceEffect(owner,rows->x,rows->height,rows->y,5,4);
                break;
            case 8:
                EmitCoordinateCadenceEffect(owner,rows->x,rows->height,rows->y,6,4);
                break;
            case 4:
                EmitCoordinateCadenceEffect(owner,rows->x,rows->height,rows->y,7,4);
                break;
            }
            rows->ticks--;
        }
    }
    if((u8)PollTaskStateByte(owner)==0)
        pending=1;
    return pending;
}
