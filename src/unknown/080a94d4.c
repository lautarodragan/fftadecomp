#define ADDRESS_0200F3B8 0x0200f3b8
#define ADDRESS_0200FFC8 0x0200ffc8
#define ADDRESS_0839454C 0x0839454c

#include "ffta/types.h"
struct BattlePositionRecord {
    u8 field_000;
    s8 field_001;
    s8 field_002;
    u8 unknown_003;
    u16 current_x;
    u16 current_y;
    u16 target_x;
    u16 target_y;
    u16 previous_target_x;
    u16 previous_target_y;
    u8 flags;
};
extern void AdvanceBattlePositionRecord(struct BattlePositionRecord *, s32, s32);
extern void AppendTransformedSpritesToOamBank48(const u8 *, u32, u32, u32,
                                               u32, u32, u32, u32,
                                               u32, u32, u32);


void AdvanceAndDrawBattlePositionRecord(void) __asm__("Source52_000A94D4");
void AdvanceAndDrawBattlePositionRecord(void)
{
    struct BattlePositionRecord *record =
        (struct BattlePositionRecord *)ADDRESS_0200FFC8;
    const s8 *coordinate_source;
    s32 source_x;
    s32 source_y;
    coordinate_source = (const s8 *)ADDRESS_0200F3B8;
    source_x = coordinate_source[0];
    source_y = coordinate_source[4];
    AdvanceBattlePositionRecord(record, source_x, source_y);
    /* The real advance can change flags and coordinates; read them afterward. */
    if ((record->flags & 1) != 0) {
        u32 priority_offset = record->unknown_003;
        const u8 *sprite_list = (const u8 *)ADDRESS_0839454C;
        AppendTransformedSpritesToOamBank48(sprite_list,
                                            (s16)record->current_x,
                                            (s16)record->current_y,
                                            0, 0, 0, 0, 0, 0,
                                            priority_offset, 0);
    }
}
