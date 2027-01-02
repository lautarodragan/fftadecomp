#include "ffta/unsigned_types.h"
typedef signed int s32;

struct JobUnit {
    u8 unknown_00[4];
    u8 present;
    u8 unknown_05[259];
};
struct JobGame {
    u8 unknown_00[0x80];
    struct JobUnit units[24];
};
struct JobMenu {
    u8 unknown_000[0xBCC];
    u8 properties[24];
};
extern struct JobGame UnitPool;
extern struct JobMenu *JobMenuOwner;
extern u8 data_02003CB0[];
extern const u8 PortraitVariantRows[][2];
extern const u8 PortraitResource[];
extern u32 ReadUnitRecordPropertyAndSlot(const void *, u8 *);
extern void DecodePortraitResource(const void *, void *, u32, u32);
extern void CopyPortraitCpuSet(const void *, void *, u32);

/* Redraws the portrait of one unit, or of all 24 when the argument is 255. */
void CoreScene34_00087B30(u8 selector)
{
    u8 *workspace = data_02003CB0;

    if (selector == 255) {
        u8 property_slot;
        s32 i;

        for (i = 0; i <= 23; i++) {
            u8 *tiles;

            if (i <= 7)
                tiles = (u8 *)(0x06011000 + i * 640);
            else
                tiles = (u8 *)(0x06015300 + (i - 8) * 640);
            if (UnitPool.units[i].present) {
                u32 row = ReadUnitRecordPropertyAndSlot(&UnitPool.units[i], &property_slot);

                JobMenuOwner->properties[i] = property_slot;
                DecodePortraitResource(PortraitResource, workspace, PortraitVariantRows[row][0], 1);
                CopyPortraitCpuSet(workspace, tiles, 320);
            }
        }
    } else {
        u8 property_slot;
        u8 *tiles;

        if (selector <= 7)
            tiles = (u8 *)(0x06011000 + selector * 640);
        else
            tiles = (u8 *)(0x06015300 + (selector - 8) * 640);
        if (UnitPool.units[selector].present) {
            u32 row = ReadUnitRecordPropertyAndSlot(&UnitPool.units[selector], &property_slot);
            u8 variant = PortraitVariantRows[row][0];

            DecodePortraitResource(PortraitResource, workspace, variant, 1);
            CopyPortraitCpuSet(workspace, tiles, 320);
        }
    }
}
