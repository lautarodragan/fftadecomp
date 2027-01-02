/* 0x080099C4 SetDefaultNames */
#include "game/state.h"

extern const u8 *const gCharacterNames[];
extern const u8 *const gClanNames[] __asm__("gSecondaryDefaultNames");
extern u16 CopyText(u8 *destination, const u8 *source);

void SetDefaultNames(void)
{
    gGame.story_phase = 1;
    gGame.story_step = 1;
    CopyText(gGame.player_name, gCharacterNames[2]);
    CopyText(gGame.clan_name, gClanNames[0]);
}
