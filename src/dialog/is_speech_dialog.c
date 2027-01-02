/* 0x0801843C IsSpeechDialog */
#include "dialog/dialog.h"

u8 IsSpeechDialog(u8 kind)
{
    u32 result = 0;

    if ((u8)(kind - DIALOG_SCENE) <= 1 || kind == DIALOG_TREASURE || kind == DIALOG_MISSION_RESULT ||
        kind == 12 || kind == 13 || kind == DIALOG_FAREWELL || kind == 14)
        result = 1;
    return result;
}
