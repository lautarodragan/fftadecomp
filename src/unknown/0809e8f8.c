#include "abi/upstream/shubshub/control_flags.h"
#define SHADOW g_control_flags_03000940

struct BattleNode {
    u8 prefix[31];
    s8 direction;
    u8 unused32[16];
    u32 flags;
    u8 unused52[32];
    void *transition_resource;
};
struct SecondaryRecord { struct BattleNode *node; u16 phase; };
/* Full-byte fields retain the observed read-before-store shadow accesses. */
extern void (*const gTransitionCallback)(void *,u32,u32,u32,u32,u32);
extern void RefreshNodeBoundary(struct BattleNode *);
extern void PlayTransitionSound(u16);
extern void ApplyNodeOperation(struct BattleNode *,u16,s32,u16);

u32 CoreRegion30_0009E8F8(struct SecondaryRecord *record)
{
    switch (record->phase) {
    case 0:
        SHADOW.bldcnt_lo=64;
        SHADOW.bldcnt_hi=63;
        SHADOW.bldalpha_lo=16;
        SHADOW.bldalpha_hi=0;
        gTransitionCallback(record->node->transition_resource,1,0,0,0,0);
        record->phase=1;
        break;
    case 1:
        if (SHADOW.bldalpha_hi>15)
            record->phase=2;
        else
            SHADOW.bldalpha_hi++;
        break;
    case 2:
        if (SHADOW.bldalpha_lo!=0) {
            SHADOW.bldalpha_lo--;
        } else {
            record->node->flags&=~0x820;
            record->node->flags|=8;
            RefreshNodeBoundary(record->node);
            PlayTransitionSound(144);
            ApplyNodeOperation(record->node,0,record->node->direction,0);
            record->phase=3;
        }
        break;
    case 3:
        if (SHADOW.bldalpha_lo<=15)
            SHADOW.bldalpha_lo++;
        else
            record->phase=4;
        break;
    case 4:
        if (SHADOW.bldalpha_hi!=0) {
            SHADOW.bldalpha_hi--;
        } else {
            SHADOW.bldcnt_lo=0;
            SHADOW.bldcnt_hi=0;
            SHADOW.bldalpha_lo=16;
            SHADOW.bldalpha_hi=0;
            gTransitionCallback(record->node->transition_resource,0,0,0,0,0);
            record->phase=5;
        }
        break;
    case 5:
        return 0;
    }
    return 1;
}
