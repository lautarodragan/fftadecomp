/* BattleCallbackProducer_000B3150: [0x080B3150, 0x080B336C), 540 bytes, pure C
 * (replaces a register-pinned candidate).  Allocates and clears a 0x15C4-byte
 * target-search work area for `context`, resolves the actor at the input
 * cell, stores its height projection, collects the eligible actors twice
 * (modes 0 and 1) through the context's payload visitors, sums
 * func_081304E0 over the second list and stores func_08130454's result.
 *
 * Source shapes the original shows:
 * - the work-area clear is an inline helper taking the size: written
 *   directly after the allocation, CSE keeps the 0x15C4 constant in a
 *   callee-saved register across the allocator call, where the original
 *   loads it again from the pool;
 * - CollectActors returns the count and the caller stores it, so the
 *   count's address is formed after the visit and the stored byte is read
 *   back (strb; ldrb);
 * - the unit's x/y bytes are u8 converted to s8 at the call (ldrb; lsl/asr);
 * - the second list's base is taken before the count test and copied into
 *   the cursor inside it. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

typedef struct BattleUnit {
    u8 unknown000[246];
    u8 x246, y247;
} BattleUnit;
typedef struct BattleContent BattleContent;
typedef struct BattleActor {
    BattleUnit *unit;
    u8 unknown004[124];
    BattleContent *content;
} BattleActor;

typedef struct ActorSelection {
    BattleActor *excluded;
    BattleActor *target;
    BattleActor **output;
    u8 count;
    u8 mode;
} ActorSelection;

typedef struct BattleTargetWork {
    u8 unknown0000[0x141c];
    BattleActor *context;
    BattleActor *target;
    /* Physical spans between the observed fields, not runtime count guards. */
    BattleActor *first_targets[13];
    BattleActor *second_targets[56];
    u8 first_count, second_count;
    u16 initial_halfword;
    u16 flags, result;
    u32 unknown1540;
    u32 span1544, projection1548, projection154c;
    u8 unknown1550[44];
    u16 trailing157c;
    u8 unknown157e[70];
} BattleTargetWork;

#define OFF(T,F) ((u32)&((T *)0)->F)
typedef char selection_size[sizeof(ActorSelection) == 16 ? 1 : -1];
typedef char work_size[sizeof(BattleTargetWork) == 0x15c4 ? 1 : -1];
typedef char work_context[OFF(BattleTargetWork,context) == 0x141c ? 1 : -1];
typedef char work_target[OFF(BattleTargetWork,target) == 0x1420 ? 1 : -1];
typedef char work_first[OFF(BattleTargetWork,first_targets) == 0x1424 ? 1 : -1];
typedef char work_second[OFF(BattleTargetWork,second_targets) == 0x1458 ? 1 : -1];
typedef char work_count[OFF(BattleTargetWork,first_count) == 0x1538 ? 1 : -1];
typedef char work_end[OFF(BattleTargetWork,trailing157c) == 0x157c ? 1 : -1];

typedef void (*ClearCallback)(void *, u32);
typedef u32 (*ActorCallback)(BattleActor *, ActorSelection *);
extern ClearCallback data_0836D4B8;
extern void CallClear(void *, u32, ClearCallback);
extern void *AllocateGlobalPoolBytes(u32);
extern BattleActor *func_08099644(BattleContent *, s8, s8);
extern u32 func_08099C1C(BattleActor *, s8, s8);
extern u32 func_080C8240(BattleUnit *);
extern void VisitContextPayloadsAt18(BattleContent *, ActorCallback, ActorSelection *);
extern void VisitContextPayloadsAt14(BattleContent *, ActorCallback, ActorSelection *);
extern u32 AppendEligibleBattleActor(BattleActor *, ActorSelection *);
extern u32 func_081304E0(BattleUnit *);
extern u32 func_08130454(BattleUnit *, BattleUnit *, u32);

static inline void ClearAllocation(void *memory, u32 size)
{
    CallClear(memory, size, data_0836D4B8);
}

static inline u8 CollectActors(BattleActor *context, BattleActor *target,
    BattleActor **output, u8 mode)
{
    ActorSelection selection;

    CallClear(&selection, sizeof(ActorSelection), data_0836D4B8);
    selection.excluded = context;
    selection.target = target;
    selection.mode = mode;
    selection.output = output;
    selection.count = 0;
    if ((u8)func_080C8240(context->unit))
        VisitContextPayloadsAt18(context->content, AppendEligibleBattleActor, &selection);
    else
        VisitContextPayloadsAt14(context->content, AppendEligibleBattleActor, &selection);
    return selection.count;
}

BattleTargetWork *BattleCallbackProducer_000B3150(
    BattleActor *context, u8 input_x, u8 input_y, u16 initial_halfword)
{
    BattleTargetWork *work;
    BattleActor *target;
    BattleUnit *unit;
    u32 projection, total;
    s32 count, remaining;
    BattleActor **targets, **cursor;
    BattleActor *sum_context, *sum_target;

    work = AllocateGlobalPoolBytes(sizeof(BattleTargetWork));
    ClearAllocation(work, sizeof(BattleTargetWork));
    work->context = context;
    target = func_08099644(context->content, (s8)input_x, (s8)input_y);
    work->target = target;
    unit = target->unit;
    projection = func_08099C1C(target, unit->x246, unit->y247);
    work->projection154c = (projection << 12) + 0x1000;
    work->projection1548 = (projection << 12) + 0x1000;
    work->span1544 = 1536;
    work->initial_halfword = initial_halfword;

    work->first_count = CollectActors(work->context, work->target, work->first_targets, 0);
    work->second_count = CollectActors(work->context, work->target, work->second_targets, 1);

    count = work->second_count;
    sum_context = work->context;
    sum_target = work->target;
    targets = work->second_targets;
    total = 0;
    if ((s32)total < count) {
        cursor = targets;
        remaining = count;
        do {
            total += func_081304E0((*cursor++)->unit);
        } while (--remaining != 0);
    }
    work->result = func_08130454(sum_context->unit, sum_target->unit, total);
    work->flags |= 4;
    work->trailing157c = 0;
    return work;
}
