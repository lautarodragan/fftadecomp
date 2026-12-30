#include "ffta/unsigned_types.h"
struct UnitEquipmentView { u8 unknown[42]; u16 equipment[5]; };
extern u32 RetailCall_080cb1f4(u16);
extern u32 RetailCall_080cd50c(const struct UnitEquipmentView *);


u32 Source52_000269D8(const struct UnitEquipmentView *unit)
{
    u32 has_empty = 0;
    u8 matching_count = 0;
    int slot;
    for (slot=0;slot<5;slot++) {
        u32 byte_offset = slot * 2;
        const u8 *equipment_base;
        /* Retain each actual address working value at its native phase. */
        equipment_base = (const u8 *)unit + 42;
        equipment_base += byte_offset;
        /* Consume the actual derived slot address before loading its halfword. */
        if ((*(const u16 *)equipment_base) != 0) {
            if ((u8)RetailCall_080cb1f4(*(const u16 *)equipment_base))
                matching_count++;
        } else {
            has_empty = 1;
        }
    }
    if (has_empty && (((u8)RetailCall_080cd50c(unit) == 8 && matching_count == 1) || matching_count == 0))
        return 1;
    return 0;
}
