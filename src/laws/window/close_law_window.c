/* 0x0802F4F4 CloseLawWindow */
#include "laws/functions.h"
#include "laws/law_window.h"

struct DisplayShadowBytes {
    u16 control;
    u8 unknown_02[56];
    volatile u8 field_58;
    volatile u8 field_59;
    u8 unknown_3c[2];
    volatile u8 field_62;
    volatile u8 field_63;
    u8 unknown_40[2];
    volatile u8 field_66;
    u8 unknown_43;
    volatile u8 field_68;
};

extern struct DisplayShadowBytes gDisplayRegisters;
extern void Call_08022854(void *allocation);

void CloseLawWindow(void)
{
    if (gLawWindow) {
        Call_08022854(gLawWindow->allocation);
        gLawWindow = 0;
        gDisplayRegisters.field_68 = 0;
        gDisplayRegisters.field_66 = 0;
        gDisplayRegisters.field_63 = 0;
        gDisplayRegisters.field_59 = gDisplayRegisters.field_63;
        gDisplayRegisters.field_62 = 0;
        gDisplayRegisters.field_58 = gDisplayRegisters.field_62;
        gDisplayRegisters.control &= 0xdfff;
    }
}
