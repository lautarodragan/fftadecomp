typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;

/* Definition records are 16 bytes at the observed caller. Only these fields
 * participate in this predicate; the remaining fields keep neutral names. */
typedef struct AbilityRule {
    u8 field_00[4];
    u8 kind;
    u8 parameters[7];
    u8 field_0c[4];
} AbilityRule;
typedef struct BattleActionMemory {
    u8 field_0000[0x3c24];
    u32 flags;
    u8 field_3c28[6];
    u16 ability;
} BattleActionMemory;
extern BattleActionMemory gBattleActionMemory;
extern const u8 gSimulatedStatusIds[21];
extern const AbilityRule gSpecialTargetClassRule;
extern void (*gCopyBytes)(void *, const void *, u32);
extern int UnitField19IsZero(const u8 *);
extern u8 UnitStateE8HasBit6(const u8 *);
extern u32 ReadUnitField(const u8 *, u8);
extern u32 GetUnitProperty(const u8 *, u8);
extern u32 FindSelectedAbilityGroupValue(const u8 *, u16);
extern u32 GetAbilityProperty(u16, u8);
extern u32 GetItemProperty(u16, u8);
extern u32 GetEquipmentItemsForUnit(const u8 *, u16 *);
extern u8 UnitField03InRange6To18(const u8 *);
extern u8 *AllocateBattleMemory(u32);
extern void FreeBattleMemory(void *);
extern u8 EvaluateCopiedUnitStatus(u8 *, u8 *, u16, u16, s32, u8);
typedef char AbilityRuleSize[(sizeof(AbilityRule)==16)?1:-1];
typedef char ActionFlagsOffset[((u32)&((BattleActionMemory *)0)->flags==0x3c24)?1:-1];
typedef char ActionAbilityOffset[((u32)&((BattleActionMemory *)0)->ability==0x3c2e)?1:-1];

/* Same byte bit-set ABI as the exact adjacent 081342CC consumer. */
static inline u8 TestRuleStatusBit(const u8 *bits, s32 bit)
{
    s32 byte_index = bit >> 3;
    s32 bit_index = bit & 7;

    return (bits[byte_index] >> bit_index) & 1;
}

/* Seven alternatives share the rule kind. Most kinds accept on the first
 * matching parameter; kind 20 instead rejects a match and accepts exhaustion.
 * Simulated effects run on fresh copies, retaining the original copy/free order.
 * signed_amount is s16, as its callers 0x0813522C and 0x08134B88 pass it
 * sign-extended. */
