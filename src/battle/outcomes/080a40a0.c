/* AppendFlaggedBattleOutcomes, 0x080A40A0 (468 bytes). Plain C.
 *
 * `channel` is one function-scope counter for the target scan and the effect
 * channels (two counters swap r3 and r5). The actor/target pair is written
 * through a pointer because the original addresses it apart from the
 * amounts, descriptor and flags of the same workspace. */
#define ADDR_0836D4BC 0x0836d4bc
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef struct Unit { u8 before_hp[24]; u16 current_hp; u8 before_position[220]; u8 x,y; } Unit;
typedef struct Actor { Unit *unit; } Actor;
typedef struct TargetRow {
    Actor *actor;
    u8 before_flags[8];
    u16 flags;
    u8 before_word_flags[2];
    u32 word_flags;
    u8 descriptor[8];
    u8 before_amount[2];
    u16 amount;
    u8 remaining[12];
} TargetRow;
typedef struct OutcomeBlock {
    Actor *actor;
    u16 flags;
    u8 before_mode[3];
    u8 mode,x,y;
    u8 before_sentinel[16];
    u8 sentinel;
    u8 before_targets[3];
    TargetRow targets[15];
    u8 before_target_count[12];
    u8 target_count;
    u8 end_alignment[3];
} OutcomeBlock;
typedef struct OutcomeContext {u8 before_count[0x26bd];u8 count;} OutcomeContext;
typedef struct EffectUnits { Unit *actor,*target; } EffectUnits;
extern void InitializeEffect(u32,u32,u32);
extern void SelectEffectUnit(Unit*);
extern void SelectEffectChannel(u32);
extern u32 EffectChannelEnabled(void);
extern void PrepareEffectChannel(u32);
extern u32 CalculateEffectAmount(void);
extern void ApplySelectedEffect(void);
#define CopyBytes (*(EffectCopyFunction *)ADDR_0836D4BC)
typedef char CheckRow[(sizeof(TargetRow)==44)?1:-1];
typedef char CheckBlock[(sizeof(OutcomeBlock)==708)?1:-1];

typedef struct RuleContext { u8 before_units[96]; EffectUnits units; u8 before_descriptor[8]; u8 descriptor[8]; u8 before_amounts[8]; u16 amounts[2]; u8 before_flags[2]; u16 flags; } RuleContext;
extern RuleContext BattleRuleWorkspace;
typedef char CheckRuleContextFlags[((u32)&((RuleContext*)0)->flags==134)?1:-1];

typedef void (*EffectCopyFunction)(const void *,void *,u32);

void AppendFlaggedBattleOutcomes(OutcomeContext *) __asm__("CoreFrontier_000A40A0");
void AppendFlaggedBattleOutcomes(OutcomeContext *context)
{
    Actor *collected[13];
    s32 collected_count = 0;
    OutcomeBlock *block = (OutcomeBlock *)context;
    s32 index = 0;
    s32 channel;
    u32 amount;

    /* Retail has no separate capacity guard for this stack collection. */
    for (; index < context->count; index++, block++) {
        if (block->flags & 0x800)
            collected[collected_count++] = block->actor;
        for (channel = 0; channel < block->target_count; channel++) {
            if (block->targets[channel].word_flags & 0x1000)
                collected[collected_count++] = block->targets[channel].actor;
        }
    }
    if (!collected_count)
        return;
    block = (OutcomeBlock *)context + context->count;
    for (index = 0; index < collected_count; index++, block++, context->count++) {
        block->targets[0].actor = collected[index];
        block->x = collected[index]->unit->x;
        block->y = collected[index]->unit->y;
        block->mode = 10;
        block->sentinel = 255;
        block->target_count = 1;
        block->targets[0].flags |= 0xc0;
        InitializeEffect(5,0,0);
        {
            Unit *selected_unit = block->targets[0].actor->unit;
            EffectUnits *units = &BattleRuleWorkspace.units;
            units->actor = selected_unit;
            units->target = selected_unit;
        }
        for (channel = 0; channel <= 2; channel++) {
            SelectEffectUnit(0);
            SelectEffectChannel((u8)channel);
            if ((u8)EffectChannelEnabled()) {
                PrepareEffectChannel(channel);
                SelectEffectUnit(block->targets[0].actor->unit);
                amount = CalculateEffectAmount();
                if (channel <= 1)
                    BattleRuleWorkspace.amounts[channel] = amount;
                block->targets[0].amount = amount;
                block->targets[0].flags |= 1;
                block->targets[0].actor->unit->current_hp -= amount;
                CopyBytes(BattleRuleWorkspace.descriptor, block->targets[0].descriptor, 8);
                ApplySelectedEffect();
                CopyBytes(block->targets[0].descriptor, BattleRuleWorkspace.descriptor, 8);
                if (BattleRuleWorkspace.flags & 0x20)
                    block->targets[0].word_flags |= 0x4000;
            }
        }
    }
}
