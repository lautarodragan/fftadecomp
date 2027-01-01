#define ADDRESS_080D82E1 0x080d82e1

#include "ffta/unsigned_types.h"
typedef signed char s8;
typedef signed short s16;
struct GridRecord {u8 unknown0[10];s8 x,y;};
struct PositionEffectEvent {u32 unknown0;s16 *point;u32 unknown8,unknown12,unknown16;u16 delay,mask;u32 unknown24;};
extern unsigned TriggerImmediateRecordEffect(void *,u16);
extern unsigned RecordHasEffectFlag(void *,u16);
extern struct GridRecord *GetEffectRecordIdentity(void *);
extern unsigned ReadGridHeight(u8,u8);
extern void ConvertEffectGridToWorld(s16,u8,s16,s16 *,s16 *,s16 *);
extern void *CreateDelayedEffectTask(void *,u16,const struct PositionEffectEvent *,void *);
extern unsigned ReadEffectTargetRowCount(void *);
static inline void ReadEffectGridPosition(void *record,s16 *x,s16 *y) {
 struct GridRecord *identity=GetEffectRecordIdentity(record);
 *x=identity->x;
 *y=identity->y;
}
unsigned TriggerRecordPositionEffect(void *record,u16 mask,u16 delay,void *parent)
{
 struct PositionEffectEvent event;
 s16 grid_x, grid_y;


 if(delay==0) return (u8)TriggerImmediateRecordEffect(record,mask);
 if((u8)RecordHasEffectFlag(record,32)==0) return (u8)ReadEffectTargetRowCount(record);
 ReadEffectGridPosition(record,&grid_x,&grid_y);
 {
 s16 world[3];
 ConvertEffectGridToWorld(grid_x,ReadGridHeight(grid_x,grid_y),grid_y,&world[0],&world[1],&world[2]);
 event.point=world;
 event.delay=delay;
 event.mask=mask;
 CreateDelayedEffectTask((void *)ADDRESS_080D82E1,12,&event,parent);
 }
 return 0;
}
