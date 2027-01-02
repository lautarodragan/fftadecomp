#include "abi/upstream/shubshub/control_flags.h"
struct Unit {u8 prefix[40];u16 flags;u8 tail[222];};
struct Context {u8 prefix[1000],snapshots[64],gap1064[36],menu_mode,gap1101[2],state,gap1104[1334],selection,previous,gap2440[662],sentinel,gap3103[4330],selected,gap7434[2];struct Unit *unit;};
struct Scene {u8 prefix[148];u16 flags;};
struct Window {u8 prefix[12],width,height,gap14[6];void *data;};
struct Graphics {u8 prefix[4];void *resource;};
extern struct Context *gContext;extern struct Scene gTitleResult;extern struct Unit *gPending,gUnitPool[];extern void *gMenuOwner;extern u8 gActiveWindow,gPaletteBuffer[],gTaskDescriptors[],gTaskStorage[],gTasks[],gVBlankRoutines[];
extern struct Window gBackground2,gBackground3,gBackground0,gBackground1;extern struct Graphics gGraphics;
extern void CpuSet(const void*,void*,u32),WaitForVBlank(void),SetWindowMode(u8),InitializeWindows(void),InitializeGraphics(void),InitializeUnitMenu(void),InitializeRoutines(void*,void*,void*,int),PrepareUnit(struct Unit*,int),WriteSave(u16,u8),SetRoutine(void*,u8,void(*)(void*,u8*)),SetRoutineAtStep(void*,u8,void(*)(void*,u8*),u8),RunRoutines(void*,u8),ReleaseResource(void*,u32),DisposeRoutines(void*),RemoveRoutine(void*,u8),CloseUnitMenu(u8);
extern void CommonCallback(void*,u8*),AbilityCallback(void*,u8*),MenuCallback(void*,u8*),DetailsCallback(void*,u8*),WindowCallback(void*,u8*),AuxiliaryCallback(void*,u8*),TextCallback(void*,u8*);
extern void *GetRecord(u8);extern u8 ReadSave(u16),IsUnitRestricted(struct Unit*);
extern void CallbackB289(void*,u8*);
