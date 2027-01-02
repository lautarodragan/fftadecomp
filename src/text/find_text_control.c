/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08014F10.c
 * Original SHA-256: 8e8304ee4612a6e6a9f4a7e838d49b57c8790abb857f33353218733055fd1a23
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x08014F10 FindTextControl */
#include "text/text.h"

/* 0: there is none on this page. */
u8 * FindTextControl(u8 *text, u8 code)
{
    u8 *cursor = text;
    int string_index;

    while (*cursor != 0) {
        if (*cursor != TEXT_CODE) {
            cursor += 2;
            continue;
        }
        if (cursor[1] == code) {
            return cursor;
        }
        switch (cursor[1]) {
        case TEXT_SOUND:
        case TEXT_VARIABLE:
        case TEXT_MOVE_LEFT:
        case TEXT_MOVE_RIGHT:
        case TEXT_ICON:
        case TEXT_COLOR:
        case TEXT_CHARACTER_NAME:
        case TEXT_PAUSE:
            cursor += 3;
            break;
        case TEXT_FORMAT_F:
            cursor += 4;
            break;
        case TEXT_CHOICE:
            for (string_index = 0; string_index < 2; string_index++) {
                while (*cursor++ != 0)
                    continue;
            }
            break;
        case TEXT_WAIT_LAST:
        case TEXT_UNUSED_B:
        case TEXT_AUTO:
        case TEXT_NEW_LINE:
        case TEXT_WAIT:
        case TEXT_SPACE:
        case TEXT_SLOW:
        case TEXT_WAIT_FOR_CALLER:
        case TEXT_FAST:
            cursor += 2;
            break;
        case TEXT_CLEAR:
            return 0;
        }
    }
    return 0;
}
