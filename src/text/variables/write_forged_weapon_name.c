#include "text/selection_formatters.h"
/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/080199EC.c
 * Original SHA-256: 1148b1d7c3f0f929c4309ea7b88a378adce6d2b1089368296867cc3d202cfa37
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "ffta/types.h"

typedef struct {
    const u8 *current;
} TextItemRecordSelectionView;

extern TextItemRecordSelectionView gTextContext;
extern const u8 *const ContentTextPointers[] __asm__("g_table_085567F0");

extern u32 DecodeItemByteNarrowArgument(u8 code) __asm__("func_080CB4A4");
extern const u8 *LookupOffset123ContentTextWideIndex(u32 identifier) __asm__("func_080CB524");
extern u16 CopyText(u8 *destination, const u8 *text);
extern u32 MeasureTextWidth(const u8 *text);
extern void WriteTextSpace(u8 *destination, s8 width);

/* Retain this caller U32 metric return and ignored void prefix view. */
enum { MISSING_ITEM_TEXT_INDEX = 75, ITEM_TEXT_FIELD_WIDTH = 88 };

/* Complete target: 0x080199EC..0x08019A50, 100 bytes. */

u32 WriteForgedWeaponName(u8 *destination, u8 field)
{
    const u8 *record = gTextContext.current;
    u8 *cursor = destination;
    u16 identifier = DecodeItemByteNarrowArgument(*(record + field - 0x34));
    const u8 *text;

    if (identifier == 0) {
        text = ContentTextPointers[MISSING_ITEM_TEXT_INDEX];
    } else {
        text = LookupOffset123ContentTextWideIndex(identifier);
    }
    cursor += CopyText(cursor, text);
    WriteTextSpace(cursor, (s8)(ITEM_TEXT_FIELD_WIDTH - MeasureTextWidth(text)));
    return 0;
}
