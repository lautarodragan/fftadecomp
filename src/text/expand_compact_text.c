/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: b787571731c1d91846a29da77a5dae50e217db45
 * Original file: src/08013F20.c
 * Original SHA-256: 668f0d81d4c0178329865b85e5581f55def8fba4f348a2330655c8816f72b2a2
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
/* 0x08013F20 ExpandCompactText */
#include "text/text.h"

extern u8 IsMissionTextVariable(u8);
extern u16 ExpandMissionTextVariable(u8);
extern u8 GetCompactTextControl(u8);
extern void (*gCopyBytes)(void *, const void *, u32);
extern const u8 gMissionVariableText[];

/* Ends with 0xFF. Bytes below 0x80 are glyphs of the first page, the others codes: see
 * GetCompactTextControl. */
u16 ExpandCompactText(u8 *destination, const u8 *source)
{
    u16 length = 0;

    while (*source != 0xFF) {
        if ((s8)*source < 0) {
            *destination++ = TEXT_CODE;
            switch (*source) {
            case 0x88:
            case 0x89:
            case 0x8A:
            case 0x8B:
            case 0x8C:
            case 0x8D:
            case 0x8E:
            case 0x8F:
            case 0x90:
            case 0x91:
            case 0x95:
                *destination++ = GetCompactTextControl(*source++);
                length += 2;
                break;
            case 0x80:
                if (IsMissionTextVariable(source[1])) {
                    u16 count = ExpandMissionTextVariable(source[1]);

                    destination--;
                    if (count != 0)
                        gCopyBytes(destination, gMissionVariableText, count);
                    destination += count;
                    source += 2;
                    length += count;
                    break;
                }
            case 0x81:
            case 0x82:
            case 0x86:
            case 0x87:
            case 0x93:
            case 0x94:
            case 0x96:
                *destination++ = GetCompactTextControl(*source++);
                *destination++ = *source++;
                length += 3;
                break;
            case 0x83:
                *destination++ = GetCompactTextControl(*source++);
                *destination++ = 'L';
                *destination++ = *source++;
                length += 4;
                break;
            case 0x84:
                *destination++ = GetCompactTextControl(*source++);
                *destination++ = 'R';
                *destination++ = *source++;
                length += 4;
                break;
            }
        } else {
            *destination++ = TEXT_GLYPH_FLAG;
            *destination++ = *source++;
            length += 2;
        }
    }
    *destination = 0;
    return ++length;
}
