#ifndef FFTA_ENGINE_ROUTINES_H
#define FFTA_ENGINE_ROUTINES_H

#include "ffta/unsigned_types.h"

/* A routine list has a fixed number of slots, each with a function and a step byte.
 * RunRoutines calls every function once; the function keeps its state in *step,
 * which is 0 when it starts. See docs/engine.md. */
typedef void (*Routine)(u8 slot, u8 *step);

enum RoutineRunMode {
    RUN_ALL_ROUTINES = 0,       /* 1 to 0xFD: only the routine in slot (mode - 1) */
    RUN_NO_ROUTINES = 0xFE
};
enum { NO_CURRENT_SLOT = 0xFF };

/* Bit 31 of a function pointer: the routine is paused. */
#define ROUTINE_PAUSED 0x80000000u

typedef struct RoutineList {
    u16 working;                /* gMainRoutines: 1 until UpdateFrame is done */
    u8 slot_count;
    u8 current_slot;            /* while a routine runs, else NO_CURRENT_SLOT */
    u8 run_count;               /* routines called the last time */
    u8 run_mode;                /* enum RoutineRunMode */
    u16 unknown_06;
    Routine *routines;
    u8 *steps;
} RoutineList;

extern RoutineList gMainRoutines;       /* 3 slots, run by UpdateFrame */
extern RoutineList gVBlankRoutines;     /* 4 slots, run by OnVBlank */

enum MainRoutineSlot {
    MAIN_SLOT_GAME_MODE = 0,            /* UpdateGameMode */
    MAIN_SLOT_MODE_ROUTINE = 1,         /* routine of the current mode */
    MAIN_SLOT_MODE_EXTRA = 2            /* emptied when the mode changes */
};
enum { VBLANK_SLOT_JOBS = 2 };          /* UpdateVBlankJobs */

void InitializeRoutines(RoutineList *list, Routine *routines, u8 *steps, u32 count);
void RunRoutines(RoutineList *list, u8 count);
void SetRoutine(RoutineList *list, u8 slot, Routine routine);
void SetRoutineAtStep(RoutineList *list, u8 slot, Routine routine, u8 step);
void ReplaceCurrentRoutine(RoutineList *list, Routine routine);
void SetCurrentRoutineStep(RoutineList *list, u8 step);
u8 AddRoutine(RoutineList *list, Routine routine);
void RemoveRoutine(RoutineList *list, u8 slot);
void RemoveCurrentRoutine(RoutineList *list);
void RemoveAllRoutines(RoutineList *list);
void DisposeRoutines(RoutineList *list);
void PauseRoutine(RoutineList *list, u8 slot);
void PauseCurrentRoutine(RoutineList *list);
void ResumeRoutine(RoutineList *list, u8 slot);
void ResumeCurrentRoutine(RoutineList *list);

/* Short jobs in the V-blank interrupt: the function is called every frame until it
 * returns something else than 0. There are four places. */
typedef u16 (*VBlankJobFunction)(u32 argument);
typedef struct VBlankJob {
    u32 argument;
    VBlankJobFunction function;         /* 0: free */
} VBlankJob;
enum { VBLANK_JOBS_MAX = 4 };
extern VBlankJob gVBlankJobs[VBLANK_JOBS_MAX];

#endif
