#include "saves/interfaces/0802de58_bindings.h"

struct __attribute__((packed)) UnitGroupKey { u8 group:4; u8 unknown_0_4:4; };

struct UnitRecord *CoreContinuation_0002DE58(const struct UnitKey *input)
{
    const struct UnitGroupKey *key=(const struct UnitGroupKey *)input;
    struct UnitRecord *unit;
    int ordinal;

    if (ReadSaveByte(13)==1) {
        for (ordinal=0;ordinal<2;++ordinal) {
            unit=GetContextUnit(GetBattleContext(),ordinal);
            if (unit->group!=255) {
                if (1) {
                    u32 wanted=input->packed<<28;
                    u8 group=unit->group;
                    if (group==(wanted>>28)) return unit;
                }
            }
        }
    }
    unit=gPrimaryUnits;
    for (ordinal=0;ordinal<24;++ordinal,++unit) {
            if (unit->group!=255) {
                if ((unit->status&129)) {
                    u32 wanted=input->packed<<28;
                    u8 group=unit->group;
                    if (group==(wanted>>28)) return unit;
                }
            }
    }
    unit=gSecondaryUnits;
    for (ordinal=0;ordinal<12;++ordinal,++unit) {
            if (unit->group!=255) {
                if ((unit->status&1)) {
                    u32 wanted=input->packed<<28;
                    u8 group=unit->group;
                    if (group==(wanted>>28)) return unit;
                }
            }
    }
    return 0;
}
