#define ADDRESS_02002FC4 0x02002fc4

typedef unsigned char u8;typedef signed char s8;typedef signed short s16;typedef unsigned short u16;typedef unsigned int u32;

struct MissionRecord { u8 unknown_0[4]; u16 mission:9; u16 unknown_4_9:7; } __attribute__((packed));
struct MissionSelection { u16 mission:10; u16 unknown_0_10:6; } __attribute__((packed));
struct MissionRecords { u8 unknown_000[0x21e]; struct MissionRecord entries[1]; } __attribute__((packed));
struct MenuData {
 u16 flag_0:1;
 u16 flag_1:1;
 u16 unknown_000_2:5;
 u16 field_000_7:2;
 u16 unknown_001_1:7;
 u8 unknown_002[28];
 u16 selected;
 u16 mission;
 u16 second_mission;
 struct MissionSelection *selections[16];
 u8 field_100;
 u8 field_101;
 u8 unknown_066[38];
 u8 field_140;
 u8 field_141;
 u8 unknown_08e:5;
 u8 field_142_5:1;
 u8 unknown_08e_6:2;
 u8 unknown_08f[21];
 u16 field_164;
 u8 unknown_0a6[3];
 u8 mode;
 u8 selection;
 u8 unknown_0ab;
 u8 continuation;
 u8 previous_mode;
};
struct MenuContext {
 struct MissionRecords *records;
 struct MenuData *data;
 u8 unknown_008[120];
 u8 field_128;
 u8 exit_code;
 u8 unknown_082[2];
 u8 field_132;
 u8 unknown_085[25];
 u16 timer;
};
struct MissionDefinition { u8 unknown_00[18]; u16 kind; u8 unknown_14[45]; u16 flags; u8 unknown_43[3]; } __attribute__((packed));
extern void *StateBuffer __asm__("StateBuffer");
extern struct MenuContext *Context __asm__("Context");extern u8 Task[] __asm__("Task"),TaskGraphics[] __asm__("TaskGraphics"),TaskData[] __asm__("TaskData"),Callbacks[] __asm__("Callbacks");extern u8 *Preview[] __asm__("Preview");extern u8 MissionDefinitions[] __asm__("MissionDefinitions"),MessageState[] __asm__("MessageState");extern u8 PoolStorage[] __asm__("PoolStorage");extern void *Pool __asm__("Pool"),*Offered __asm__("Offered");extern u32 StateSize __asm__("StateSize");extern u8 Next __asm__("Next"),Following __asm__("Following");
void Reset(void) __asm__("RetailCall_08031060");void Initialize(void) __asm__("RetailCall_08030e50");void Setup(void) __asm__("RetailCall_08031348");void SetupMode(u32) __asm__("RetailCall_08030088");void CreateTask(void*,void*,void*,u32) __asm__("RetailCall_08006a7c");void FinishSetup(void) __asm__("RetailCall_08031698");void Restore(void) __asm__("RetailCall_08031714");void SetupMission(void) __asm__("RetailCall_080312a8");void SetupAlternate(void) __asm__("RetailCall_080312cc");void Register(void*,u32,void(*)(u32,u8*)) __asm__("RetailCall_08006adc");void CallbackA(u32,u8*) __asm__("Callback_0803155c"),CallbackB(u32,u8*) __asm__("Callback_0808b288"),CallbackC(u32,u8*) __asm__("Callback_0803197c");void InitMission(void) __asm__("RetailCall_08034e34");void *FindMission(u16) __asm__("RetailCall_080d2de0");void CommitMission(void*,u16) __asm__("RetailCall_080d1e70");u32 Flag(u32) __asm__("RetailCall_080c95a8");u32 SelectContinuation(u32,u32) __asm__("RetailCall_08036034");void ModeReset(void) __asm__("RetailCall_08141708");void ContinueMission(void) __asm__("RetailCall_08030168");void SetScene(u32) __asm__("RetailCall_08009afc");void SetTransition(u32) __asm__("RetailCall_080038e8");void SetFlag(u32,u32) __asm__("RetailCall_080c9574");void PreviewStop(void*,u32) __asm__("RetailCall_0804c834");void SetMode(u32) __asm__("RetailCall_08141748");void Cleanup(void) __asm__("RetailCall_080316d0");void Destroy(void*) __asm__("RetailCall_08006b5c");void Release(void) __asm__("RetailCall_08031264");void *PoolInit(void*,u32) __asm__("RetailCall_080070c8");void *Allocate(void*,u32) __asm__("RetailCall_08007138");void SetTransitionPair(u32,u32) __asm__("RetailCall_08003900");void ConfigureBuffer(void*,u32) __asm__("RetailCall_08137b20");void SelectScene(u32) __asm__("RetailCall_080038c8");void DestroyChild(void*,u32) __asm__("RetailCall_080069f4");void Animate(u32,u8) __asm__("RetailCall_0804bddc");void PoolFree(void*) __asm__("RetailCall_0800718c");
#define DATA (Context->data)
#define DEFINITION(id) ((struct MissionDefinition *)(MissionDefinitions+(id)*70))

