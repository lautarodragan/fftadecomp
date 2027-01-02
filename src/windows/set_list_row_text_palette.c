/* 0x08017B1C SetListRowTextPalette */
#include "ffta/unsigned_types.h"
typedef signed char s8;
extern void ColorListRow(u8 *,int,u32,u32);
void SetListRowTextPalette(u8 *,u32,u32);
void SetListRowTextPalette(u8 *window, u32 input_row, u32 input_value)
{
    u8 row = input_row;
    u8 value = input_value;
    if (!(*(u16 *)(window + 16) & 1))
        ColorListRow(window, (s8)row, value, window[18]);
}
