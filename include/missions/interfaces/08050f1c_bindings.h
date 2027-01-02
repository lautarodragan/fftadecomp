#include "engine/tasks/task_group.h"
#include "ffta/unsigned_types.h"
typedef signed short s16;
typedef signed int s32;
struct Content167Flow {
    u8 unknown_prefix[0xcd4];
    u8 continuation;
    u8 unknown_cd5[3];
    struct TaskGroup child_group;
    TaskCallback child_callbacks[1];
    u8 child_states[1];
    u8 unknown_ced[0x12c0 - 0xced];
    u8 transition[0x1d7c - 0x12c0];
};
typedef char Content167FlowSize[(sizeof(struct Content167Flow) == 0x1d7c) ? 1 : -1];
typedef char Content167ContinuationOffset[((u32)&((struct Content167Flow*)0)->continuation == 0xcd4) ? 1 : -1];
typedef char Content167GroupOffset[((u32)&((struct Content167Flow*)0)->child_group == 0xcd8) ? 1 : -1];
typedef char Content167CallbacksOffset[((u32)&((struct Content167Flow*)0)->child_callbacks == 0xce8) ? 1 : -1];
typedef char Content167StatesOffset[((u32)&((struct Content167Flow*)0)->child_states == 0xcec) ? 1 : -1];
typedef char Content167TransitionOffset[((u32)&((struct Content167Flow*)0)->transition == 0x12c0) ? 1 : -1];
extern struct Content167Flow *gContent167Flow;
extern u8 gTitleResult;
extern u8 gBackground2[], gBackground3[];
extern void (*const gClearBytes)(u8*,s32);
extern struct Content167Flow *AllocateContent167Flow(u32);
extern void FreeContent167Flow(void*);
extern void InitializeRoutines(struct TaskGroup*,TaskCallback*,u8*,u32);
extern void SetRoutine(struct TaskGroup*,u8,TaskCallback);
extern void RunRoutines(struct TaskGroup*,u8);
extern void UpdateCardTraderMenu(u8,u8*);
extern void ConfigureContent167Window(void*,void*,void*,s16,s16,u8);
extern void SetContent167Transition(u8*,u8);
extern void TickContent167Transition(u8*);
extern void QueueStoryScene(u16);
extern void StartQueuedStoryScene(void);
