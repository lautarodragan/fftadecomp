#include "abi/upstream/shubshub/control_flags.h"
#define SHADOW g_control_flags_03000940
struct Task;
struct DefinitionEvent {
    u16 state, unknown02;
    void *record;
    u32 unknown08[3];
    u16 definition, parameter;
    u32 unknown24;
};
struct DefinitionTargets {
    u8 target_count, target_index, delay, variant;
    u8 parameter, unknown05[3];
    struct Task *children[2];
    struct Task *auxiliary, *startup;
    void *record;
};
typedef char TargetsSize28[sizeof(struct DefinitionTargets)==28?1:-1];
typedef char EventSize28[sizeof(struct DefinitionEvent)==28?1:-1];
typedef char RecordOffset24[(u32)&((struct DefinitionTargets*)0)->record==24?1:-1];
typedef u32 (*DefinitionCallback)(struct Task*, struct DefinitionEvent*, void*);
/* R2 is the real initialized fullword0/5; retail callee E0402..404
 * consumes LOW8 itself. Canonical helper implementation remains unchanged. */
extern struct Task *CreateDefinitionStartupRawCount(void *, const void *, u32, u8,
                                             const s16 *, struct Task *);
extern void ClearDefinitionDisplay(void);
extern struct Task *PollDefinitionStartup(struct Task *);
extern u32 GetDefinitionTargetCount(void *, u16);
extern struct Task *CreateDefinitionAuxiliary(const void *, struct Task *);
/* This caller consumes the callee-zero-extended full R0 without a caller cast. */
extern u16 GetDefinitionDisplayMask(u8);
extern u32 PollDefinitionTaskArray(struct Task **, u16);
extern void *GetDefinitionTargetRecord(void *, u8);
extern struct Task *CreateDefinitionChild(DefinitionCallback, u16,
                                          struct DefinitionEvent *, struct Task *);
extern u32 AdvanceDefinitionEffect(struct Task *, struct DefinitionEvent *, void *);
extern struct Task *PollDefinitionAuxiliary(struct Task *);
extern const u8 gDefinitionStartupSequence[], gDefinitionAuxiliarySequence[];

static inline u32 IsTaskActive(struct Task *task)
{
    if(task) return 1;
    return 0;
}

u32 AdvanceDefinitionTargetSequence(struct Task *task, struct DefinitionEvent *event,
                                    struct DefinitionTargets *targets)
{
    struct DefinitionEvent child;

    switch (event->state) {
    case 0: {
        u32 count;
        u32 mode;

        targets->parameter = event->parameter;
        targets->record = event->record;
        targets->variant = 0;
        if ((s16)event->definition == 101)
            targets->variant = 1;
        else if ((s16)event->definition == 265)
            targets->variant = 2;
        count = 5;
        if (targets->parameter != 0)
            count = 0;
        mode = 1;
        if (targets->variant == 2)
            mode = 7;
        targets->startup = CreateDefinitionStartupRawCount(targets->record,
                    gDefinitionStartupSequence, count, mode, 0, task);
        break;
    }
    case 1:
        ClearDefinitionDisplay();
        break;
    case 256:
        targets->startup = PollDefinitionStartup(targets->startup);
        if (targets->startup != 0)
            break;
        targets->target_count = GetDefinitionTargetCount(targets->record, 0);
        if (targets->variant == 2)
            targets->target_count--;
        if (targets->target_count == 0) {
            event->state = 2;
            break;
        }
        targets->auxiliary = CreateDefinitionAuxiliary(gDefinitionAuxiliarySequence, task);
        SHADOW.display |= GetDefinitionDisplayMask(2);
        targets->delay = 1;
        targets->target_index = 0;
        ++event->state;
        break;
    case 257: {
        u32 slot;

        PollDefinitionTaskArray(targets->children, 2);
        if (--targets->delay != 0)
            break;
        slot = IsTaskActive(targets->children[0]);
        child.definition = targets->target_index;
        child.parameter = targets->variant;
        child.record = GetDefinitionTargetRecord(targets->record, targets->target_index);
        targets->children[slot] = CreateDefinitionChild(AdvanceDefinitionEffect, 48, &child, task);
        targets->delay = 54;
        ++targets->target_index;
        if (targets->target_index == targets->target_count)
            ++event->state;
        break;
    }
    case 258:
        targets->auxiliary = PollDefinitionAuxiliary(targets->auxiliary);
        if (targets->auxiliary != 0)
            break;
        if ((u8)PollDefinitionTaskArray(targets->children, 2) == 0)
            break;
        SHADOW.display &= ~GetDefinitionDisplayMask(2);
        event->state = 2;
        break;
    }
    return 0;
}
