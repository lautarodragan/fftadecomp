/* Complete [0x080198D4, 0x080199EC): 280 bytes.  Text control-code writer
 * beside func_0801984C: codes 74-77 use selection slot 0 and 78-82 slot 1
 * of the 0x020020D0 state.  An empty slot writes the fixed string behind
 * 0x08526680; otherwise one of the record's bytes 9-12 (chosen by the code)
 * picks one of six two-byte glyph pairs from the string at
 * 0x08391850[9].  The pair's code is then measured to right-align the
 * following text (func_08018CB8).
 *
 * Both arms end with their own measurement and return; jump2 cross-jumps
 * the two copies from the ORRS on.  A glyph variable shared by both arms is
 * one global pseudo that the block-local byte loads push from r0 to r1; a
 * u16 per arm keeps the OR in the low byte's register, and `(s16)glyph`
 * gives the copied 0x7FFF mask (patterns.md, "Expression shape"). */
#include "ffta/types.h"

typedef struct {
    u8 unknown_00[4];
    u8 selection[2];
} SelectedRecordTextStateView;

typedef struct {
    u8 unknown_00[9];
    u8 values[4];
    u8 unknown_0D[3];
} TextRecordView;

extern SelectedRecordTextStateView *SelectedRecordTextState __asm__("g_state_020020D0");
extern const TextRecordView TextRecords[] __asm__("g_table_08521214");
extern const u8 *const TextPointers[] __asm__("data_08391850");
extern const u8 *const EmptySelectionText __asm__("data_08526680");
extern u16 CopyEncodedTextToBuffer(u8 *, const u8 *) __asm__("func_08018C24");
extern int ReadTextGlyphAdvance(u32 glyph) __asm__("func_08013A5C");
extern void WriteNumericPrefix(u8 *, s8) __asm__("func_08018CB8");

static inline u8 SelectRecordTextSlot(u8 code)
{
    u8 slot = 1;

    if (code <= 77)
        slot = 0;
    return slot;
}

int func_080198D4(u8 *destination_start, u8 code)
{
    u8 pair[3];
    const SelectedRecordTextStateView *state = SelectedRecordTextState;
    u8 *destination = destination_start;
    u8 slot = SelectRecordTextSlot(code);
    const u8 *selections = state->selection;
    u8 selection = selections[slot];

    if (selection == 0) {
        const u8 *text = EmptySelectionText;

        u16 glyph;

        destination += CopyEncodedTextToBuffer(destination, text);
        glyph = (text[0] << 8) | text[1];
        WriteNumericPrefix(destination, 16 - ReadTextGlyphAdvance((s16)glyph & 0x7FFF));
        return 0;
    } else {
        const TextRecordView *record = &TextRecords[selection];
        u8 value = 0;
        const u8 *glyphs;
        u16 glyph;

        switch (code) {
        case 74:
        case 79:
            value = record->values[0];
            break;
        case 76:
        case 81:
            value = record->values[1];
            break;
        case 75:
        case 80:
            value = record->values[2];
            break;
        case 77:
        case 82:
            value = record->values[3];
            break;
        }
        glyphs = TextPointers[9];
        if (value > 2) {
            if (value <= 5)
                glyphs += 2;
            else if (value <= 8)
                glyphs += 4;
            else if (value <= 11)
                glyphs += 6;
            else if (value <= 14)
                glyphs += 8;
            else
                glyphs += 10;
        }
        pair[0] = glyphs[0];
        pair[1] = glyphs[1];
        pair[2] = 0;
        destination += CopyEncodedTextToBuffer(destination, pair);
        glyph = (pair[0] << 8) | pair[1];
        WriteNumericPrefix(destination, 16 - ReadTextGlyphAdvance((s16)glyph & 0x7FFF));
        return 0;
    }
}
