/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08014B84.c
 * Original SHA-256: cc4e54f6fdde1421bfcb9935db9ab8ac3cc3e651affab70757e65c1278e7101a
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x08014B84 FindTextPage */
#include "text/text.h"

/* page 0 is the text itself. 0: there is no such page. */
u8 * FindTextPage(u8 *text, u8 index)
{
    u8 *p = text;
    u8 count = 0;

    if (index == 0)
        return text;
    while (*p) {
        if (*p != TEXT_CODE) {
            p += 2;
            continue;
        }
        switch (p[1]) {
        case TEXT_WAIT_LAST:
        case TEXT_UNUSED_B:
        case TEXT_AUTO:
        case TEXT_NEW_LINE:
        case TEXT_WAIT:
        case TEXT_SPACE:
        case TEXT_SLOW:
        case TEXT_WAIT_FOR_CALLER:
        case TEXT_FAST:
        case TEXT_ALIGN_RIGHT:
            p += 2;
            break;
        case TEXT_CLEAR:
            p += 2;
            count++;
            if (count == index)
                return p;
            break;
        case TEXT_SOUND:
        case TEXT_VARIABLE:
        case TEXT_MOVE_LEFT:
        case TEXT_MOVE_RIGHT:
        case TEXT_ICON:
        case TEXT_COLOR:
        case TEXT_CHARACTER_NAME:
        case TEXT_PAUSE:
            p += 3;
            break;
        case TEXT_FORMAT_F:
            p += 4;
            break;
        }
    }
    return 0;
}
