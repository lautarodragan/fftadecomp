/* 0x0801407C ExpandText */
#include "text/text.h"

typedef void (*CopyBytes)(u8 *, const u8 *, u32);
extern CopyBytes const gCopyBytes;
extern const u8 gMissionVariableText[];
extern u8 IsMissionTextVariable(u32);
extern u32 ExpandMissionTextVariable(u32);
u16 ExpandText(u8 *, const u8 *);
/* Returns the number of bytes with the 0. */
u16 ExpandText(u8 *destination, const u8 *source)
{
    u16 written = 0;
    u32 code;
    while ((code = *source) != 0) {
        if (code == TEXT_CODE) {
            *destination = (u8)code;
            source++;
            destination++;
            switch (*source) {
            case TEXT_VARIABLE:
                if (IsMissionTextVariable(source[1])) {
                    u16 length = (u16)ExpandMissionTextVariable(source[1]);
                    destination--;
                    if (length) {
                        CopyBytes const *copy_slot = &gCopyBytes;
                        const u8 *variable_text = gMissionVariableText;
                        (*copy_slot)(destination, variable_text, length);
                    }
                    destination += length;
                    source += 2;
                    written = (u16)(written + length);
                    break;
                }
                /* A false predicate shares the original two-code command. */
            case TEXT_SOUND: case TEXT_MOVE_LEFT: case TEXT_MOVE_RIGHT: case TEXT_ICON:
            case TEXT_COLOR: case TEXT_CHARACTER_NAME: case TEXT_PAUSE:
                *destination = *source;
                source++;
                destination++;
                *destination = *source;
                source++;
                destination++;
                written = (u16)(written + 3);
                break;
            case TEXT_FORMAT_F:
                *destination = *source;
                source++;
                destination++;
                *destination = *source;
                source++;
                destination++;
                *destination = *source;
                source++;
                destination++;
                written = (u16)(written + 4);
                break;
            case TEXT_CHOICE: {
                int piece = 0;
copy_next_segment:
                    code = *source;
                    piece++;
                    while (code != 0) {
                        *destination = (u8)code;
                        source++;
                        destination++;
                        written = (u16)(written + 1);
                        code = *source;
                    }
                    *destination = *source;
                    source++;
                    destination++;
                    written = (u16)(written + 1);
                if (piece <= 1)
                    goto copy_next_segment;
                break;
            }
            case TEXT_WAIT_LAST: case TEXT_UNUSED_B: case TEXT_CLEAR: case TEXT_AUTO: case TEXT_NEW_LINE:
            case TEXT_WAIT: case TEXT_SPACE: case TEXT_SLOW: case TEXT_WAIT_FOR_CALLER: case TEXT_FAST: case TEXT_ALIGN_RIGHT:
                goto copy_one_byte;
            default:
                /* The prefix and source advance already occurred. */
                break;
            }
        } else {
            *destination = (u8)code;
            source++;
            destination++;
copy_one_byte:
            *destination = *source;
            source++;
            destination++;
            written = (u16)(written + 2);
        }
    }
    *destination = 0;
    written = (u16)(written + 1);
    return written;
}
