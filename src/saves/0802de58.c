#include "saves/interfaces/0802de58_bindings.h"



struct UnitRecord *CoreContinuation_0002DE58(const struct UnitKey *input)
{
    const struct UnitKey *key=input;
    struct UnitRecord *unit;
    int ordinal;
    if (ReadSaveByte(13)==1) {
        for (ordinal=0;ordinal<2;++ordinal) {
            u32 group_offset;
            u8 *group_address;
            unit=GetContextUnit(GetBattleContext(),ordinal);
            group_offset=260;
            group_address=(u8 *)unit+group_offset;
            if (*group_address!=255) {
                u32 shifted_key=(u32)key->packed<<28;
                u32 current_group;
                current_group=*group_address;
                if (current_group==(shifted_key>>28)) return unit;
            }
        }
    }
    unit=gPrimaryUnits;
    for (ordinal=0;ordinal<24;++ordinal,++unit) {
        u32 group_offset=260;
        register u8 *group_address asm("r3");
        group_address=(u8 *)unit+group_offset;
        if (*group_address!=255) {
            register u32 status asm("r1")=unit->status;
            if (status&129) {
                u32 shifted_key=(u32)key->packed<<28;
                u32 current_group;
                current_group=*group_address;
                if (current_group==(shifted_key>>28)) return unit;
            }
        }
    }
    unit=gSecondaryUnits;
    for (ordinal=0;ordinal<12;++ordinal,++unit) {
        u32 group_offset=260;
        register u8 *group_address asm("r3");
        group_address=(u8 *)unit+group_offset;
        if (*group_address!=255) {
            register u32 status asm("r1")=unit->status;
            if (status&1) {
                u32 shifted_key=(u32)key->packed<<28;
                u32 current_group;
                current_group=*group_address;
                if (current_group==(shifted_key>>28)) return unit;
            }
        }
    }
    return 0;
}
