/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/080137C0.c
 * Original SHA-256: 75f818a999736cb108c567fa3be38d7728b0bcd02db84bc6c985c59a65b3b04c
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x080137C0 SetTextPenColor */
#include "text/text.h"

extern u16 gPaletteBuffer[];
extern u16 gTextColorRegister __asm__("data_0500018C");
extern u16 GetTextColor(u8 color);

enum { TEXT_COLOR_PALETTE_ENTRY = 0xC6 };

/* All four colours use the same entry of the palette: the last one wins on the whole
 * screen. */
void SetTextPenColor(TextPen *pen, u8 color)
{
    if (color) {
        pen->color = 3;
        if (color <= 4) {
            u16 value = GetTextColor(color);

            gPaletteBuffer[TEXT_COLOR_PALETTE_ENTRY] = value;
            gTextColorRegister = value;
        }
    } else {
        pen->color = 0;
    }
}
