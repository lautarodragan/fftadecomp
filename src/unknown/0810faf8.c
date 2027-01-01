#include "ffta/unsigned_types.h"
#define ADDRESS_03000940 0x03000940
#define ADDRESS_083A2DF4 0x083a2df4
typedef signed short s16;
struct TaskNode;
struct SequenceEvent {
    u16 state;
    u16 unknown02;
    void *record;
    u8 unknown08[12];
    u16 x;
    u16 y;
    u32 unknown24;
};
struct TransitionWork {
    u16 countdown;
    u16 x;
    u16 y;
    u16 unknown06;
    struct TaskNode *definition;
    void *record;
    u32 unknown16;
    struct TaskNode *timer;
};

extern void SetSequenceRecord(void *);
extern void ReadSequenceMaskIndices(u8 *, u8 *);
extern u16 GetDisplayMask(u8);
extern void SetSequenceCoordinates(s16, s16);
extern void CommitSequenceCoordinates(void);
extern u32 ReadRecordView(void *);
extern u8 *GetRecordViewData(u32);
extern void ApplySequenceRegion(u8 *);
extern struct TaskNode *CreateSequenceDefinition(const void *, struct TaskNode *);
extern struct TaskNode *PollSequenceDefinition(struct TaskNode *);
extern struct TaskNode *CreateSequenceTimer(u8, u16, struct TaskNode *);
extern struct TaskNode *PollSequenceTimer(struct TaskNode *);

/* The fixed definition and phase order belong to this authored sequence. */
#define DISPLAY_CONTROL_SHADOW (*(u16 *)ADDRESS_03000940)

u32 AdvanceAuthoredTransitionSequence(struct TaskNode *parent,
                                     struct SequenceEvent *event,
                                     struct TransitionWork *work)
{
    u8 first_index;
    u8 second_index;

    switch (event->state) {
    case 0:
        work->x = event->x;
        work->y = event->y;
        work->record = event->record;
        SetSequenceRecord(work->record);
        ReadSequenceMaskIndices(&first_index, &second_index);
        DISPLAY_CONTROL_SHADOW |= GetDisplayMask(first_index);
        DISPLAY_CONTROL_SHADOW |= GetDisplayMask(second_index);
        work->countdown = 30;
        break;
    case 256:
        --work->countdown;
        if (work->countdown != 0)
            break;
        SetSequenceCoordinates(work->x, work->y);
        CommitSequenceCoordinates();
        ApplySequenceRegion(GetRecordViewData(ReadRecordView(work->record)) + 192);
        ++event->state;
        break;
    case 257:
        work->definition = CreateSequenceDefinition((const void *)ADDRESS_083A2DF4,
                                                    parent);
        work->timer = CreateSequenceTimer(0, 30, parent);
        ++event->state;
        break;
    case 258:
        work->timer = PollSequenceTimer(work->timer);
        if (work->timer != 0)
            break;
        work->definition = PollSequenceDefinition(work->definition);
        if (work->definition != 0)
            break;
        DISPLAY_CONTROL_SHADOW &= ~GetDisplayMask(3);
        event->state = 2;
        break;
    }
    return 0;
}
