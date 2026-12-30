/* SelectWeightedMissionReward (0x080D241C, 1,462 bytes plus 2 of trailing
 * alignment, to 0x080D29D4; the old catalogue's 1,028-byte span and 8-byte
 * "literal pool" stop in the middle of it).
 *
 * Clears the 0x108-byte output, picks the mission's reward group and, when
 * there is one, walks that group's reward rows drawing against the
 * remaining weight; the first row drawn builds a reward unit descriptor
 * (a fixed unit for the special groups 150..158, the row's job and
 * abilities otherwise), refuses units the party already has, and creates
 * the unit at the party's average level plus the row's offset.
 *
 * Shape (each step measured with the pinned compiler):
 * - the row draw and the unit build are a static inline helper returned by
 *   the entry function: its `return 0`s become jumps to the inline's end,
 *   which jump optimization threads to the epilogue, and they cross-jump
 *   into the entry's early `return 0` block (the ROM's shared failure
 *   block);
 * - the draw loop is `for (;; row++)` with the draw and its `break` first:
 *   expand_end_loop rotates that exit test to the bottom, after the
 *   dispatch code;
 * - `remaining -= previous; previous = weight;` sits two do-while(0)
 *   levels deep (a disclosed loop-depth lever).  The loop notes keep
 *   regmove from tying previous to weight, and the extra depth gives
 *   previous 9 references: with 2 calls crossed, 4 * 2 < 9 makes a
 *   caller-saved register profitable once r4-r7 are taken, so previous
 *   gets r2 with saves at sp+52, as in the ROM, and the delta and the
 *   bonus keep r8 and sl;
 * - the five party job scans share one function-level counter j, and the
 *   template scan has its own k: update_equiv_regs doubles a counter's
 *   live length at its first `= 0` only, so a shared counter ranks above
 *   the loops' pointer givs (the ROM's counter-before-pointer registers);
 * - the weight is a u8 (the ROM narrows the doubled weight with
 *   lsls #25 / lsrs #24).
 * Established from the ROM: ClearMemory (pointer at 0x0836D4B8) clears the
 * output and the 48-byte descriptor; missions 123-127 and 360-364 double
 * the weight; the party count loop runs upwards (agbcc reverses its
 * counter); abilities go through a signed (id - 1) / 32 helper.
 * Bindings: ClearMemory 0x0836D4B8, gGameState 0x02000000, gMissionRewardRows
 * 0x08529764, gRewardTemplatePointers 0x085516D0 (asm/interfaces/080d241c.s);
 * callees by name in asm/external_thumb_symbols.s. */
#include "ffta/types.h"

/* One 12-byte reward row of the table at 0x08529764. */
typedef struct {
    u8 weight;
    u8 level_offset;
    u8 kind;
    u8 job;
    u16 abilities[2];
    u8 unknown_08[4];
} MissionRewardRow;

/* The 48-byte unit descriptor CreateMissionRewardUnit builds the reward
 * unit from. */
typedef struct {
    u8 race_job;
    u8 job;
    u8 unknown_02;
    u8 level;
    u8 unknown_04[4];
    u16 equipment[5];
    u8 unknown_12[2];
    u32 abilities[5];
    u8 skill_a;
    u8 skill_b;
    u8 unknown_2a[2];
    u8 template;
    u8 unknown_2d[3];
} RewardUnitDescriptor;

/* A 0x108-byte unit record of the party pool at 0x02000080. */
typedef struct {
    const void *template;
    u8 job;
    u8 unknown_05[0x103];
} PartyUnit;

#define PARTY_UNITS 24
#define REWARD_OUTPUT_BYTES 0x108

extern void (*const ClearMemory)(void *destination, u32 size);
extern const MissionRewardRow gMissionRewardRows[];
/* The game state at 0x02000000; the party unit pool starts at +0x80. */
typedef struct {
    u8 unknown_00[0x80];
    PartyUnit units[PARTY_UNITS];
} GameState;
extern GameState gGameState;
extern const void *const gRewardTemplatePointers[];

