/* 0x08013A88 ClearTextTiles */
#include "text/text.h"

extern void CpuFastSet(const void *source, void *destination, u32 control);

enum { CPU_SET_FILL = 0x01000000, WORDS_PER_TILE_SHIFT = 3 };

void ClearTextTiles(void *tiles, u16 count)
{
    u32 zero = 0;

    CpuFastSet(&zero, tiles, ((u32)count << WORDS_PER_TILE_SHIFT) | CPU_SET_FILL);
}
