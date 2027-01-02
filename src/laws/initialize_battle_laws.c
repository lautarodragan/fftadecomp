/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0802DBA0.c
 * Original SHA-256: b59c794b0be5f74b714f131058fca3e3b41243c9199a841ca0d02c86f5023741
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x0802DBA0 InitializeBattleLaws */
#include "laws/functions.h"
#include "ffta/types.h"

typedef void (*ClearBytes)(void *destination, u32 size);

extern ClearBytes const gClearBytes[] __asm__("g_callbacks_0836D4B8");
extern u8 ReadSaveByte(u16 index) __asm__("func_080C95A8");
extern void WriteSaveByte(u16 index, u32 value) __asm__("func_080C95C0");
extern void *GetLinkBattle(void) __asm__("func_08096D7C");
extern Unit *GetLinkBattleUnit(u8 *battle, s32 index) __asm__("func_0809A9C0");
extern void UpdateRosterProgressFlags(void) __asm__("func_0802D824");
extern void CallClearBytes(void *destination, u32 size, ClearBytes clear) __asm__("func_0814224C");

/* Start of a battle: no cards yet, and the laws of the day. Link battles have none. */
void InitializeBattleLaws(void)
{
    Unit *unit;
    ClearBytes const *clear;
    s32 i;

    if ((u8)ReadSaveByte(13) == 1) {
        for (i = 0; i < 2; i++) {
            unit = GetLinkBattleUnit(GetLinkBattle(), i);
            unit->violation_id = 0xFF;
        }
    }

    /* Unlike the loop above, these two loops read the byte back before
     * storing it (ldrb/orrs/strb). */
    unit = gGame.units;
    for (i = 0; i < 24; i++, unit++)
        unit->violation_id |= 0xFF;
    unit = gGame.battle.units;
    for (i = 0; i < 12; i++, unit++)
        unit->violation_id |= 0xFF;

    UpdateRosterProgressFlags();
    if ((u8)ReadSaveByte(13) != 1)
        SetLawsOfTheDay(gGame.law_day);
    clear = gClearBytes;
    CallClearBytes(gGame.battle.violations, sizeof(gGame.battle.violations), clear[0]);
    WriteSaveByte(12, 0);
}
