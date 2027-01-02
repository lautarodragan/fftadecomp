/* Imported shubshub/fftadecomp f6df61ff17768901c47265fab4b261ca541e802c src/08019814.c; original notices retained; no additional license grant. */
/* 0x08019814 WriteUnitRecordName */
#include "text/text_variables.h"

extern const u8 *GetUnitRecordName(const void *record) __asm__("func_080CA1BC");

u32 WriteUnitRecordName(u8 *output)
{
    const void *record = gTextContext.object.record;
    const u8 *name = GetUnitRecordName(record);

    if (record == 0)
        CopyText(output, gNames[NAME_NONE]);
    else
        CopyText(output, name);
    return 0;
}
