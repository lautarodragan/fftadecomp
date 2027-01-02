 /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/08003660.c; SHA256 f1f3bd36d0e394e14a0d2faec02df820f61ab4c34b3ffa1f10e1df64bf6939cc; original notices retained. Local adaptation: hex dump removed from a comment. */

// Target 0x08003660..0x08003888, 552 bytes including literal pools.

#include "engine/game_mode.h"
#include "engine/routines.h"

typedef void (*BufferInitializer)(void *destination, u32 size);

extern BufferInitializer gClearBytes[];
extern Routine gGameModeRoutines[MODE_COUNT];
extern GameModeEntry *gGameModeTop;
extern GameModeEntry gGameModeStack[GAME_MODES_STACKED_MAX];
extern u8 gGameModeDepth;
extern u8 gGameModeFirstStep;
extern volatile u16 gGameModeRequest;
extern u16 gGameMode;

extern void UpdateNoMode(u8, u8 *);
extern void func_08030200(u8, u8 *);
extern void func_08023F00(u8, u8 *);
extern void func_08070414(u8, u8 *);
extern void func_08070604(u8, u8 *);
extern void func_08135890(u8, u8 *);
extern void UpdateSaveScreen(u8, u8 *);
extern void UpdateLoadScreen(u8, u8 *);
extern void func_0804C888(u8, u8 *);
extern void UpdateOpening(u8, u8 *);
extern void func_08070C94(u8, u8 *);
extern void UpdateLogoScreen(u8, u8 *);
extern void StartVBlankJobs(void);
extern void StopVBlankJobs(void);

// The same text is the body of ResetGameModeStack after its whole-array clear.
static inline void reset_stack(void)
{
    u8 *count;
    GameModeEntry **selected;

    count = &gGameModeDepth;
    selected = &gGameModeTop;
    *count = 1;
    *selected = &gGameModeStack[0];
    gClearBytes[0](*selected, sizeof(**selected));
    (*selected)->mode = MODE_LOGO;
}

void UpdateGameMode(u8 slot, u8 *step)
{
    GameModeEntry *record;

    switch (*step) {
    case 0:
        gGameModeRoutines[MODE_NONE] = UpdateNoMode;
        gGameModeRoutines[MODE_WORLD_MAP] = func_08030200;
        gGameModeRoutines[MODE_FIELD] = func_08023F00;
        gGameModeRoutines[MODE_3] = func_08070414;
        gGameModeRoutines[MODE_4] = func_08070604;
        gGameModeRoutines[MODE_TITLE] = func_08135890;
        gGameModeRoutines[MODE_SAVE] = UpdateSaveScreen;
        gGameModeRoutines[MODE_LOAD] = UpdateLoadScreen;
        gGameModeRoutines[MODE_8] = func_0804C888;
        gGameModeRoutines[MODE_OPENING] = UpdateOpening;
        gGameModeRoutines[MODE_10] = func_08070C94;
        gGameModeRoutines[MODE_LOGO] = UpdateLogoScreen;
        reset_stack();
        gGameModeFirstStep = 0;
        *step = 1;
        break;
    case 1:
        if (gGameModeTop->mode == MODE_LOGO)
            reset_stack();
        gGameMode = gGameModeTop->mode < MODE_COUNT ? gGameModeTop->mode : 0;
        SetRoutineAtStep(&gMainRoutines, MAIN_SLOT_MODE_ROUTINE, gGameModeRoutines[gGameMode],
                      gGameModeFirstStep);
        StartVBlankJobs();
        gGameModeRequest = REQUEST_NONE;
        *step = 2;
        break;
    case 2:
        if (gGameModeRequest == REQUEST_NONE)
            break;
        if (gGameModeRequest == REQUEST_BACK && gGameModeTop->previous == 0) {
            gGameModeRequest = REQUEST_NONE;
            break;
        }
        RemoveRoutine(&gMainRoutines, MAIN_SLOT_MODE_ROUTINE);
        RemoveRoutine(&gMainRoutines, MAIN_SLOT_MODE_EXTRA);
        StopVBlankJobs();
        if (gGameModeRequest == REQUEST_BACK) {
            record = gGameModeTop;
            if (record->previous != 0) {
                gGameModeRequest = record->mode;
                gGameModeTop = record->previous;
                gGameModeDepth--;
            } else {
                record->mode = 0;
            }
        } else if (gGameModeRequest & REQUEST_REPLACE) {
            gGameModeRequest &= ~REQUEST_REPLACE & 0xFFFF;
            gGameModeTop->mode = gGameModeRequest;
        } else {
            record = gGameModeTop;
            gGameModeTop = &gGameModeStack[gGameModeDepth++];
            gClearBytes[0](gGameModeTop, sizeof(GameModeEntry));
            gGameModeTop->previous = record;
            gGameModeTop->mode = gGameModeRequest;
        }
        *step = 1;
        break;
    }
}
