/* 0x08009E9C ResolveBattleResult */
/* Method-local interface declarations from the frozen build. */
#include "ffta/unsigned_types.h"

typedef struct {
    u8 before_indices[160];
    u16 default_index;
    u16 override_index;
} ContentSelectionContext;

typedef struct {
    u8 before_kind[34];
    u8 kind;
    u8 unknown_23;
    u8 ready;
    u8 trailing[3];
} ContentRecord;
typedef char RecordStride[(sizeof(ContentRecord) == 40) ? 1 : -1];
typedef char KindOffset[((u32)&(((ContentRecord *)0)->kind) == 34) ? 1 : -1];
typedef char ReadyOffset[((u32)&(((ContentRecord *)0)->ready) == 36) ? 1 : -1];

extern ContentSelectionContext gTextContext;
extern const ContentRecord gContentRecords[];
typedef struct {
    u8 before_flags[0x3c24];
    u32 flags;
} ContentState;
typedef char FlagsOffset[((u32)&(((ContentState *)0)->flags) == 0x3c24) ? 1 : -1];
extern ContentState gContentState asm("gEwramBase");
extern u32 ReadSaveByte(u32);
extern u32 CheckLeaderKnockedOut(void);
extern u32 CheckSpecialGameOver(void);
extern u32 CheckMainCharacters(void);
extern void *GetContentConsumerContext(void);
extern u32 Query_0809A7B8(void *);
extern u32 Query_0809A8C8(void *);
extern u32 Query_0809A77C(void *);
extern u32 Query_0809A848(void *);
extern u32 CanUseCurrentContent(u32);
extern void QueueStoryScene(u32);

/* Resolve content interaction outcome; unestablished type meanings stay numeric. */
u32 ResolveBattleResult(u32 fallback_arg)
{
    u32 fallback = (u8)fallback_arg;
    u32 index;
    const ContentRecord *record;

    if (gTextContext.override_index == 0)
        index = gTextContext.default_index;
    else
        index = gTextContext.override_index;
    record = &gContentRecords[index];

    if ((u8)ReadSaveByte(13) != 1) {
        if ((u8)CheckLeaderKnockedOut() != 0)
            return 1;
        if ((u8)CheckSpecialGameOver() != 0)
            return 1;
    }

    if (record->ready == 0) {
        if ((u8)Query_0809A7B8(GetContentConsumerContext()) == 0) {
            if ((u8)CanUseCurrentContent(0) != 0)
                gContentState.flags |= 4;
            QueueStoryScene(170);
            return 1;
        }
    }

    switch (record->kind) {
    case 0:
        if ((u8)Query_0809A8C8(GetContentConsumerContext()) == 0 &&
            (u8)CheckMainCharacters() != 0)
            return 1;
        break;
    case 1:
        if ((u8)Query_0809A77C(GetContentConsumerContext()) == 0) {
            if ((u8)CheckMainCharacters() != 0)
                return 1;
            return 2;
        }
        break;
    case 3:
        if ((u8)Query_0809A848(GetContentConsumerContext()) == 0) {
            if ((u8)CheckMainCharacters() != 0)
                return 1;
            return 2;
        }
        break;
    case 2:
        if ((u8)Query_0809A77C(GetContentConsumerContext()) == 0)
            return 2;
        break;
    }
    return fallback;
}
