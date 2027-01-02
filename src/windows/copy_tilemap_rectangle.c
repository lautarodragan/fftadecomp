/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08016AEC.c
 * Original SHA-256: 7af6b0b42859dadfdffe5c17f7873fee495f96f60b1dbbef2e652d9d876b46cc
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x08016AEC CopyTilemapRectangle */
#include "windows/window.h"

extern void CpuSet(const void *source, void *destination, u32 control);

void CopyTilemapRectangle(u16 *destination, u8 destination_stride, const u16 *source,
                          Rectangle area, u8 source_stride)
{
    u16 *to = destination;
    const u16 *from;
    s32 remaining;

    from = source + GetTilemapIndex(area.x, area.y, source_stride);
    remaining = area.height;
    while (remaining != 0) {
        CpuSet(from, to, area.width);
        from += source_stride;
        to += destination_stride;
        remaining--;
    }
}
