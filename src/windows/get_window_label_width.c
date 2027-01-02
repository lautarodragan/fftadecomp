/* 0x080185B8 GetWindowLabelWidth */
#include "windows/window_label.h"

extern const WindowLabel *GetWindowLabel(u32 label);

u32 GetWindowLabelWidth(u32 label)
{
    return GetWindowLabel((u8)label)->width;
}
