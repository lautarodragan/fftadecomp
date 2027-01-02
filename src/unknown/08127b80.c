/* Contributed by gg; original source and attribution follow. */
/* Scene51_00127B80
   entry 0x08127B80, 68 bytes, restored from the US retail ROM (AFXE).
   Self-contained: headers inlined. Address-named targets (f_XXXXXXXX)
   are bound by symbols/aliases.s. */
typedef unsigned char u8;typedef unsigned short u16;typedef signed short s16;typedef unsigned int u32;typedef signed int s32;
/* Two argument words passed by value in r1 and r2. */
struct TransitionArguments {u8 unit,mode;s16 x,z;u16 parameter;};
struct Task;struct Command {u8 unknown0[6];u8 completed;u8 unknown7;struct Task *task;};
struct Event {u16 phase,reserved2;struct Command *owner;s32 dx,dz;u32 reserved16;u16 unit,mode,parameter,reserved26;};
typedef u32(*Callback)(struct Task*,struct Event*,void*);
extern u32 AdvanceUnitCoordinateTransition(struct Task*,struct Event*,void*);
extern struct Task *CreateUnitTransitionTask(Callback,u32,struct Event*,struct Task*);
void StartUnitCoordinateTransitionByDuration(struct Command*,struct TransitionArguments) __asm__("f_target");
void StartUnitCoordinateTransitionByDuration(struct Command *command,struct TransitionArguments arguments)
{
    struct Event event;
    command->completed=0;
    event.owner=command;
    event.dx=arguments.x;
    event.dz=arguments.z;
    event.unit=arguments.unit;
    event.mode=arguments.mode;
    event.parameter=arguments.parameter;
    CreateUnitTransitionTask(AdvanceUnitCoordinateTransition,320,&event,command->task);
}
__asm__(".global AdvanceUnitCoordinateTransition\n.thumb_set AdvanceUnitCoordinateTransition,0x8127229\n.global CreateUnitTransitionTask\n.thumb_set CreateUnitTransitionTask,0x08121b8d");
