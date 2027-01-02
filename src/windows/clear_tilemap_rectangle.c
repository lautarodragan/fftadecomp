/* Source reuse: shubshub/fftadecomp aac1e1343862fc1cfc96148120ca2c6e1336334b, src/08016A98.c; original notices retained, no additional license grant. */
/* 0x08016A98 ClearTilemapRectangle */
#include "windows/window.h"

extern void CpuSet(const void *source, void *destination, u32 control);

void ClearTilemapRectangle(u16 *tilemap, u8 width, u8 height,
                           u16 unused, u8 stride)
{
    u16 *row = tilemap;
    s32 remaining = height;

    while (remaining != 0) {
        s32 byte_count = width * 2;
        u16 zero;
        u16 *source = &zero;

        *source = 0;
        CpuSet(source, row, 0x01000000 | ((byte_count / 2) & 0x1FFFFF));
        row += stride;
        remaining--;
    }
}
