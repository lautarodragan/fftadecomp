#include "ffta/unsigned_types.h"
struct TransitionEvent {u8 unknown0[8];u8 active;};
struct TransitionGroup {u8 unknown0[12];struct TransitionEvent *event;};
struct TransitionTimer {u8 unknown0[2];u8 mode;u8 unknown3[285];u16 active,duration;};
extern struct TransitionGroup gTransitionGroup;
extern struct TransitionTimer gLink;
extern u8 ReadMenuMode(u16);
extern void UpdateMenuTransition(void);
extern void StopLink(void);
void PollMenuTransitionTimer(void)
{
 u32 mode=ReadMenuMode(13);
 if(mode==1) {
  UpdateMenuTransition();
  if(gTransitionGroup.event->active) {
   if(gLink.active || (gLink.duration>60 && gLink.mode!=3)) {
    StopLink();
    gLink.active=mode;
    gLink.duration=300;
   }
  }
 }
}
asm(".global CoreGlobal36_0002304C\n.thumb_set CoreGlobal36_0002304C, PollMenuTransitionTimer\n\n\n\n\n");
