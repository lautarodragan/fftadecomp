#include "ffta/unsigned_types.h"
typedef void (*CopyRoutine)(void *, const void *, u32);
struct BattleTransitionSnapshot {
    u32 mode;
    u8 operation_state[1144];
    u16 saved_halfword;
    u8 saved_bytes[4];
    u16 saved_first_range[112];
    u16 saved_second_range[144];
    u8 unknown_1666[2];
    void *first_token;
    void *second_token;
    u16 transition_state;
};
extern u32 AdvanceOtherSnapshotMode(void *operation);
extern u32 AdvanceZeroSnapshotMode(void *operation);
extern void *FadePaletteByScales(u16 start, u16 count, u16 duration,
                                         u16 first, u16 second, u16 third);
extern void *FadePaletteToColors(u16 start, u16 count, u16 duration,
                                      const u16 *saved);
extern u32 IsPaletteEffectFinished(const void *token);
extern void *FreeFinishedPaletteEffect(void *token);
extern u8 gPaletteBuffer[512];
extern CopyRoutine const gCopyBytes;
extern void CallCopy(void *destination, const void *source, u32 length,
                     CopyRoutine routine);

u8 AdvanceBattleSnapshotTransition(struct BattleTransitionSnapshot *snapshot)
{
    if (snapshot->mode != 0)
        return (u8)AdvanceOtherSnapshotMode(snapshot->operation_state);
    switch (snapshot->transition_state) {
    case 0:
        snapshot->first_token = FadePaletteByScales(0, 96, 16,
                                                             217, 217, 217);
        snapshot->second_token = FadePaletteByScales(112, 144, 16,
                                                              217, 217, 217);
        snapshot->transition_state = 1;
        break;
    case 1: {
        void **first = &snapshot->first_token;
        void **second;
        if (IsPaletteEffectFinished(*first) == 0)
            break;
        second = &snapshot->second_token;
        if (IsPaletteEffectFinished(*second) == 0)
            break;
        FreeFinishedPaletteEffect(*first);
        FreeFinishedPaletteEffect(*second);
        snapshot->transition_state = 2;
        break;
    }
    case 2: {
        u8 pending;
        if (snapshot->mode == 0)
            pending = (u8)AdvanceZeroSnapshotMode(snapshot->operation_state);
        else
            pending = (u8)AdvanceOtherSnapshotMode(snapshot->operation_state);
        if (pending != 0)
            break;
        snapshot->first_token = FadePaletteToColors(0, 96, 16,
                                                         snapshot->saved_first_range);
        snapshot->second_token = FadePaletteToColors(112, 144, 16,
                                                          snapshot->saved_second_range);
        snapshot->transition_state = 3;
        break;
    }
    case 3: {
        CopyRoutine const *copy_cell;
        void **first = &snapshot->first_token;
        void **second;
        if (IsPaletteEffectFinished(*first) == 0)
            break;
        second = &snapshot->second_token;
        if (IsPaletteEffectFinished(*second) == 0)
            break;
        FreeFinishedPaletteEffect(*first);
        FreeFinishedPaletteEffect(*second);
        /* The native copy-cell address is materialized before copy arguments. */
        copy_cell = &gCopyBytes;
        CallCopy(gPaletteBuffer, snapshot->saved_first_range, 512, *copy_cell);
        snapshot->transition_state = 4;
        break;
    }
    case 4:
        return 0;
    }
    return 1;
}
