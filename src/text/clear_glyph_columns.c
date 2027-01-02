/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08013858.c
 * Original SHA-256: 49ad99acda2c5a834c048f67d6e1b5323cc9698d0c8f880adfe9d7e8df927c8a
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x08013858 ClearGlyphColumns */
#include "text/text.h"

extern void ClearGlyphColumn(TextPen *pen, u32 column);

/* count 0: the columns 0 to 5. */
void ClearGlyphColumns(TextPen *pen, s32 first, s32 count)
{
    s32 column;

    if (count == 0) {
        for (column = 0; column < 6; column++)
            ClearGlyphColumn(pen, column);
    } else {
        for (column = first; column < first + count; column++)
            ClearGlyphColumn(pen, column);
    }
}
