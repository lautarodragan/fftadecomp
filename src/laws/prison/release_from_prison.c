/* 0x080CC65C ReleaseFromPrison */
#include "laws/functions.h"

extern u8 UnitCharacterIs(const Unit *unit, u8 character) __asm__("UnitField01Equals");
extern void SetGameFlag(u16 flag, u16 value);

/* The story asks whether one of these characters is in prison. */
enum {
    FLAG_CHARACTER_8_IN_PRISON = 56,
    FLAG_CHARACTER_94_IN_PRISON = 70,
    FLAG_CHARACTER_4_IN_PRISON = 71,
    FLAG_CHARACTER_12_IN_PRISON = 72,
    FLAG_CHARACTER_9_IN_PRISON = 73
};

void ReleaseFromPrison(Unit *unit)
{
    unit->sentence_battles = 0;
    unit->flags &= (u16)~UNIT_FLAG_IN_PRISON;
    unit->flags &= (u16)~UNIT_FLAG_SERVING_PARDON;
    if (UnitCharacterIs(unit, 8))
        SetGameFlag(FLAG_CHARACTER_8_IN_PRISON, 0);
    if (UnitCharacterIs(unit, 94))
        SetGameFlag(FLAG_CHARACTER_94_IN_PRISON, 0);
    if (UnitCharacterIs(unit, 4))
        SetGameFlag(FLAG_CHARACTER_4_IN_PRISON, 0);
    if (UnitCharacterIs(unit, 12))
        SetGameFlag(FLAG_CHARACTER_12_IN_PRISON, 0);
    if (UnitCharacterIs(unit, 9))
        SetGameFlag(FLAG_CHARACTER_9_IN_PRISON, 0);
}
