/* 0x080038C8 SetGameMode */
/* 0x080038E8 PushGameMode */
/* 0x08003900 PushGameModeAt */
/* 0x08003918 PopGameMode */
/* 0x08003934 PopGameModeAt */
/* 0x08003950 GetGameMode */
/* 0x0800395C HasGameModeBelow */
/* 0x080039E8 SetGameModeAt */
#include "engine/game_mode.h"

/* Each of these functions is compiled by itself, so that it can be at its original
 * address; the build defines one of the names. */
extern GameModeEntry *gGameModeTop;
extern volatile u8 gGameModeFirstStep;
extern volatile u16 gGameModeRequest;
extern volatile u16 gGameMode;

#if defined(DISPLAY_STATE_HIGH_BIT)
void SetGameMode(u16 mode)
{
    gGameModeFirstStep = 0;
    gGameModeRequest = mode | REQUEST_REPLACE;
}
#elif defined(DISPLAY_STATE_VALUE)
void PushGameMode(u16 mode)
{
    gGameModeFirstStep = 0;
    gGameModeRequest = mode;
}
#elif defined(DISPLAY_STATE_FLAG_VALUE)
void PushGameModeAt(u16 mode, u32 first_step)
{
    gGameModeFirstStep = first_step;
    gGameModeRequest = mode;
}
#elif defined(DISPLAY_STATE_CLEAR)
void PopGameMode(void)
{
    gGameModeFirstStep = 0;
    gGameModeRequest = REQUEST_BACK;
}
#elif defined(DISPLAY_STATE_FLAG_CLEAR)
void PopGameModeAt(u32 first_step)
{
    gGameModeFirstStep = first_step;
    gGameModeRequest = REQUEST_BACK;
}
#elif defined(DISPLAY_STATE_RESULT)
u16 GetGameMode(void)
{
    return gGameMode;
}
#elif defined(DISPLAY_STATE_ACTIVE)
int HasGameModeBelow(void)
{
    GameModeEntry *entry = gGameModeTop;

    if (entry == 0)
        return 0;
    return entry->previous != 0;
}
#elif defined(DISPLAY_STATE_FLAG_HIGH_BIT)
void SetGameModeAt(u16 mode, u32 first_step)
{
    gGameModeFirstStep = first_step;
    gGameModeRequest = mode | REQUEST_REPLACE;
}
#else
#error Select one function
#endif
