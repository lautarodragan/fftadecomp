/* 0x08126B9C UpdateSceneFadeIn */
#include "ffta/unsigned_types.h"
struct HandoffOwner {u8 unknown00[6];u8 completed;};
struct HandoffEvent {u16 state;u8 unknown02[2];struct HandoffOwner *owner;};
struct HandoffWorkspace {struct HandoffOwner *owner;u8 unknown04[4];};
extern u8 gTitleResult;
extern u32 RequestSceneModeTransition(u32,u32);

u32 UpdateSceneFadeIn(void *node,struct HandoffEvent *event,struct HandoffWorkspace *workspace);
u32 UpdateSceneFadeIn(void *node,struct HandoffEvent *event,struct HandoffWorkspace *workspace)
{
 switch(event->state) {
 case 0:
  workspace->owner=event->owner;
  RequestSceneModeTransition(16,15);
  gTitleResult=15;
  break;
 case 1:
  break;
 case 256:
  if(gTitleResult==0)event->state=258;
  break;
 case 258:
  workspace->owner->completed=1;
  event->state=3;
  break;
 }
 return 0;
}
