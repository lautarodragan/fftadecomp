#ifndef FFTA_WINDOWS_WINDOW_LABEL_H
#define FFTA_WINDOWS_WINDOW_LABEL_H

#include "ffta/types.h"

/* The words on the border of a window, which are pictures. */
typedef struct WindowLabel {
    u8 width;               /* tiles */
    u8 first_tile;          /* in the picture */
    u8 image;
    u8 unknown_03;
} WindowLabel;

extern const WindowLabel gWindowLabels[];

#endif
