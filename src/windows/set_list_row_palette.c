/* 0x08017AF4 SetListRowPalette */
#include "ffta/unsigned_types.h"
typedef signed char s8;
extern void ColorListRow(u8 *, int, u32, u32);

void SetListRowPalette(u8 *object, u32 input_row, u32 input_value)
{
    u8 row = input_row;
    u8 value = input_value;
    if (!(*(u16 *)(object + 16) & 1))
        ColorListRow(object, (s8)row, value, object[21]);
}
