/* Byte-identical upstream C import: c9e042201cbff2afeb0108cda849e8eb036ee382.
 * Linkage aliases only; no emitted instructions or helper implementations.
 * Local adaptation: hex dump removed from a comment. */
/* 0x08017514 SetRectangle */
#include "windows/window.h"

void SetRectangle(Rectangle *rectangle, u8 x, u8 y, u8 width, u8 height)
{
    rectangle->x = x;
    rectangle->y = y;
    rectangle->width = width;
    rectangle->height = height;
}
