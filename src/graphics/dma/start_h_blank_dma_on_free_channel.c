/* 0x080009AC StartHBlankDmaOnFreeChannel */
#include "graphics/dma.h"

/* Find a channel permitted for these addresses and stage its register shadow. */
int StartHBlankDmaOnFreeChannel(u32 source, u32 destination, u32 control)
{
    /* The cartridge ROM mapping begins at the next address, 0x08000000. */
    const u32 low_address_limit = LAST_RAM_ADDRESS;
    int channel;
    int selected;

    if (destination > low_address_limit) {
        channel = 3;
    } else {
        channel = 0;
        if (source > low_address_limit) {
            channel = 1;
        }
    }

    for (; channel <= 3; channel++) {
        if (gDmaReserved[channel] == 0 &&
            (gHBlankDmaRequests[channel].state == HBLANK_DMA_OFF ||
             gHBlankDmaRequests[channel].state == HBLANK_DMA_STOP)) {
            selected = channel;
            /* Skip the no-channel sentinel once a usable slot is found. */
            goto channel_selected;
        }
    }

    selected = -1;
channel_selected:
    if (selected >= 0 && gDmaReserved[selected] == 0) {
        u32 dma_control = control | DMA_EVERY_HBLANK;
        gHBlankDmaRequests[selected].source = source;
        gHBlankDmaRequests[selected].destination = destination;
        gHBlankDmaRequests[selected].control = dma_control;
        gHBlankDmaRequests[selected].state = HBLANK_DMA_START;
        gHBlankDmaRequests[selected].flags = HBLANK_DMA_WAIT_FOR_MAIN;
    }
    return selected;
}
