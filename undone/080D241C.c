/* Unmatched candidate for 0x080D241C (whole function [0x080D241C, 0x080D29D4),
 * 1,464 bytes; the catalogue's 1,028-byte span and 8-byte "literal pool" stop
 * in the middle of it).  Lane F rewrite, 2026-12-29: 1,460 bytes generated;
 * with registers and branch offsets normalized only three differences
 * remain:
 *   1. the ROM keeps the first `return 0` (after the group lookup) as the
 *      shared failure block ("movs r0,#0; b epilogue", reached by short
 *      branches); agbcc here merges every `return 0` into the last one;
 *   2. the ROM spills `previous` to sp+52 across the random call (frame 56);
 *      here it is tied to `weight` (frame 52);
 *   3. hence the register choices of the draw loop.
 * Established from the ROM: ClearMemory (pointer at 0x0836D4B8) clears the
 * 0x108-byte output and the 48-byte descriptor; the special groups 150..158
 * compare party jobs with the descriptor's first byte; missions 123-127 and
 * 360-364 double the weight (each arm loads the weight); the row-draw loop is
 * laid out after the dispatch code (reproduced with goto); the party count
 * loop runs upwards (agbcc reverses its counter); abilities go through a
 * signed (id - 1) / 32 helper.
 * Bindings: ClearMemory 0x0836D4B8, gGameState 0x02000000, gMissionRewardRows
 * 0x08529764, gRewardTemplatePointers 0x085516D0, callees by name in
 * asm/external_thumb_symbols.s or the snapshot maps. */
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

u32 SelectWeightedMissionReward(u32 mission_id, u8 *output)
{
    RewardUnitDescriptor descriptor;
    RewardUnitDescriptor *d;
    const MissionRewardRow *row;
    u8 group;
    u8 remaining;
    u8 previous;
    u8 weight;
    s32 bonus;
    u32 delta;
    s32 i;
    s32 count;
    s32 level;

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

    previous = 0;
    remaining = 100;
    row = &gMissionRewardRows[group];
    delta = mission_id - 123;
    goto draw;

found:
    d = &descriptor;
    ClearMemory(&descriptor, sizeof(descriptor));
    switch (group) {
    case 150:
        if (GetGameFlag(600))
            return 0;
        if (mission_id != 384 && GetGameFlag(618))
            return 0;
        d->race_job = 10;
        {
            s32 j;

            for (j = 0; j < PARTY_UNITS; j++)
                if (gGameState.units[j].job == d->race_job)
                    return 0;
        }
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
        {
            s32 j;

            for (j = 0; j < PARTY_UNITS; j++)
                if (gGameState.units[j].job == d->race_job)
                    return 0;
        }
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
        {
            s32 j;

            for (j = 0; j < PARTY_UNITS; j++)
                if (gGameState.units[j].job == d->race_job)
                    return 0;
        }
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
        {
            s32 j;

            for (j = 0; j < PARTY_UNITS; j++)
                if (gGameState.units[j].job == d->race_job)
                    return 0;
        }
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
        {
            s32 j;

            for (j = 0; j < PARTY_UNITS; j++)
                if (gGameState.units[j].job == d->race_job)
                    return 0;
        }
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
            for (i = 0; i < PARTY_UNITS; i++)
                if (gGameState.units[i].job != 0
                    && gGameState.units[i].template == gRewardTemplatePointers[d->template])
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

draw:
    /* Rows are drawn in order; each row's weight (doubled for missions
     * 123-127 and 360-364) is tested against what is left of 100. */
    while ((delta <= 4 || mission_id == 360 || mission_id == 361
            || mission_id == 362 || mission_id == 363 || mission_id == 364)
               ? (weight = row->weight << 1) : (weight = row->weight),
           remaining -= previous, previous = weight,
           SignedModulo((s16)NextRandom15(), remaining) >= weight + bonus)
        row++;
    if (row->kind == 0)
        return 0;

    goto found;
}
