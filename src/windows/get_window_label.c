/* 0x08018518 GetWindowLabel */
#include "windows/window_label.h"

const WindowLabel *GetWindowLabel(u32 label)
{
    return &gWindowLabels[label];
}
