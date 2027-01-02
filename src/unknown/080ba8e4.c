#include "ffta/types.h"
struct BattleTransitionNode {
    u8 *unit;
    u8 unknown04[4];
    s16 x, y, z;
    u8 unknown0e[17];
    s8 direction;
    u8 unknown20[16];
    u32 flags;
    u8 unknown34[32];
    void *object;
};
struct BattleActorTransition {
    u32 content, unknown04;
    struct BattleTransitionNode *node;
    u16 unknown0c, counter;
    s16 original_y;
    u16 unknown12;
    void *effect;
    u8 flags, unknown19[3];
    u16 selector, depth;
    u16 continuation[1];
};
struct BattleTransitionShadow {
    u8 unknown00[74];
    volatile u8 enable, mask, level, fade;
};
typedef void (*SetTransitionObjectFields)(void *, u32, u32, u32, u32, u32);
extern struct BattleTransitionShadow gDisplayRegisters;
extern SetTransitionObjectFields TransitionObjectFields;
extern void StartTransitionCoordinates(s32, s32, s32);
extern u32 PollTransitionCoordinates(void);
extern void ApplyTransitionNodeOperation(struct BattleTransitionNode *, u32, s32, u32);
extern void PlaySoundOnOwnPlayer(u32);
extern void SetTransitionNodeDuration(struct BattleTransitionNode *, u32, u32);
extern void *CreateTransitionEffect(u32);
extern u8 PollTransitionEffect(void *);
extern void DestroyTransitionEffect(void *);
extern s32 DivideTransitionSigned(s32, s32);

u32 AdvanceBattleActorTransition(struct BattleActorTransition *state)
{
    switch (state->selector) {
    case 0:
        StartTransitionCoordinates(state->node->x, state->node->y, state->node->z);
        state->selector = 1;
        break;
    case 1:
        if (PollTransitionCoordinates() != 0)
            break;
        goto pop_continuation;
    case 2:
        /* agbcc volatile-byte stores already emit the original read-before-store. */
        gDisplayRegisters.enable = 64;
        gDisplayRegisters.mask = 63;
        gDisplayRegisters.level = 0;
        gDisplayRegisters.fade = 16;
        state->counter = 0;
        ApplyTransitionNodeOperation(state->node, 3, 0, 0);
        {
            struct BattleTransitionNode *node = state->node;
            node->flags &= ~5;
            state->original_y = node->y;
            node->y += 80;
        }
        TransitionObjectFields(state->node->object, 1, 0, 0, 0, 0);
        PlaySoundOnOwnPlayer(200);
        state->selector = 3;
        break;
    case 3:
        {
            s32 shadow_complete = 0;
            struct BattleTransitionNode *node;
            s32 difference, step;
            s32 rounded;
            state->counter++;
            if ((s16)state->counter > 1) {
                state->counter = 0;
                if (gDisplayRegisters.level <= 15) {
                    u32 level = gDisplayRegisters.level + 1;
                    gDisplayRegisters.level = level;
                } else if (gDisplayRegisters.fade != 0) {
                    u32 fade = gDisplayRegisters.fade - 1;
                    gDisplayRegisters.fade = fade;
                } else {
                    TransitionObjectFields(state->node->object, 0, 0, 0, 0, 0);
                    gDisplayRegisters.enable = 0;
                    shadow_complete = 1;
                }
            }
            {
                s32 target_y = state->original_y;
                struct BattleTransitionNode *working_node;
                working_node = state->node;
                difference = target_y - working_node->y;
                rounded = difference;
                node = working_node;
            }
            if (difference < 0)
                rounded = difference + 7;
            step = rounded >> 3;
            if (step == 0 && difference != 0) {
                s32 magnitude = difference;
                if (magnitude < 0)
                    magnitude = -magnitude;
                step = DivideTransitionSigned(difference, magnitude);
            }
            node->y += step;
            {
                s32 magnitude = step;
                if (magnitude < 0)
                    magnitude = -magnitude;
                if (magnitude <= 0 && (state->flags & 1) == 0) {
                    ApplyTransitionNodeOperation(state->node, 4, 0, 0);
                    state->flags |= 1;
                }
            }
            if (step == 0 && shadow_complete != 0) {
                state->selector = 4;
                state->counter = 0;
            }
        }
        break;
    case 4:
        state->counter++;
        if ((s16)state->counter > 7) {
            struct BattleTransitionNode *node;
            state->counter = 0;
            state->node->direction++;
            node = state->node;
            if (node->direction > 3) {
                node->direction = 0;
                {
                    struct BattleTransitionNode *call_node = state->node;
                    ApplyTransitionNodeOperation(call_node, 8, call_node->direction, 0);
                }
                state->selector = 5;
            } else {
                ApplyTransitionNodeOperation(node, 9, node->direction, 0);
            }
        }
        break;
    case 5:
        state->counter++;
        if ((s16)state->counter > 3) {
            PlaySoundOnOwnPlayer(135);
            SetTransitionNodeDuration(state->node, 60, 0);
            state->selector = 8;
            state->continuation[state->depth++] = 8;
            state->selector = 9;
            state->continuation[state->depth++] = 9;
            state->selector = 6;
        }
        break;
    case 6:
        state->effect = CreateTransitionEffect(state->content);
        state->selector = 7;
        break;
    case 7:
        if (PollTransitionEffect(state->effect) != 0)
            break;
        DestroyTransitionEffect(state->effect);
        goto pop_continuation;
    case 8:
        goto complete;
    case 9:
        ApplyTransitionNodeOperation(state->node, 0, state->node->direction, 0);
        {
            struct BattleTransitionNode *node = state->node;
            u8 *unit = node->unit;
            u32 direction = (u8)node->direction;
            unit[248] = (u8)direction;
        }
    pop_continuation:
        state->selector = state->continuation[--state->depth];
        break;
    }
    goto pending;
complete:
    return 0;
pending:
    return 1;
}
