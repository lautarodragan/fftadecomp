#include "jobs/interfaces/08070604_bindings.h"

#define SHADOW g_control_flags_03000940

void CoreGlobal36_00070604(void *unused,u8 *state)
{
 int record;

 gContext->state=*state;
 switch(*state) {
 case 0: {
  u16 clear_a=0;
  u16 clear_b;

  CpuSet(&clear_a,gScratch,0x01000100);
  clear_b=0;
  CpuSet(&clear_b,gScratch+512,0x01000100);
  Synchronize();
  *state=3;
  break;
 }
 case 4:
  *state=3;
  break;
 case 3:
  gActiveWindow=255;
  SetWindowMode(1);
  InitializeWindows();
  InitializeGraphics();
  Synchronize();
  for(record=14;record<=15;++record) CpuSet(GetRecord((u8)record),(u8*)gContext+1000+(record-14)*32,16);
  Synchronize();
  InitializeUnitMenu();
  SHADOW.bg0vofs=SHADOW.bg1vofs=0;
  SHADOW.bg0hofs=SHADOW.bg1hofs=0;
  gContext->unit=gPending;
  gContext->selected=0;
  gContext->sentinel=255;
  InitializeTasks(gTasks,gTaskDescriptors,gTaskStorage,8);
  PrepareUnit(gContext->unit,((gContext->unit->flags>>15)^1));
  switch(ReadSave(51)) {
  case 0:
   gContext->menu_mode=1;
   if(gScene.flags&2)gMenuOwner=0;
   if(!IsUnitRestricted(gContext->unit) && (gScene.flags&2) && !(gContext->unit->flags&8192)) {
    gContext->previous=((int)gPending-(int)gUnitPool)/264;
    gContext->selection=gContext->previous;
    RegisterTask(gTasks,0,AbilityCallback);
   } else {
    CpuSet(GetRecord(5),(u8*)gContext+712,16);
    RegisterTask(gTasks,0,MenuCallback);
   }
   break;
  case 1:
   gContext->menu_mode=1;
   gMenuOwner=0;
   RegisterTask(gTasks,0,MenuCallback);
   break;
  case 2:
   gContext->menu_mode=1;
   gMenuOwner=0;
   RegisterTask(gTasks,0,MenuCallback);
   break;
  case 3:
   gContext->menu_mode=1;
   gMenuOwner=0;
   RegisterTask(gTasks,0,MenuCallback);
   break;
  case 4:
   gContext->menu_mode=1;
   gMenuOwner=0;
   RegisterTask(gTasks,0,MenuCallback);
   break;
  case 5:
   gContext->menu_mode=1;
   gMenuOwner=0;
   RegisterTask(gTasks,0,MenuCallback);
   break;
  default:
   WriteSave(51,6);
   gContext->menu_mode=1;
   gMenuOwner=0;
   RegisterTask(gTasks,0,MenuCallback);
   break;
  }
  RegisterTask(gTasks,1,CommonCallback);
  RegisterTask(gTasks,2,CommonCallback);
  RegisterTask(gTasks,3,CommonCallback);
  RegisterChild(gTasks,4,DetailsCallback,3);
  RegisterTask(gTasks,7,CommonCallback);
  if(gMenuOwner)RegisterChild(gTasks,5,WindowCallback,1);
  else RegisterTask(gTasks,5,WindowCallback);
  RegisterTask(gTasks,6,AuxiliaryCallback);
  RegisterTask(gCallbackSystem,0,TextCallback);
  RegisterTask(gCallbackSystem,1,CallbackB289);
  *state=5;
  break;
 case 5:
  PollTasks(gTasks,8);
  *state=gContext->state;
  break;
 case 254: {
  u16 fill_a,fill_b,fill_c,fill_d;

  fill_a=1;
  CpuSet(&fill_a,gWindowA.data,(gWindowA.width*gWindowA.height)|0x01000000);
  fill_b=1;
  CpuSet(&fill_b,gWindowB.data,(gWindowB.width*gWindowB.height)|0x01000000);
  fill_c=0;
  CpuSet(&fill_c,gWindowC.data,(gWindowC.width*gWindowC.height)|0x01000000);
  fill_d=0;
  CpuSet(&fill_d,gWindowD.data,(gWindowD.width*gWindowD.height)|0x01000000);
  ReleaseResource(gGraphics.resource,64);
  StopTasks(gTasks);
  StopTask(gCallbackSystem,0);
  StopTask(gCallbackSystem,1);
  CloseUnitMenu(1);
  *state=255;
  break;
 }
 case 255:
  break;
 }
}
