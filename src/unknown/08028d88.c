#define ADDRESS_0200F3AC 0x0200f3ac
#define ADDRESS_0200F438 0x0200f438

#include "ffta/unsigned_types.h"

struct ManagedWidget {
    u8 unknown_00[16];
    u8 flags;
};
struct ManagedSelectionWorkspace {
    u8 unknown_00[6];
    u8 saved_primary_mode;
    u8 unknown_07[3];
    u8 saved_input_mode;
};
struct BattleModeRecord;
extern u32 UpdateDialog(void);
extern void RestoreManagedBattleRecordMode(struct BattleModeRecord *, u8);
extern void SetListCursorFlags(struct ManagedWidget *, u8);
extern void UpdateScrollArrowFlags(struct ManagedWidget *);
extern void WriteManagedEffectByte(u8);

u32 FinishManagedSelectionTransitionIfReady(void *state)
{
    struct ManagedWidget *primary;
    struct ManagedWidget *secondary;
    struct ManagedSelectionWorkspace **workspace;
    struct BattleModeRecord *mode_record;

    primary = (struct ManagedWidget *)((u32)state + 88);
    secondary = (struct ManagedWidget *)((u32)state + 108);
    if ((u16)UpdateDialog() == 0)
        return 0;
    /* Retail materializes the first argument before the shared cell address. */
    mode_record = (struct BattleModeRecord *)ADDRESS_0200F3AC;
    workspace = (struct ManagedSelectionWorkspace **)ADDRESS_0200F438;
    RestoreManagedBattleRecordMode(mode_record,
                                  (*workspace)->saved_input_mode);
    SetListCursorFlags(primary, (*workspace)->saved_primary_mode);
    if (secondary != 0) {
        secondary->flags &= 191;
        UpdateScrollArrowFlags(secondary);
    }
    WriteManagedEffectByte(0);
    return 1;
}
