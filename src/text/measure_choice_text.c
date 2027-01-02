/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0801446C.c
 * Original SHA-256: 9285aeb83e63b7871704a5b3375f7f01a87a1d9bca930202e584c79d9e651a15
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x0801446C MeasureChoiceText */
#include "text/text.h"

extern u16 RoundUpToMultiple(u16 value, u16 multiple);

/* text: see DrawChoiceText. Returns its length. */
u16 MeasureChoiceText(const u8 *text, u16 *width)
{
    u8 layout = text[2] & 0xF0;
    const u8 *cursor = text + 3;
    u16 first = MeasureTextWidth(cursor);
    u16 second;

    while (*cursor++ != 0)
        ;
    second = MeasureTextWidth(cursor);
    while (*cursor++ != 0)
        ;
    if (layout == 0x10) {
        first = RoundUpToMultiple(first, 8);
        second = RoundUpToMultiple(second, 8);
        if (width != 0)
            *width += first + second + 48;
    }
    return (u16)(cursor - text);
}
