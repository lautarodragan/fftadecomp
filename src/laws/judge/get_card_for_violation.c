/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08135550.c
 * Original SHA-256: 1fed4410f3906d422d924522a2fe0d9b7824255317a7852f0e09979dfd0a5127
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x08135550 GetCardForViolation */
#include "game/state.h"

struct EffectRecord {
    u8 unknown_00;
    u8 effect;
};

struct EffectState {
    const Unit *actor;
    const Unit *target;
    u8 unknown_08[0x1e];
    u16 flags;
    u8 unknown_28[8];
    struct EffectRecord *record;
};

#define EFFECT_KNOCK_OUT 0x3B

extern struct EffectState data_0200F3F0;
extern void func_0812F2A4(u16 ability, void *first, void *second);
extern void func_0812F328(u8 index);
extern u8 func_08130FBC(void);
extern u8 func_08131378(void);
extern void func_0812F34C(const Unit *target);
extern void func_0812F39C(int index);
extern u8 UnitIsKnockedOut(const Unit *unit) __asm__("func_080C8280");

/* 1: yellow card, 3: red card, 0: no law broken. `statuses` is what the action did. */
u32 GetCardForViolation(const Unit *actor, const Unit *target, u16 ability,
                        const u8 *statuses, u8 law_slot)
{
    u16 number;
    const Law *law;

    if (law_slot == 0)
        return 0;
    number = gGame.battle.laws[law_slot - 1];
    law = gLaws + number;
    switch (law->red_card_rule) {
    case RED_CARD_ON_KO_OR_KO_ABILITY:
    case RED_CARD_ON_KO_OR_KO_ABILITY + 1:
        if (target == 0 || ability == 0)
            break;
        func_0812F2A4(ability, 0, 0);
        data_0200F3F0.flags |= 0x10;
        data_0200F3F0.actor = actor;
        data_0200F3F0.target = target;
        {
            int i;

            for (i = 0; i < 3; i++) {
                func_0812F328(i);
                if (func_08130FBC() && func_08131378()) {
                    func_0812F34C(target);
                    func_0812F39C(i);
                    if (data_0200F3F0.record->effect == EFFECT_KNOCK_OUT)
                        return 3;
                }
            }
        }
    case RED_CARD_ON_KO:
        if (target != 0 && statuses != 0) {
            int first = *statuses;

            if (((first >> 6) & 1) || UnitIsKnockedOut(target))
                return 3;
        }
        break;
    }
    return 1;
}