static inline const struct MissionRecord *GetMissionRecord(const u8 *records,const struct MenuData *data)
{
 records+=data->selection*6;
 records+=0x21e;
 return (const struct MissionRecord *)records;
}

static inline void AllocateState(void **state_buffer,u32 size)
{
 *state_buffer=Allocate(Pool,size);
 StateSize=size;
}

static inline void AllocateConfiguredState(void **state_buffer,u32 size)
{
 *state_buffer=Allocate(Pool,size);
 ConfigureBuffer(*state_buffer,1);
 StateSize=size;
}

void CoreGlobal36_00030200(u32 unused,u8 *state)
{
 switch(*state) {
 case 1:
  Reset();
  Initialize();
  Setup();
  SetupMode(1);
  CreateTask(Task,TaskGraphics,TaskData,5);
  FinishSetup();
  Context->field_132=0;
  DATA->field_142_5=0;
  DATA->field_140=0;
  Register(Callbacks,0,CallbackA);
  Register(Callbacks,1,CallbackB);
  *state=2;
  break;
 case 0:
  Reset();
  Initialize();
  Setup();
  SetupMode(0);
  CreateTask(Task,TaskGraphics,TaskData,5);
  FinishSetup();
  Context->field_132=0;
  DATA->field_164=0;
  DATA->mode=0;
  DATA->mission=0;
  DATA->field_100=0;
  DATA->field_101=0;
  DATA->field_142_5=1;
  DATA->field_140=3;
  MessageState[20]=128;
  MessageState[21]=0;
  Register(Callbacks,0,CallbackA);
  Register(Callbacks,1,CallbackB);
  *state=2;
  break;
 case 2:
  Restore();
  DATA->field_141=0;
  DATA->flag_0=0;
  Context->field_128=0;
  Context->field_132=0;
  *state=15;
  break;
 case 12:
  Restore();
  DATA->flag_0=0;
  Context->field_128=0;
  Context->field_132=56;
  *state=15;
  break;
 case 3:
  Reset();
  SetupMission();
  Initialize();
  Setup();
  SetupMode(1);
  FinishSetup();
  CreateTask(Task,TaskGraphics,TaskData,5);
  Register(Callbacks,0,CallbackA);
  Register(Callbacks,1,CallbackB);
  DATA->field_000_7=0;
  DATA->field_142_5=0;
  DATA->flag_1=0;
  if(DATA->mode==0) {
   InitMission();
   *state=2;
   break;
  }
  if(DATA->mode==1) {
   CommitMission(FindMission(DATA->mission),1);
   if(DEFINITION(DATA->mission)->kind==1664) {
    DATA->field_142_5=1;
    DATA->field_140=Flag(128);
   }
   DATA->continuation=SelectContinuation(0,1);
   DATA->field_164=0;
   DATA->mode=0;
   *state=2;
   break;
  }
  ModeReset();
  if(DATA->mode!=3 && DATA->selected) {
   struct MissionSelection *selected=DATA->selections[DATA->selected];

   if(DEFINITION(selected->mission)->flags&2048) {
    *state=2;
    break;
   }
  }
  if(DATA->mode==2) {
   DATA->previous_mode=DATA->mode;
   *state=2;
  } else if(DATA->mode==4) {
   DATA->mission=GetMissionRecord((u8*)Context->records,DATA)->mission;
   DATA->second_mission=65535;
   DATA->previous_mode=DATA->mode;
   *state=2;
  } else if(DATA->mode==5) {
   DATA->mission=GetMissionRecord((u8*)Context->records,DATA)->mission;
   DATA->second_mission=65535;
   DATA->previous_mode=DATA->mode;
   *state=2;
  } else if(DATA->mode==3) {
   DATA->continuation=SelectContinuation(1,3);
   DATA->previous_mode=DATA->mode;
   ContinueMission();
   *state=2;
  }
  break;
 case 6:
  Reset();
  SetupAlternate();
  Initialize();
  Setup();
  SetupMode(1);
  FinishSetup();
  CreateTask(Task,TaskGraphics,TaskData,5);
  Register(Callbacks,0,CallbackA);
  Register(Callbacks,1,CallbackB);
  *state=12;
  break;
 case 5:
 case 8:
 case 9:
  Reset();
  SetupAlternate();
  Initialize();
  Setup();
  SetupMode(1);
  FinishSetup();
  CreateTask(Task,TaskGraphics,TaskData,5);
  Register(Callbacks,0,CallbackA);
  Register(Callbacks,1,CallbackB);
  *state=2;
  break;
 case 10:
  SetScene(172);
  SetTransition(2);
  Context->exit_code=253;
  *state=253;
  break;
 case 15:
  Register(Task,0,CallbackC);
  Context->exit_code=11;
  *state=11;
  break;
 case 16:
  SetFlag(69,0);
  PreviewStop(Preview[1],64);
  SetMode(3);
  Cleanup();
  Destroy(Task);
  Release();
  SetScene(164);
  SetTransition(2);
  Context->exit_code=253;
  *state=253;
  break;
 case 17:
  SetFlag(69,0);
  PreviewStop(Preview[1],64);
  SetMode(3);
  Cleanup();
  Destroy(Task);
  Release();
  SetScene(166);
  SetTransition(2);
  Context->exit_code=253;
  *state=253;
  break;
 case 18:
  SetFlag(69,0);
  PreviewStop(Preview[1],64);
  SetMode(3);
  Cleanup();
  Destroy(Task);
  Release();
  SetScene(163);
  SetTransition(2);
  Context->exit_code=253;
  *state=253;
  break;
 case 19:
  SetFlag(69,0);
  PreviewStop(Preview[1],64);
  SetMode(3);
  Cleanup();
  Destroy(Task);
  Release();
  SetScene(165);
  SetTransition(2);
  Context->exit_code=253;
  *state=253;
  break;
 case 20:
  SetFlag(69,0);
  PreviewStop(Preview[1],64);
  SetMode(3);
  Cleanup();
  Destroy(Task);
  Release();
  SetScene(162);
  SetTransition(2);
  Context->exit_code=253;
  *state=253;
  break;
 case 21:
  SetFlag(69,0);
  PreviewStop(Preview[1],64);
  Cleanup();
  Destroy(Task);
  Release();
  SetTransition(8);
  Context->exit_code=253;
  *state=253;
  break;
 case 23:
  PreviewStop(Preview[1],64);
  Cleanup();
  Destroy(Task);
  Release();
  Reset();
  Release();
  Reset();
  Release();
  Pool=PoolInit(PoolStorage,50752);
  AllocateState(&StateBuffer,50688);
  Offered=(void*)ADDRESS_02002FC4;
  SetTransitionPair(10,1);
  Context->exit_code=253;
  *state=253;
  break;
 case 22:
  SetMode(3);
  PreviewStop(Preview[1],64);
  Cleanup();
  Destroy(Task);
  Release();
  Pool=PoolInit(PoolStorage,50752);
  AllocateState(&StateBuffer,50688);
  SetTransition(3);
  Context->exit_code=253;
  *state=253;
  break;
 case 24:
  SetFlag(69,0);
  PreviewStop(Preview[1],64);
  SetMode(3);
  Cleanup();
  Destroy(Task);
  Release();
  SetTransition(2);
  Context->exit_code=253;
  *state=253;
  break;
 case 25:
  PreviewStop(Preview[1],64);
  Cleanup();
  Destroy(Task);
  Release();
  Pool=PoolInit(PoolStorage,8992);
  AllocateConfiguredState(&StateBuffer,8928);
  SelectScene(6);
  Context->exit_code=253;
  *state=253;
  break;
 case 26:
  PreviewStop(Preview[1],64);
  Cleanup();
  Destroy(Task);
  Release();
  Pool=PoolInit(PoolStorage,8992);
  AllocateConfiguredState(&StateBuffer,8928);
  SelectScene(7);
  Context->exit_code=253;
  *state=253;
  break;
 case 11:
  DestroyChild(Task,5);
  *state=Context->exit_code;
  break;
 case 13:
  if(--Context->timer==0) {
   *state=Next;
   Next=Following;
  } else {
   Animate(8,Context->timer);
  }
  break;
 case 14:
  if(++Context->timer==8) {
   *state=Next;
   Next=Following;
  } else {
   Animate(8,Context->timer);
  }
  break;
 case 254:
  Cleanup();
  Destroy(Task);
  Release();
  PoolFree(Pool);
  break;
 }
}
