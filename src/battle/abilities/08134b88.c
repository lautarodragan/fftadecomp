/* JudgeAction (0x08134B88, 1,616 bytes): plain C, no asm, no
 * register pins, exact with agbcc -O2 -mthumb-interwork.
 * Three passes over the action list pick the best violation:
 * kind-2 actions first, then the first action's rows (ability 0/223, with
 * an optional second action for the same actor), then every matching
 * action's rows. Levers, all plain C: FindBrokenLawInline keeps its result in
 * a local with one return (the original's r0 join copied into r7); the
 * accumulated amount goes through an int temporary so the (s16) extension
 * survives; `status` is an int so the bit test stays an arithmetic shift;
 * the pass-2 and pass-3 loop indices and row counts are block-local and
 * the pass-1 action index is declared first (stack-slot order and the
 * known-zero register CSE picks; GCSE numbers the loop-increment copies in
 * hash-bucket order, (13773 + regno) mod table size, and the low regno of
 * the pass-1 index puts its copy between pass 2's and pass 3's as in the
 * original's sp+92..104); RedCardRuleOf reads the rule through a pointer local:
 * its gLaws load then sits next to the use, the movable loop.c combines
 * with the search loop's load has lifetime 2 and stays in the action loop
 * instead of becoming a spilled function-wide pseudo, so the reload
 * registers rotate as in the original; CardForViolation keeps the rule type and
 * the status byte in one local, so once the status byte is loaded cse2
 * no longer knows a register equal to 1 for the bit test and the AND gets
 * its own `movs r1, #1`. Pass 1 reads the first row's flags through the
 * returned pointer (`first`) inside a one-trip do/while, and `row` is set
 * from `first + (action_count & ~0xFF)` (action_count is a u8 count, so the
 * term is 0): cse sees no copy and keeps the flags read on `first`, the
 * LOOP_BEG note stops regmove from moving it back to `row` after combine
 * folds the zero (nonzero_bits), so the row pointer has 44 weighted
 * references at flow instead of 46 (priority 4772 < the pass-3 preheader
 * copy's 4827) and global allocation gives the copy r8 and the row r9 as
 * in the original. A plain `row = first` is canonicalised back (26 off);
 * the zero term without the loop is undone by regmove (26 off).
 * Prototypes follow the callee definitions in the tree; the ability is a
 * u16 throughout (ActionMatchesLaw takes u16/u8/u8/s16 as in 0x0813522C's
 * view, and a u32 ability would be truncated at each call). */
#ifndef ACTION_RULE_SELECTION_INTERFACES_H
#define ACTION_RULE_SELECTION_INTERFACES_H
#include "game/state.h"

typedef signed short s16;
struct UnitNode { Unit *unit; };
struct Action { struct UnitNode *node; u16 flags; u8 unknown6[3]; u8 kind; u8 unknown10[6]; u16 ability; };
struct TargetRow { struct UnitNode *node; u8 unknown4[8]; u16 flags; u8 unknown14[6]; u8 states[8]; u16 unknown28; u16 amount; u8 unknown32[12]; };
struct Candidate { u8 priority, rule_index; u16 unknown2; struct TargetRow *row; Unit *actor; u16 amount, unknown14; };
struct EffectState { Unit *actor, *target; u8 unknown8[30]; u16 flags; u8 unknown40[8]; const u8 *effect; };
extern struct EffectState gEffectState;
extern void (*const ClearRuleCandidate)(void *,u32);
extern u32 CountActions(void *);
extern struct Action *GetAction(void *,u32);
extern struct Action *GetActionHeader(struct Action *);
extern struct TargetRow *GetTargetRow(struct Action *,int);
extern u32 CountTargetRows(struct Action *);
extern u8 ActionMatchesLaw(Unit *,Unit *,u16,u8,u8,s16,const u8 *,const Law *);
extern void KeepWorseViolation(struct Candidate *,const struct Candidate *);
extern u8 GiveCardForAction(Unit *,u32,u16,u8,s16,u32,u8,u8);
extern int UnitField19IsZero(Unit *);
extern void InitializeEffect(u16,u16,u8);
extern void SelectEffectSlot(u8);
extern u32 EffectPredicate(void);
extern u32 ResolutionPredicate(void);
extern void SetEffectTarget(u32);
extern void MarkEffectSlot(u32);
typedef char check_candidate16[sizeof(struct Candidate)==16?1:-1];
typedef char check_row44[sizeof(struct TargetRow)==44?1:-1];
#endif

static inline u32 FindBrokenLawInline(Unit *actor, Unit *target, u16 ability, u8 mode,
                                   s16 amount, const u8 *states)
{
    int i;
    u32 result;
    for (i = 0; i < gGame.battle.law_count; i++) {
        if (ActionMatchesLaw(actor, target, ability, mode, 0, amount, states, &gLaws[gGame.battle.laws[i]])) {
            result = i + 1;
            goto done;
        }
    }
    result = 0;
done:
    return result;
}

static inline u8 RedCardRuleOf(u32 rule)
{
    const Law *r = &gLaws[gGame.battle.laws[rule - 1]];
    return r->red_card_rule;
}

