#include "battle/interfaces/08025fdc_bindings.h"

struct OptionEntry {
    u16 item;
    u8 kind;
    u8 unknown_3[5];
};

u8 Source52_00025FDC(u8 mode)
{
    u8 first;
    u8 last;
    struct OptionEntry *table = 0;
    int special = 0;
    int index;

    switch (mode) {
    case 6:
        table = (struct OptionEntry *)GetOptions(gContext->unit,1,&first,&last);
        special = gContext->unit[53];
        break;
    case 7:
        table = (struct OptionEntry *)GetOptions(gContext->unit,2,&first,&last);
        special = gContext->unit[54];
        break;
    }
    if (FindRecord(GetContentContext(),gContext->unit)) {
        for (index = first; index <= last; index++) {
            u8 *entry = (u8 *)&table[index] + 4;
            if ((((u8 *)&table[index])[6] == 1 || entry[2] == 4) && CheckOption(gContext->unit,index) && ReadOptionProperty(*(u16 *)entry,21)) return 1;
        }
    } else {
        if (special == 1) return 1;
        for (index = first; index <= last; index++) {
            u8 *entry = (u8 *)&table[index];
            if ((entry[6] == 1 || entry[6] == 4) && CheckOption(gContext->unit,index)) return 1;
        }
    }
    return 0;
}
