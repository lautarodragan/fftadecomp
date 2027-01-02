/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08018DAC.c
 * Original SHA-256: 4bc9871a0e253ff59adab5c8eba20e4c2010570378b04fbc5151774f383f2c25
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x08018DAC WriteItemArgumentName */
#include "text/text_variables.h"

extern s32 GetItemProperty(u16 item, u8 property) __asm__("func_080CA7A4");

enum { ITEM_PROPERTY_NAME = 0, LAST_ITEM = 0x178, FIRST_CARD_NAME = 0x7B };

/* Law cards follow the items: LAST_ITEM + 1 is law 1. */
u32 WriteItemArgumentName(u8 *output)
{
    u16 name;

    if (gTextContext.number_0e <= LAST_ITEM)
        name = GetItemProperty(gTextContext.number_0e, ITEM_PROPERTY_NAME);
    else
        name = gTextContext.number_0e + FIRST_CARD_NAME;
    CopyText(output, gNames[name]);
    return 0;
}
