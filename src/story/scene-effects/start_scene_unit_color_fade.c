/* 0x08126B08 StartSceneUnitColorFade */
#define ADDRESS_0812682D 0x0812682d

#include "ffta/unsigned_types.h"
struct ActorSlotEvent {u32 unknown0,unknown4,selector,unknown12,unknown16;u16 first,condition,delay,unknown26;};
extern void *AddSceneTask(void *,u16,const struct ActorSlotEvent *,void *);
void StartSceneUnitColorFade(u8 selector,u8 first,u8 condition,u8 delay) {
 struct ActorSlotEvent event;
 event.selector=selector;
 event.first=first;
 event.condition=condition;
 event.delay=delay;
 AddSceneTask((void *)ADDRESS_0812682D,72,&event,0);
}
