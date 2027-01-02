/* 0x08141514 SetSoundEnabled */
#include "ffta/types.h"
#include "sound/sound.h"


void SetSoundEnabled(u8 value)
{
    gSoundEnabled = value;
}
