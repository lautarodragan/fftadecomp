#include "ffta/types.h"
#include "text.h"

/* Letters and digits are two bytes, 0x80 and a glyph number; control codes are
 * '@' and a letter. Both were read from the game's own opening dialogue. */
u32 WriteAsciiText(u8 *destination, const char *text)
{
    u8 *output = destination;

    for (; *text; text++) {
        u32 character = (u8)*text;
        u32 glyph = 0;
        u32 control = 0;

        if (character >= 'A' && character <= 'Z')
            glyph = 0xB0 + character - 'A';
        else if (character >= 'a' && character <= 'z')
            glyph = 0xCA + character - 'a';
        else if (character == '.')
            glyph = 0xE4;
        else if (character == '?')
            glyph = 0xEA;
        else if (character == '!')
            glyph = 0xEB;
        else if (character == ',')
            glyph = 0xEC;
        else if (character == '\'')
            glyph = 0xF4;
        else if (character == '\n')
            control = 'n';
        else if (character == '\f')
            control = 'p';         /* wait for a button ... */
        else
            control = 's';         /* space */

        *output++ = glyph ? 0x80 : '@';
        *output++ = glyph ? glyph : control;
        if (control == 'p') {
            *output++ = '@';
            *output++ = 'c';       /* ... and clear the page */
        }
    }
    return output - destination;
}
