/* Imported shubshub/fftadecomp f6df61ff17768901c47265fab4b261ca541e802c src/080150D4.c; original notices retained; no additional license grant. */
/* 0x080150D4 GetTextControlParameter */
#include "text/text.h"

u8 GetTextControlParameter(const u8 *text)
{
    if (text[0] == TEXT_CODE) {
        switch (text[1]) {
        case TEXT_SOUND:
        case TEXT_VARIABLE:
        case TEXT_ICON:
        case TEXT_COLOR:
        case TEXT_CHARACTER_NAME:
        case TEXT_PAUSE:
            return text[2];
        }
    }
    return 0xFF;
}