extern u8 GetMissionProperty(u16 mission_id, u16 selector);
extern u32 SelectMissionRewardGroupRoot(u32 mission_id);
extern u32 GetMissionRewardWeightBonus(u32 mission_id);
extern u32 NextRandom15(void);
extern s32 SignedModulo(s32 dividend, s32 divisor);
extern u8 GetGameFlag(u16 flag_id);
extern void SetGameFlag(u16 flag_id, u16 value);
extern u8 GetMissionRewardLevelAverage(void);
extern void CreateMissionRewardUnit(u8 *output, RewardUnitDescriptor *descriptor, u8 level);

static inline void AddRewardAbility(RewardUnitDescriptor *descriptor, s32 id)
{
    descriptor->abilities[(id - 1) / 32] |= 1 << ((id - 1) % 32);
}

static inline u32 DrawRewardUnit(u32 mission_id, u8 *output, u8 group, s32 bonus)
{
    RewardUnitDescriptor descriptor;
    RewardUnitDescriptor *d;
    const MissionRewardRow *row;
    u8 remaining;
    u16 previous;
    u8 weight;
    u32 delta;
    s32 i;
    s32 j;
    s32 k;
    s32 count;
    s32 level;

    previous = 0;
    remaining = 100;
    row = &gMissionRewardRows[group];
    delta = mission_id - 123;
    for (;; row++) {
        if (delta <= 4 || mission_id == 360 || mission_id == 361
            || mission_id == 362 || mission_id == 363 || mission_id == 364)
            weight = row->weight << 1;
        else
            weight = row->weight;
        /* Two loop levels: see the header. */
        do {
            do {
                remaining -= previous;
                previous = weight;
            } while (0);
        } while (0);
        if (SignedModulo((s16)NextRandom15(), remaining) >= weight + bonus)
            continue;
        if (row->kind == 0)
            break;
        d = &descriptor;
        ClearMemory(&descriptor, sizeof(descriptor));
        switch (group) {
        case 150:
            if (GetGameFlag(600))
                return 0;
            if (mission_id != 384 && GetGameFlag(618))
                return 0;
            d->race_job = 10;
            for (j = 0; j < PARTY_UNITS; j++)
                if (gGameState.units[j].job == d->race_job)
                    return 0;
            d->job = 84;
            d->abilities[0] |= 0x40;
            d->abilities[0] |= 0x80;
            d->abilities[0] |= 0x100;
            d->abilities[0] |= 0x200;
            d->skill_a = 9;
            d->skill_b = 10;
            d->equipment[0] = 151;
            d->equipment[1] = 310;
            d->equipment[2] = 284;
            d->template = 10;
            break;
        case 152:
            if (GetGameFlag(601))
                return 0;
            if (mission_id != 385 && GetGameFlag(619))
                return 0;
            d->race_job = 9;
            for (j = 0; j < PARTY_UNITS; j++)
                if (gGameState.units[j].job == d->race_job)
                    return 0;
            d->job = 83;
            d->abilities[0] |= 0x1;
            d->abilities[0] |= 0x2;
            d->abilities[0] |= 0x4;
            d->abilities[0] |= 0x8;
            d->abilities[0] |= 0x10;
            d->abilities[0] |= 0x20;
            d->skill_a = 5;
            d->skill_b = 6;
            d->equipment[0] = 156;
            d->equipment[1] = 258;
            d->equipment[2] = 315;
            d->template = 9;
            break;
        case 154:
            if (GetGameFlag(602))
                return 0;
            if (mission_id != 386 && GetGameFlag(620))
                return 0;
            d->race_job = 4;
            for (j = 0; j < PARTY_UNITS; j++)
                if (gGameState.units[j].job == d->race_job)
                    return 0;
            d->job = 28;
            d->abilities[0] |= 0x1;
            d->abilities[0] |= 0x2;
            d->abilities[0] |= 0x8;
            d->abilities[0] |= 0x20;
            d->abilities[0] |= 0x40;
            d->abilities[1] |= 0x20000000;
            d->skill_a = 62;
            d->equipment[0] = 104;
            d->equipment[1] = 319;
            d->equipment[2] = 276;
            d->template = 4;
            break;
        case 156:
            if (GetGameFlag(603))
                return 0;
            if (GetGameFlag(621))
                return 0;
            d->race_job = 12;
            for (j = 0; j < PARTY_UNITS; j++)
                if (gGameState.units[j].job == d->race_job)
                    return 0;
            d->job = 35;
            d->abilities[2] |= 0x1000;
            d->abilities[2] |= 0x4000;
            d->abilities[2] |= 0x8000;
            d->abilities[2] |= 0x10000;
            d->abilities[2] |= 0x40000;
            d->skill_a = 83;
            d->equipment[0] = 184;
            d->equipment[1] = 320;
            d->equipment[2] = 276;
            d->template = 12;
            break;
        case 158:
            if (GetGameFlag(604))
                return 0;
            if (mission_id != 387 && GetGameFlag(622))
                return 0;
            d->race_job = 94;
            for (j = 0; j < PARTY_UNITS; j++)
                if (gGameState.units[j].job == d->race_job)
                    return 0;
            d->job = 115;
            d->abilities[0] |= 0x1;
            d->abilities[0] |= 0x2;
            d->abilities[0] |= 0x4;
            d->abilities[0] |= 0x8;
            d->abilities[0] |= 0x10;
            d->equipment[0] = 44;
            d->equipment[1] = 293;
            d->equipment[2] = 269;
            d->equipment[3] = 255;
            d->equipment[4] = 351;
            d->template = 6;
            break;
        default:
            d->race_job = 1;
            d->job = row->job;
            if (group == 1)
                d->job = SignedModulo((s16)NextRandom15(), 42) + 2;
            if (row->abilities[0] != 0)
                AddRewardAbility(d, row->abilities[0]);
            if (row->abilities[1] != 0)
                AddRewardAbility(d, row->abilities[1]);
            switch (row->kind) {
            case 138:
                d->template = 93;
                break;
            case 140:
                d->template = 27;
                break;
            case 142:
                d->template = 94;
                break;
            case 144:
                d->template = 95;
                break;
            case 146:
                d->template = 97;
                break;
            case 148:
                d->template = 96;
                break;
            }
            if (d->template != 0) {
                for (k = 0; k < PARTY_UNITS; k++)
                    if (gGameState.units[k].job != 0
                        && gGameState.units[k].template == gRewardTemplatePointers[d->template])
                        return 0;
            }
            break;
        }

        d->level = GetMissionRewardLevelAverage();
        level = d->level + row->level_offset - 3;
        if (level <= 0)
            level = 1;
        else if (level > 99)
            level = 99;
        CreateMissionRewardUnit(output, d, level);

        count = 0;
        for (i = 0; i < PARTY_UNITS; i++)
            if (gGameState.units[i].job != 0)
                count++;
        if (count > 5)
            SetGameFlag(1447, 0);
        else
            SetGameFlag(1447, 1);
        return 1;
    }
    return 0;
}

u32 SelectWeightedMissionReward(u32 mission_id, u8 *output)
{
    u8 group;
    s32 bonus;

    ClearMemory(output, REWARD_OUTPUT_BYTES);
    group = GetMissionProperty(mission_id, 29);
    if (group != 0) {
        if (group == 1) {
            u32 root = SelectMissionRewardGroupRoot(mission_id);

            if (root > 1)
                group = root;
        }
    } else {
        group = SelectMissionRewardGroupRoot(mission_id);
    }
    if (group == 0)
        return 0;
    bonus = GetMissionRewardWeightBonus(mission_id);
    if (group == 1)
        group = 94;

    return DrawRewardUnit(mission_id, output, group, bonus);
}
