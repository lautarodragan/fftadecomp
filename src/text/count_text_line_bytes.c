/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080149C0.c
 * Original SHA-256: 5e2caf7e48b67aea1fffb8bd4c4971f31a76827dcd1b5c5a9b447a7bec6bcdca
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x080149C0 CountTextLineBytes */
#include "text/text.h"

u16 CountTextLineBytes(const u8 *input)
{
    const u8 *text = input;
    int done = 0;
    u16 count = 0;
    /* Unknown controls retain the original same-byte redispatch. */
    while (!done && *text) {
        if (*text != TEXT_CODE) {
            count += 2;
            text += 2;
        } else {
            switch (text[1]) {
            case TEXT_CLEAR:
            case TEXT_NEW_LINE:
                count += 2;
                done = 1;
                break;
            case TEXT_WAIT_LAST:
            case TEXT_UNUSED_B:
            case TEXT_AUTO:
            case TEXT_WAIT:
            case TEXT_SPACE:
            case TEXT_SLOW:
            case TEXT_WAIT_FOR_CALLER:
            case TEXT_FAST:
            case TEXT_ALIGN_RIGHT:
                count += 2;
                text += 2;
                break;
            case TEXT_SOUND:
            case TEXT_VARIABLE:
            case TEXT_ICON:
            case TEXT_COLOR:
            case TEXT_CHARACTER_NAME:
            case TEXT_PAUSE:
                count += 3;
                text += 3;
                break;
            case TEXT_FORMAT_F:
                count += 4;
                text += 4;
                break;
            }
        }
    }
    return count;
}
