/* 0x080C1EB4..0x080C2314 (1,120 bytes): fill the action planner's work area for
 * one owner: the two groups of owners (own side first), the candidate count,
 * and the usable abilities, filtered, compacted and shuffled.
 *
 * Shapes that matter for the bytes: the copy routine is called through a
 * pointer to its cell declared at the call, so loop.c hoists the cell address;
 * the filter and compaction loops share one index variable, the shuffle has
 * its own. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef struct UnitC1EB4 UnitC1EB4;
typedef struct ContextC1EB4 ContextC1EB4;
typedef struct OwnerC1EB4 {UnitC1EB4 *unit;u8 pad04[124];ContextC1EB4 *context;} OwnerC1EB4;
typedef struct EntryC1EB4 {OwnerC1EB4 *owner;u8 data04[804];} EntryC1EB4;
typedef struct GroupC1EB4 {EntryC1EB4 entries[13];u16 count;} GroupC1EB4;
typedef struct OutputC1EB4 {
    ContextC1EB4 *context;OwnerC1EB4 *owner;u16 abilities[40];u16 ability_count;
    GroupC1EB4 first;GroupC1EB4 second;u8 unknown5274;u8 candidate_count;
} OutputC1EB4;
typedef struct EffectC1EB4 {u8 unknown0;u8 selector;u8 unknown2[2];} EffectC1EB4;
typedef void (*CopyC1EB4)(void *,const void *,u32);
typedef char EntrySizeC1EB4[sizeof(EntryC1EB4)==808?1:-1];
typedef char GroupSizeC1EB4[sizeof(GroupC1EB4)==10508?1:-1];
typedef char AbilityCountOffsetC1EB4[(u32)&((OutputC1EB4 *)0)->ability_count==0x58?1:-1];
typedef char SecondCountOffsetC1EB4[(u32)&((OutputC1EB4 *)0)->second.count==0x5270?1:-1];
typedef char CandidateCountOffsetC1EB4[(u32)&((OutputC1EB4 *)0)->candidate_count==0x5275?1:-1];
extern const EffectC1EB4 data_08553E70[];
extern CopyC1EB4 data_0836D4BC;
extern u32 RetailCall_08002804(void);
extern u32 RetailCall_08099d08(ContextC1EB4 *,OwnerC1EB4 **);
extern u32 RetailCall_08099d34(ContextC1EB4 *,OwnerC1EB4 **);
extern u32 RetailCall_0809a740(ContextC1EB4 *);
extern u32 RetailCall_0809a77c(ContextC1EB4 *);
extern void RetailCall_080c1b8c(OwnerC1EB4 *,GroupC1EB4 *,OwnerC1EB4 **,s32);
extern u32 RetailCall_080c7ea4(const UnitC1EB4 *,u32);
extern u32 RetailCall_080c8240(const UnitC1EB4 *);
extern u32 RetailCall_080c8298(const UnitC1EB4 *);
extern u32 RetailCall_080ccd50(u16,u8);
extern u32 RetailCall_080cdb54(const UnitC1EB4 *);
extern u32 RetailCall_080cdb6c(const UnitC1EB4 *);
extern u32 RetailCall_080cdb9c(const UnitC1EB4 *);
extern u32 RetailCall_0812f1dc(u16);
extern u32 RetailCall_08133970(u8);
extern u32 RetailCall_08134094(u16 *,const UnitC1EB4 *);
extern u32 RetailCall_0813413c(const UnitC1EB4 *,u16);
extern void RetailCall_08142250(void *,const void *,u32,CopyC1EB4);
extern s32 RetailCall_08142950(s32,s32);
void CoreRegion30_000C1EB4(OutputC1EB4 *,OwnerC1EB4 *);

static inline s32 RemoveOwner(OwnerC1EB4 **owners, s32 count, OwnerC1EB4 *excluded)
{
    s32 i;
    for (i = 0; i < count; i++) {
        if (owners[i] == excluded) {
            s32 last = count - 1;
            if (i < last) {
                CopyC1EB4 *copy = &data_0836D4BC;
                RetailCall_08142250(&owners[i], &owners[i + 1], (last - i) * 4, *copy);
            }
            return last;
        }
    }
    return count;
}

void CoreRegion30_000C1EB4(OutputC1EB4 *output, OwnerC1EB4 *owner)
{
    u8 side;
    s32 i, ability, pass;

    output->context = owner->context;
    output->owner = owner;
    side = RetailCall_080c8240(owner->unit);
    if ((u8)RetailCall_080cdb54(owner->unit))
        side = (s16)RetailCall_08002804() % 2;
    if ((u8)RetailCall_080cdb6c(owner->unit))
        side ^= 1;
    if ((u8)RetailCall_080c8298(owner->unit)) {
        OwnerC1EB4 *owners[13];
        u16 count = RetailCall_08099d08(output->context, owners);
        count += RetailCall_08099d34(output->context, owners + count);
        output->second.count = count;
        for (i = 0; i < count; i++)
            output->second.entries[i].owner = owners[i];
        output->candidate_count = output->second.count;
        return;
    }
    if (side == 0) {
        OwnerC1EB4 *owners[13];
        u16 count = RetailCall_08099d08(output->context, owners);
        count = RemoveOwner(owners, count, output->owner);
        owners[count++] = output->owner;
        RetailCall_080c1b8c(owner, &output->first, owners, count);
        count = RetailCall_08099d34(output->context, owners);
        count = RemoveOwner(owners, count, output->owner);
        RetailCall_080c1b8c(owner, &output->second, owners, count);
    } else {
        OwnerC1EB4 *owners[13];
        u16 count = RetailCall_08099d34(output->context, owners);
        count = RemoveOwner(owners, count, output->owner);
        owners[count++] = output->owner;
        RetailCall_080c1b8c(owner, &output->first, owners, count);
        count = RetailCall_08099d08(output->context, owners);
        count = RemoveOwner(owners, count, output->owner);
        RetailCall_080c1b8c(owner, &output->second, owners, count);
    }
    if ((u8)RetailCall_080c8240(owner->unit))
        output->candidate_count = RetailCall_0809a740(output->context);
    else
        output->candidate_count = RetailCall_0809a77c(output->context);
    output->ability_count = RetailCall_08134094(output->abilities, owner->unit);
    for (ability = 0; ability < output->ability_count; ability++) {
        if (output->abilities[ability]) {
            const u8 *effects = (const u8 *)RetailCall_080ccd50(output->abilities[ability], 9);
            s32 found = 0;
            s32 j;
            for (j = 0; j < 3; j++) {
                const EffectC1EB4 *effect = &data_08553E70[effects[j]];
                if ((u8)RetailCall_08133970(effect->selector))
                    found = 1;
            }
            if (!found) {
                if (!(u8)RetailCall_0812f1dc((u8)RetailCall_0813413c(owner->unit, output->abilities[ability])))
                    output->abilities[ability] = 0;
            }
        }
    }
    for (ability = 0; ability < output->ability_count; ability++) {
        if (output->abilities[ability] == 0) {
            /* As in the original: tests count - 1 > 0, not the entries left. */
            if (output->ability_count - 1 > 0) {
                CopyC1EB4 *copy = &data_0836D4BC;
                s32 next = ability + 1;
                RetailCall_08142250(&output->abilities[ability], &output->abilities[ability + 1],
                                    (output->ability_count - next) * 2, *copy);
            }
            ability--;
            output->ability_count--;
        }
    }
    for (pass = 0; pass < output->ability_count; pass++) {
        s32 a = (s16)RetailCall_08002804() % output->ability_count;
        s32 b = (s16)RetailCall_08002804() % output->ability_count;
        if (a != b) {
            u16 swap = output->abilities[a];
            output->abilities[a] = output->abilities[b];
            output->abilities[b] = swap;
        }
    }
    if (!(u8)RetailCall_080cdb9c(owner->unit)
        && RetailCall_080c7ea4(owner->unit, 2) != 60 && RetailCall_080c7ea4(owner->unit, 2) != 61) {
        s32 a, b;
        output->abilities[output->ability_count] = 0;
        output->ability_count++;
        a = (s16)RetailCall_08002804() % output->ability_count;
        b = output->ability_count - 1;
        if (a != b) {
            u16 swap = output->abilities[a];
            output->abilities[a] = output->abilities[b];
            output->abilities[b] = swap;
        }
    }
}
