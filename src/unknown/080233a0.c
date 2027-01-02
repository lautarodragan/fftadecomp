#include "ffta/unsigned_types.h"
struct SceneRequest { u8 phase, active, pending, selection; u16 command; u8 step; };
extern struct SceneRequest gTitleResult;
extern void *GetSceneTask(u32 slot);
extern void RequestSceneTaskClose(void *task);
u32 RouteSelectedSceneCommand(u8 command)
{
 switch(command) {
 case 4:
  gTitleResult.command=command;
  gTitleResult.step=0;
  return 16;
 case 13: case 14: case 15:
  gTitleResult.command=command;
  gTitleResult.selection=command+249;
  gTitleResult.step=0;
  return 17;
 case 10:
  gTitleResult.command=command;
  RequestSceneTaskClose(GetSceneTask(1));
  gTitleResult.step=0;
  return 18;
 case 1:
  gTitleResult.command=command;
  gTitleResult.selection=2;
  gTitleResult.step=0;
  return 19;
 case 3:
  gTitleResult.command=command;
  gTitleResult.selection=3;
  gTitleResult.step=0;
  return 20;
 case 2:
  gTitleResult.command=command;
  gTitleResult.step=0;
  return 21;
 default:
  gTitleResult.pending=0;
  gTitleResult.active=0;
  return 1;
 }
}
