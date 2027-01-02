/* 0x0813BF5C UpdateOpening */
/* Method-local interface declarations from the frozen build. */
typedef unsigned char u8;
extern u8 gTitleResult;
extern u8 gOpeningSkipped;
extern u8 gTitleRoutines[];
extern u8 gTaskData[];
extern u8 gTaskWork[];
extern void UpdateSnowOpening(void);
extern void UpdateOpeningEnd(void);
extern void InitializeOpeningHeap(void);
extern void InitializeRoutines(void *,void *,void *,int);
extern void SetRoutine(void *,int,void (*)(void));
extern void RunRoutines(void *,int);
extern u8 GetGameFlag(int);
extern void QueueStoryScene(int);
extern void StartQueuedStoryScene(void);
extern void DisposeOpeningHeap(void);
extern u8 HasGameModeBelow(void);
extern void PopGameMode(void);
extern void SetGameMode(int);

void UpdateOpening(void *unused,u8 *state)
{
    switch (*state) {
    case 0:
        gOpeningSkipped = 0;
        InitializeOpeningHeap();
        InitializeRoutines(gTitleRoutines,gTaskData,gTaskWork,1);
        SetRoutine(gTitleRoutines,0,UpdateSnowOpening);
        gTitleResult = *state = 1;
        break;
    case 1:
        RunRoutines(gTitleRoutines,1);
        *state = gTitleResult;
        if (GetGameFlag(68) && *state == 2) {
            QueueStoryScene(5);
            StartQueuedStoryScene();
            *state = 255;
        }
        break;
    case 2:
        InitializeRoutines(gTitleRoutines,gTaskData,gTaskWork,1);
        SetRoutine(gTitleRoutines,0,UpdateOpeningEnd);
        gTitleResult = *state = 3;
        break;
    case 3:
        RunRoutines(gTitleRoutines,1);
        *state = gTitleResult;
        break;
    case 255:
        DisposeOpeningHeap();
        if (HasGameModeBelow()) PopGameMode();
        else SetGameMode(5);
        break;
    }
}
