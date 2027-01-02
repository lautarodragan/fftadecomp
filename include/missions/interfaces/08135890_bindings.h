#include "engine/tasks/task_group.h"
#include "ffta/unsigned_types.h"
extern struct TaskGroup gTitleRoutines;
extern TaskCallback gContentEntryCallbacks[1];
extern u8 gOpeningHeap[1];
extern u8 gTitleResult;
extern void *gContentEntryAllocation;
extern u8 gLoadScreenOrigin;
extern void InitializeTitleHeap(void);
extern void DisposeTitleHeap(void);
extern void *AllocateTitleMemory(u32);
extern void SetSaveScreenWork(void *,u8);
extern void InitializeRoutines(struct TaskGroup*,TaskCallback*,u8*,u32);
extern void SetRoutine(struct TaskGroup*,u8,TaskCallback);
extern void RunRoutines(struct TaskGroup*,u8);
extern void DisposeRoutines(struct TaskGroup*);
extern void UpdateTitleScreen(u8,u8*);
extern void SetGameMode(u16);
extern void BlackenScreen(void);
extern void QueueStoryScene(u16);
