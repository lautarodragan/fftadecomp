/* Complete original 080C4E78..080C50EC,628B. ASM-derived C baseline.
 * ABI/layout comparison: neighboring matched080C4B20 source, upstream
 * shubshub/fftadecomp ece7856b4816550174d46a7e6e9b246a5a70a54c.
 * Currentbody is reconstructed from thisoriginalASM, not thatneighbor'sbody.
 */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
struct PositionChoiceUnit {
    u8 unknown00[246];
    u8 x,y,direction;
};
struct PositionChoiceActor {
    struct PositionChoiceUnit *unit;
    u8 unknown04[124];
    void *scene;
};
struct DistantPositionChoice {
    struct PositionChoiceActor *actor;
    u8 unknown04[20];
    u8 x,y,direction,flags;
};
struct PositionCandidate {
    u8 x,y;
    u8 unused02[2];
};
typedef char PointStride[sizeof(struct PositionCandidate)==4?1:-1];
extern s32 CollectBattleUnitRecordAddresses(void *,struct PositionChoiceActor **) __asm__("CollectBattleActors");
extern s32 UnitFlagHalfwordHasBit12(const struct PositionChoiceUnit *) __asm__("HasUnitStatus12");
extern void *AllocateGlobalPoolBytes(u32) __asm__("AllocateGridCandidates");
extern void ReleaseGlobalPoolAllocation(void *) __asm__("ReleaseGridCandidates");
extern u32 ReadMovementValue(const struct PositionChoiceUnit *);
extern u16 NextRandom15(void);
extern s32 CanActorStopAtBattleTile(struct PositionChoiceActor *,s32,s32) __asm__("IsGridPositionAvailable");
extern s32 ChooseBattleDisplacementDirection(s8,s8) __asm__("ClassifyFacing");
/* Mode 5 of AdvanceBattleChoiceMode. Bit12 retains its physical meaning;
 * the original center denominator is total actor_count minus one. */
enum {
    BATTLE_POSITION_GRID_MAX = 15,
    BATTLE_CLUSTER_CLEARANCE = 3
};
s32 ChooseBattlePositionAwayFromUnitCluster(struct DistantPositionChoice *)
    __asm__("CoreRegion30_000C4E78");
s32 ChooseBattlePositionAwayFromUnitCluster(struct DistantPositionChoice *choice)
{
    struct PositionChoiceActor *actor_records[13];
    s16 x,y,cluster_center_x,cluster_center_y,center_distance,search_radius,best_center_distance;
    s32 i,actor_count,candidate_count;
    struct PositionCandidate *candidates;

    actor_count=CollectBattleUnitRecordAddresses(choice->actor->scene,actor_records);
    x=0;
    y=0;
    for(i=0;i<actor_count;i++) {
        if((u8)UnitFlagHalfwordHasBit12(actor_records[i]->unit)) {
            choice->x=actor_records[i]->unit->x;
            choice->y=actor_records[i]->unit->y;
            choice->direction=actor_records[i]->unit->direction;
        } else {
            x+=actor_records[i]->unit->x;
            y+=actor_records[i]->unit->y;
        }
    }
    if(actor_count>1) {
        candidate_count=0;
        candidates=AllocateGlobalPoolBytes(1024);
        cluster_center_x=x/(actor_count-1);
        cluster_center_y=y/(actor_count-1);
        search_radius=ReadMovementValue(choice->actor->unit)/10;
        search_radius-=(s16)NextRandom15()%((s16)(search_radius/3)+1);
        best_center_distance=0;
        for(y=0;y<=BATTLE_POSITION_GRID_MAX;y++) {
            for(x=0;x<=BATTLE_POSITION_GRID_MAX;x++) {
                if(!CanActorStopAtBattleTile(choice->actor,(s8)x,(s8)y)) continue;
                center_distance=__builtin_abs(x-cluster_center_x)+__builtin_abs(y-cluster_center_y);
                if(center_distance<=search_radius && center_distance>=best_center_distance) {
                    s32 rejected=0;

                    for(i=0;i<actor_count;i++) {
                        if(!(u8)UnitFlagHalfwordHasBit12(actor_records[i]->unit)
                           && __builtin_abs(actor_records[i]->unit->x-x)
                             +__builtin_abs(actor_records[i]->unit->y-y)<=BATTLE_CLUSTER_CLEARANCE) {
                            rejected=1;
                            break;
                        }
                    }
                    if(!rejected) {
                        if(center_distance>best_center_distance)
                            candidate_count=0;
                        candidates[candidate_count].x=x;
                        candidates[candidate_count].y=y;
                        best_center_distance=center_distance;
                        candidate_count++;
                    }
                }
            }
        }
        if(candidate_count) {
            s16 selected=(s16)NextRandom15()%candidate_count;

            choice->x=candidates[selected].x;
            choice->y=candidates[selected].y;
            choice->direction=ChooseBattleDisplacementDirection(cluster_center_x-choice->x,
                                                                cluster_center_y-choice->y);
            choice->flags|=2;
        }
        ReleaseGlobalPoolAllocation(candidates);
    }
    return 0;
}
