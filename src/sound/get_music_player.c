/* 0x081416D4 GetMusicPlayer */
#include "ffta/types.h"

extern u8 gMusicPlayer[];

void *GetMusicPlayer(void)
{
    return gMusicPlayer;
}
