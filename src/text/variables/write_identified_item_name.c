/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08018D80.c
 * Original SHA-256: ae3ca89a0479cbb5a0d5129f0f2fbe28ae10e8e3a21015914e3040a5a9ea10f2
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x08018D80 WriteIdentifiedItemName */
#include "text/text_variables.h"

extern s32 GetItemProperty(u16 item, u8 property) __asm__("func_080CA7A4");

enum { ITEM_PROPERTY_NAME = 0 };

u32 WriteIdentifiedItemName(u8 *output)
{
    CopyText(output, gNames[GetItemProperty(gTextContext.number_0c, ITEM_PROPERTY_NAME)]);
    return 0;
}
