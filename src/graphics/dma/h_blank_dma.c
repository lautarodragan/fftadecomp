/* 0x08000D48 StartHBlankDma */
/* 0x08000D90 StopHBlankDma */
#include "graphics/dma.h"

/* Populate the pending shadow only when the channel's busy slot is clear. */
void StartHBlankDma(u32 channel, u32 source, u32 destination,
                             u32 control)
{
    if (gDmaReserved[channel] == 0) {
        u32 dma_control = control | DMA_EVERY_HBLANK;
        gHBlankDmaRequests[channel].source = source;
        gHBlankDmaRequests[channel].destination = destination;
        gHBlankDmaRequests[channel].control = dma_control;
        gHBlankDmaRequests[channel].state = HBLANK_DMA_START;
        gHBlankDmaRequests[channel].flags = HBLANK_DMA_WAIT_FOR_MAIN;
    }
}

/* Mark a pending channel for cancellation when its active slot is occupied. */
void StopHBlankDma(u32 channel)
{
    if (gHBlankDmas[channel].state != HBLANK_DMA_OFF) {
        gHBlankDmaRequests[channel].state = HBLANK_DMA_STOP;
        gHBlankDmaRequests[channel].flags |= HBLANK_DMA_WAIT_FOR_MAIN;
    }
}
