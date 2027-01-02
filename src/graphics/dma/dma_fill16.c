/* 0x08000E40 DmaFill16 */
#include "graphics/dma.h"

/* Start one 16-bit DMA fill using a halfword kept on this call's stack. */
int DmaFill16(u16 value, u32 destination, u32 count)
{
    u16 source_value = value;
    /* The register argument is truncated only when forming DMA control. */
    u16 transfer_count = count;
    const u32 low_address_limit = LAST_RAM_ADDRESS;
    int channel;
    int selected;

    if (destination > low_address_limit) {
        channel = 3;
    } else {
        channel = 0;
        if ((u32)&source_value > low_address_limit) {
            channel = 1;
        }
    }

    for (; channel <= 3; channel++) {
        if (gDmaReserved[channel] == 0 &&
            (gHBlankDmaRequests[channel].state == HBLANK_DMA_OFF ||
             gHBlankDmaRequests[channel].state == HBLANK_DMA_STOP)) {
            selected = channel;
            goto channel_selected;
        }
    }

    selected = -1;
channel_selected:
    if (selected >= 0) {
        u32 control = (u32)transfer_count | (DMA_CONTROL_ENABLE | DMA_CONTROL_FIXED_SOURCE);
        volatile u32 *hardware = gDmaRegisters[selected];
        hardware[0] = (u32)&source_value;
        hardware[1] = destination;
        hardware[2] = control;
    }
    return selected;
}
