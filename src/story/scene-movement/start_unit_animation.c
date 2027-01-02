/* 0x08126EA4 StartUnitAnimation */
#include "ffta/unsigned_types.h"
struct ActionEvent {
    u32 event;
    u8 *owner;
    u32 untouched[3];
    u16 selector, argument, mode, untouched26;
};
extern void *AddSceneTask(void *,u16,struct ActionEvent *,void *);
extern u8 UpdateUnitAnimation[];

void StartUnitAnimation(u8 *owner,u8 selector,u32 argument,u8 mode);
void StartUnitAnimation(u8 *owner,u8 selector,u32 argument,u8 mode)
{
    struct ActionEvent event;
    owner[6]=0;
    event.owner=owner;
    event.selector=selector;
    event.argument=argument;
    event.mode=mode;
    AddSceneTask(UpdateUnitAnimation,12,&event,0);
}
