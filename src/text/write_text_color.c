/* Imported shubshub/fftadecomp f6df61ff17768901c47265fab4b261ca541e802c src/08018C94.c; original notices retained; no additional license grant. */
/* 0x08018C94 WriteTextColor */
#include "text/text.h"

/* Only 3 and 0. */
u16 WriteTextColor(u8 *destination, u8 color)
{
    destination[0] = TEXT_CODE;
    destination[1] = TEXT_COLOR;
    if (color == 3)
        destination[2] = 3;
    else
        destination[2] = 0;
    return 3;
}
