/* 0x08017FB0 SetListCursorRow */
#include "ffta/unsigned_types.h"
void SetListCursorRow(u8 *object, u32 input_row)
{
    u32 row = (u8)input_row;
    object[17] = row;
    *(u16 *)(object + 14) = row << 4;
}
