#include "jobs/interfaces/080bb5c4_bindings.h"

static inline struct WeightedEntry *FindOrAppend(struct WeightedList *list,struct Record *record)
{
    struct Record *sought=record;
    struct WeightedEntry *entry;
    int index=0;
    int count=list->count;

    if (index<count) {
        int bound=count;

        entry=list->entries;
        do {
            if (entry->record==sought) goto found;
            ++entry;
            ++index;
        } while (index<bound);
    }
    entry=0;
found:
    if (!entry) entry=&list->entries[list->count++];
    return entry;
}

static inline int RelationWeight(struct Header *header,struct Relation *relation)
{
    int weight;

    if (!header->record || header->record==relation->record || !(u8)GetRelationFlag(relation,3))
        weight=0;
    else if (header->operation==184)
        return 10;
    else
        weight=1;
    return weight;
}

static inline int BestRelationWeight(void *frame)
{
    int best=0;
    int relations=GetRelationCount(frame);
    struct Header *header=GetFrameHeader(frame);
    int relation;

    for (relation=0;relation<relations;++relation) {
        int weight=RelationWeight(header,GetFrameRelation(frame,relation));

        if (weight>best) best=weight;
    }
    return best;
}

void CollectJudgePointAwards(struct WeightedList *list,void *frames,u8 exclude_first,u8 mode)
{
    int frame_count,index;
    u32 weight;
    struct Record *ignored;
    void *frame;
    struct Header *header;

    if (gGame.blocked==1) return;
    ignored=0;
    if (exclude_first) {
        frame=GetFrame(frames,0);
        header=GetFrameHeader(frame);
        ignored=header->record;
    } else {
        u8 allowed;
        if (mode) allowed=ActionFollowsRecommendation(frames,0,1);
        else allowed=ActionFollowsRecommendation(frames,0,0);
        if (allowed) {
        struct WeightedEntry *entry;

        weight=1;
        frame=GetFrame(frames,0);
        header=GetFrameHeader(frame);
        entry=FindOrAppend(list,header->record);
        if (entry->record && entry->weight>=weight) weight=entry->weight;
        entry->record=header->record;
        entry->weight=weight;
    }
    }
    frame_count=GetFrameCount(frames);
    for (index=0;index<frame_count;++index) {
        frame=GetFrame(frames,index);
        header=GetFrameHeader(frame);
        if (header->record && header->record!=ignored &&
            !(u8)UnitHasExclusionFlag(header->record->unit)) {
            weight=BestRelationWeight(frame);

            if (weight) {
                struct WeightedEntry *entry=FindOrAppend(list,header->record);

                if (!entry->record || entry->weight<weight) {
                    entry->record=header->record;
                    entry->weight=weight;
                }
            }
        }
    }
    if (gGame.flags&128) list->limit=12;
}
