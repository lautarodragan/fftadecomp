/* 0x0801784C StepList */
#include "ffta/unsigned_types.h"
typedef signed short s16;
typedef signed int s32;
typedef struct NativeWindowScrollPrefix {
    u8 opaque00[26];
    u16 row_offset;
} NativeWindowScrollPrefix;
extern u32 CanScrollList(NativeWindowScrollPrefix *,u32);
s32 StepList(NativeWindowScrollPrefix *,u32);
s32 StepList(NativeWindowScrollPrefix *window, u32 input_mask)
{
    u16 mask = input_mask;
    if (!(u8)CanScrollList(window, mask))
        return -1;
    if (mask == 128)
        window->row_offset++;
    else
        window->row_offset--;
    return (s16)(window->row_offset * 2);
}