static inline u8 CardForViolation(u32 rule, Unit *actor, Unit *target, u16 ability, const u8 *states)
{
    int slot;
    int status;
    status = RedCardRuleOf(rule);
    switch (status) {
    case 2:
    case 3:
        if (!target || !ability) break;
        InitializeEffect(ability, 0, 0);
        gEffectState.flags |= 16;
        gEffectState.actor = actor;
        gEffectState.target = target;
        for (slot = 0; slot <= 2; slot++) {
            SelectEffectSlot((u8)slot);
            if ((u8)EffectPredicate() && (u8)ResolutionPredicate()) {
                SetEffectTarget((u32)target);
                MarkEffectSlot(slot);
                if (gEffectState.effect[1] == 59) return 3;
            }
        }
    case 1:
        if (!target || !states) break;
        status = states[0];
        if ((status >> 6) & 1) return 3;
        if ((u8)UnitField19IsZero(target)) return 3;
    }
    return 1;
}

u8 JudgeAction(void *actions, u8 ask_only, u8 force_ability33)
{
    struct Candidate best, candidate;
    int i;
    int action_count;
    u16 amount;
    u16 ability;
    Unit *actor;
    struct Action *action;
    struct Action *second;
    struct Action *header;
    struct TargetRow *row, *row2;
    Unit *target;
    u32 found;
    int applicable;
    int sum;

    ClearRuleCandidate(&best, 16);
    action_count = (u8)CountActions(actions);
    amount = 0;
    {
    for (i = 0; i < action_count; i++) {
        action = GetAction(actions, i);
        header = GetActionHeader(action);
        {
            struct TargetRow *first = GetTargetRow(action, 0);
            int counted;
            row = (struct TargetRow *)((u32)first + (action_count & ~0xFF));
            do {
                counted = first->flags & 1;
            } while (0);
            if (counted) {
                sum = (s16)amount;
                amount = sum + row->amount;
            }
        }
        if (header->kind != 2) continue;
        actor = header->node->unit;
        target = row->node->unit;
        found = FindBrokenLawInline(actor, target, 0, 1, amount, row->states);
        if (!found) continue;
        candidate.priority = CardForViolation(found, actor, target, 0, row->states);
        candidate.rule_index = found;
        candidate.row = row;
        candidate.amount = amount;
        candidate.actor = actor;
        KeepWorseViolation(&best, &candidate);
    }
    }
    if (best.priority) {
        if (ask_only) return best.priority;
        return GiveCardForAction(best.actor, (u32)best.row->node->unit, 0, 1, (s16)best.amount,
                                (u32)best.row->states, best.priority, best.rule_index);
    }

    action = GetAction(actions, 0);
    header = GetActionHeader(action);
    actor = header->node->unit;
    if (header->flags & 0x2000) ability = 233;
    else if (header->flags & 0x4000) ability = 329;
    else ability = header->ability;
    second = 0;
    if ((ability == 0 || ability == 223) && (u32)action_count > 1) {
        second = GetAction(actions, 1);
        if (GetActionHeader(second)->node->unit != actor) second = 0;
    }
    amount = 0;
    if (ability == 0 || ability == 223) {
        int n = CountTargetRows(action);
        int r;
        for (r = 0; r < n; r++) {
            applicable = 0;
            row = GetTargetRow(action, r);
            amount = 0;
            target = 0;
            if (row->flags & 64) continue;
            if (row->flags & 1) {
                applicable = 1;
                amount = row->amount;
                target = row->node->unit;
            }
            if (second) {
                row2 = GetTargetRow(second, r);
                if (row2->flags & 1) {
                    applicable = 1;
                    sum = (s16)amount;
                    amount = sum + row2->amount;
                    target = row->node->unit;
                }
            }
            if (!applicable) continue;
            found = FindBrokenLawInline(actor, target, ability, 0, amount, row->states);
            if (!found) continue;
            candidate.priority = CardForViolation(found, actor, target, ability, row->states);
            candidate.rule_index = found;
            candidate.row = row;
            candidate.amount = amount;
            candidate.actor = actor;
            KeepWorseViolation(&best, &candidate);
        }
        if (best.priority) {
            if (ask_only) return best.priority;
            return GiveCardForAction(best.actor, (u32)best.row->node->unit, ability, 0, (s16)best.amount,
                                    (u32)best.row->states, best.priority, best.rule_index);
        }
        return 0;
    }
    {
        int i;
        for (i = 0; i < action_count; i++) {
            int n, r;
            action = GetAction(actions, i);
            n = CountTargetRows(action);
            header = GetActionHeader(action);
            if (!(header->flags & 0x6000) && header->ability != ability) continue;
            if (!header->node) continue;
            if (header->node->unit != actor) continue;
            if (header->kind == 9 || (u8)(header->kind - 11) <= 1) continue;
            if (force_ability33) ability = 33;
            for (r = 0; r < n; r++) {
                row = GetTargetRow(action, r);
                if (!row->node) continue;
                target = row->node->unit;
                if (row->flags & 64) continue;
                if (!(row->flags & 128)) continue;
                amount = 0;
                if (row->flags & 1) amount = row->amount;
                found = FindBrokenLawInline(actor, target, ability, 0, amount, row->states);
                if (!found) continue;
                candidate.priority = CardForViolation(found, actor, target, ability, row->states);
                candidate.rule_index = found;
                candidate.row = row;
                candidate.amount = amount;
                candidate.actor = actor;
                KeepWorseViolation(&best, &candidate);
            }
        }
    }
    if (best.priority) {
        if (ask_only) return best.priority;
        return GiveCardForAction(best.actor, (u32)best.row->node->unit, ability, 0, (s16)best.amount,
                                (u32)best.row->states, best.priority, best.rule_index);
    }
    return 0;
}
