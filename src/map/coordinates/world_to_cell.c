/* Byte-identical upstream C import: c9e042201cbff2afeb0108cda849e8eb036ee382.
 * Linkage aliases only; no emitted instructions or helper implementations. */
/* 0x0801C9F0 WorldToCell */
#include "map/map.h"

void WorldToCell(s16 x, s16 y, s16 z, s16 *column, s16 *height, s16 *row)
{
    *column = x >> 5;
    *height = y >> 4;
    *row = z >> 5;
}
