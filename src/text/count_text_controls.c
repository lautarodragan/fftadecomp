/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08014D44.c
 * Original SHA-256: bda7c7eb571e510cf74517fcfd27aa8c2992183154693f12ad6dc1fb47303056
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x08014D44 CountTextControls */
#include "text/text.h"

u16 CountTextControls(const u8 *input, u8 code)
{
    const u8 *text = input;
    u16 count = 0;
    while (*text) {
        if (*text != TEXT_CODE) {
            text += 2;
        } else {
            if (text[1] == code)
                count++;
            switch (text[1]) {
            case TEXT_WAIT_LAST:
            case TEXT_UNUSED_B:
            case TEXT_CLEAR:
            case TEXT_AUTO:
            case TEXT_NEW_LINE:
            case TEXT_WAIT:
            case TEXT_SPACE:
            case TEXT_SLOW:
            case TEXT_WAIT_FOR_CALLER:
            case TEXT_FAST:
            case TEXT_ALIGN_RIGHT:
                text += 2;
                break;
            case TEXT_SOUND:
            case TEXT_VARIABLE:
            case TEXT_MOVE_LEFT:
            case TEXT_MOVE_RIGHT:
            case TEXT_ICON:
            case TEXT_COLOR:
            case TEXT_CHARACTER_NAME:
            case TEXT_PAUSE:
                text += 3;
                break;
            case TEXT_FORMAT_F:
                text += 4;
                break;
            case TEXT_CHOICE:
                {
                int i;
                for (i = 0; i < 2; i++)
                    while (*text++);
            }
                break;
            }
        }
    }
    return count;
}
