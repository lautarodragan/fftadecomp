/* 0x0802E008 StartLawWindowOpening */
#include "laws/functions.h"
#include "laws/law_window.h"

extern u8 *gBackground3[];
extern const u8 MarkerData[];
extern u32 GetTilemapIndex(u32 x, u32 y, u32 width);
extern void QueueDmaCopyRows16(void *request, u32 source, u32 destination, u16 width, u16 height,
                          u16 source_stride, u16 destination_stride);

void StartLawWindowOpening(void)
{
    void *request;
    u32 offset;
    u32 destination;

    gLawWindow->rows_to_slide = gLawWindow->rows;
    gLawWindow->slide_row = 0;
    request = NextLawWindowTransfer();
    offset = GetTilemapIndex((u8)gLawWindow->x, (u8)gLawWindow->y, 32);
    destination = (u32)gBackground3[5] + (u16)offset * 2;
    QueueDmaCopyRows16(request, (u32)MarkerData, destination, 26, 2, 52, 64);
}
