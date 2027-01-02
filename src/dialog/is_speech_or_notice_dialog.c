/* 0x08018484 IsSpeechOrNoticeDialog */
#include "dialog/dialog.h"

static inline u32 IsSpeech(u8 kind)
{
    u32 result = 0;

    if ((u8)(kind - DIALOG_SCENE) <= 1 || kind == DIALOG_TREASURE || kind == DIALOG_MISSION_RESULT ||
        kind == 12 || kind == 13 || kind == DIALOG_FAREWELL || kind == 14)
        result = 1;
    return result;
}

/* The ones with a light window: TEXT_COLOR_ON_LIGHT and palette 11. */
u8 IsSpeechOrNoticeDialog(u8 kind)
{
    u32 result = 0;

    if (IsSpeech(kind) || IsNoticeDialog(kind))
        result = 1;
    return result;
}