u8 CoreFrontier_001343C8(const u8 *actor, const u8 *target, u16 ability,
                         u8 action_flag, u8 phase, s16 signed_amount,
                         const u8 *status_mask, const AbilityRule *rule)
{
    u8 alternative;

    if ((u8)UnitField19IsZero(actor))
        return 0;
    if (UnitStateE8HasBit6(actor))
        return 0;
    for (alternative = 0; alternative <= 6; ++alternative) {
        switch (rule->kind) {
        case 1:
        case 20: {
            u32 group;
            if (phase)
                return 0;
            if (!ability) {
                group = 65535;
            } else {
                if (!rule->parameters[alternative])
                    break;
                ReadUnitField(actor, 4);
                GetUnitProperty(actor, 12);
                group = (u16)FindSelectedAbilityGroupValue(actor, ability);
                if (!group)
                    group = 65535;
            }
            if (group != rule->parameters[alternative])
                break;
            if (rule->kind == 1)
                return 1;
            return 0;
        }
        case 2:
            if (phase)
                return 0;
            if (!ability)
                break;
            if (!rule->parameters[alternative])
                break;
            if (GetAbilityProperty(ability, 1) == rule->parameters[alternative])
                return 1;
            break;
        case 3:
            if (phase)
                return 0;
            if (!ability)
                break;
            switch (rule->parameters[alternative]) {
            case 1:
                if (GetAbilityProperty(ability, 12))
                    return 1;
                break;
            case 2:
                if (GetAbilityProperty(ability, 13))
                    return 1;
                break;
            case 3:
                if (GetAbilityProperty(ability, 14))
                    return 1;
                break;
            case 4:
                if (GetAbilityProperty(ability, 15))
                    return 1;
                break;
            }
            break;
        case 4:
            if (phase)
                return 0;
            if (action_flag)
                return 1;
            return 0;
        case 5: {
            u32 threshold;
            if (!phase)
                return 0;
            if (!rule->parameters[alternative])
                break;
            threshold = ReadUnitField(actor, 20) * rule->parameters[alternative] / 100;
            if (ReadUnitField(actor, 19) >= threshold)
                return 1;
            return 0;
        }
        case 6:
            if (phase)
                return 0;
            if (action_flag != ((gBattleActionMemory.flags >> 1) & 1))
                return 0;
            if (ability == gBattleActionMemory.ability)
                return 1;
            return 0;
        case 7:
            if (phase)
                return 0;
            if (action_flag)
                return 0;
            if (ability == 0)
                return 1;
            return 0;
        case 8:
            if (phase)
                return 0;
            if (!ability)
                return 0;
            if ((GetAbilityProperty(ability, 7) & ~64u) > 1)
                return 1;
            return 0;
        case 9:
            if (phase)
                return 0;
            if (!ability)
                return 0;
            if (GetAbilityProperty(ability, 7) & 64)
                return 1;
            return 0;
        case 10: {
            u16 equipment[2];
            s32 equipment_count, index;
            if (phase)
                return 0;
            if (!rule->parameters[alternative])
                break;
            if (ability && !GetAbilityProperty(ability, 3))
                break;
            equipment_count = GetEquipmentItemsForUnit(actor, equipment);
            if (!equipment_count)
                return 0;
            for (index = 0; index < equipment_count; ++index)
                if (GetItemProperty(equipment[index], 3) == rule->parameters[alternative])
                    return 1;
            break;
        }
        case 11:
            if (phase || signed_amount <= 0)
                return 0;
            if (rule->parameters[alternative] > signed_amount)
                return 1;
            return 0;
        case 12:
            if (phase || signed_amount <= 0)
                return 0;
            if (rule->parameters[alternative] < signed_amount)
                return 1;
            return 0;
        case 13:
            if (phase || signed_amount >= 0)
                return 0;
            if (rule->parameters[alternative] > -signed_amount)
                return 1;
            return 0;
        case 14:
            if (phase || signed_amount >= 0)
                return 0;
            if (rule->parameters[alternative] < -signed_amount)
                return 1;
            return 0;
        case 15: {
            u16 equipment[2];
            u32 status_index;
            u8 status_found;
            u8 result;
            u8 *actor_copy, *target_copy;

            if (phase || !ability)
                return 0;
            if (!rule->parameters[alternative])
                break;
            status_found = 0;
            for (status_index = 0; status_index <= 20; ++status_index)
                status_found |= gSimulatedStatusIds[status_index] == rule->parameters[alternative];
            if (status_found && actor == target)
                break;
            if (status_mask) {
                if (TestRuleStatusBit(status_mask, rule->parameters[alternative]))
                    return 1;
                break;
            }
            if (!GetEquipmentItemsForUnit(actor, equipment))
                equipment[0] = 0;
            actor_copy = AllocateBattleMemory(264);
            target_copy = AllocateBattleMemory(264);
            gCopyBytes(actor_copy, actor, 264);
            gCopyBytes(target_copy, target, 264);
            result = EvaluateCopiedUnitStatus(actor_copy, target_copy, ability,
                        equipment[0], rule->parameters[alternative], 0);
            FreeBattleMemory(target_copy);
            FreeBattleMemory(actor_copy);
            if (result)
                return 1;
            break;
        }
        case 16: {
            u16 equipment[2];
            u32 status_index, simulation_index;
            u8 result;
            u8 *actor_copy, *target_copy;

            if (phase || !ability)
                return 0;
            if (status_mask) {
                for (status_index = 0; status_index <= 20; ++status_index) {
                    if (TestRuleStatusBit(status_mask, gSimulatedStatusIds[status_index]))
                        return 1;
                }
                return 0;
            }
            if (!GetEquipmentItemsForUnit(actor, equipment))
                equipment[0] = 0;
            actor_copy = AllocateBattleMemory(264);
            target_copy = AllocateBattleMemory(264);
            for (simulation_index = 0; simulation_index <= 20; ++simulation_index) {
                gCopyBytes(actor_copy, actor, 264);
                gCopyBytes(target_copy, target, 264);
                result = EvaluateCopiedUnitStatus(actor_copy, target_copy, ability, equipment[0],
                    gSimulatedStatusIds[simulation_index], 0);
                if (result)
                    break;
            }
            FreeBattleMemory(target_copy);
            FreeBattleMemory(actor_copy);
            if (result)
                return 1;
            return 0;
        }
        case 17: {
            u8 target_class;
            if (phase || actor == target || signed_amount < 0)
                return 0;
            if (ability && !GetAbilityProperty(ability, 16))
                return 0;
            if (rule == &gSpecialTargetClassRule) {
                if (UnitField03InRange6To18(target))
                    return 1;
                return 0;
            }
            if (!rule->parameters[alternative])
                break;
            target_class = ReadUnitField(target, 3);
            switch (ReadUnitField(target, 1)) {
            case 3: case 4: case 13: target_class = 1; break;
            case 8: case 11: target_class = 5; break;
            case 9: case 10: target_class = 3; break;
            case 12: target_class = 4; break;
            }
            if (target_class == rule->parameters[alternative])
                return 1;
            break;
        }
        case 19:
            if (phase)
                return 0;
            break;
        }
    }
    if (rule->kind == 20)
        return 1;
    return 0;
}
