/* 0x080184D0 IsNoticeDialog */
#include "dialog/dialog.h"

/* Questions, messages and help. */
u8 IsNoticeDialog(u8 kind)
{
    u32 result = 0;

    if ((u8)(kind - DIALOG_MESSAGE) <= 1 || kind == DIALOG_HELP_COMMAND ||
        kind == DIALOG_HELP_ABILITY || kind == DIALOG_HELP_SKILL_SET || kind == DIALOG_HELP_COMBO ||
        kind == DIALOG_HELP_TOWN || kind == DIALOG_HELP_ITEM || kind == DIALOG_HELP_JOB ||
        kind == DIALOG_HELP_LAW || kind == DIALOG_HELP_LAW_CARD ||
        kind == DIALOG_HELP_MISSION_ITEM || kind == DIALOG_HELP_TRADE_GOOD)
        result = 1;
    return result;
}
