#include "ffta/unsigned_types.h"
typedef signed char s8;
typedef signed short s16;
struct EffectNode {
    u8 preceding00[8];
    s16 coordinate08;
    u16 coordinate0a;
    s16 coordinate0c;
    u8 unknown0e[17];
    s8 operation_tag;
    u8 unknown20[16];
    u32 flags;
};
struct RecordEffectSequence {
    struct EffectNode *node;
    u16 flags;
    s16 effect_slot;
    u8 unknown08[5];
    u8 stage;
};
struct BattleEffectRoot {
    u8 preceding00[0x26c0];
    u16 flags;
    u16 unknown26c2;
    void *pending_task;
};
extern void SequenceSpawnEffect(s16, s16, s16, s16, u32);
extern void SequenceApplyNodeOperation(struct EffectNode *, u32, s8, u16);
extern u32 SequencePollNode(struct EffectNode *);
extern void SequenceLaunchSession(void);
extern u32 SequenceSessionReady(void);
extern u32 SequenceAdvanceSession(void);
extern void *SequenceCreateTask(u16, u32, struct EffectNode *);
extern u32 SequenceTaskReady(void *);
extern void SequenceEndTask(void *);

u32 AdvanceBattleRecordEffectSequence(struct BattleEffectRoot *root,
                                     struct RecordEffectSequence *record)
{
    switch (record->stage) {
    case 0:
        SequenceSpawnEffect(record->effect_slot, record->node->coordinate08,
            (s16)(record->node->coordinate0a + 48), record->node->coordinate0c, 0);
        if (record->effect_slot < 0) {
            record->stage = 5;
            return 0;
        }
        SequenceApplyNodeOperation(record->node, 5, record->node->operation_tag, 0);
        record->stage = 1;
        break;
    case 1:
        if (SequencePollNode(record->node) == 0)
            break;
        if (!(record->flags & 0x1000)) {
            record->stage = 5;
            return 0;
        }
        if (root->flags & 8) {
            record->stage = 3;
        } else {
            SequenceLaunchSession();
            root->flags |= 8;
            record->stage = 2;
        }
        break;
    case 2:
        if ((u8)SequenceSessionReady() == 0)
            break;
        if ((u8)SequenceAdvanceSession() == 0)
            break;
        record->stage = 3;
        break;
    case 3:
        root->pending_task = SequenceCreateTask(348, 0, record->node);
        record->stage = 4;
        break;
    case 4:
        if (root->pending_task != 0) {
            if ((u8)SequenceTaskReady(root->pending_task) == 0)
                break;
            SequenceEndTask(root->pending_task);
            root->pending_task = 0;
        }
        record->node->flags |= 16;
        record->stage = 5;
        break;
    case 5:
        return 0;
    }
    return 1;
}
