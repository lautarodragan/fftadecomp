/* 0x08000D08 StopHBlankDmasForVBlank */
#include "graphics/dma.h"

extern void WaitForDma(u32 channel);

/* Disable unreserved active DMA slots, then wait for each channel to be idle. */
void StopHBlankDmasForVBlank(void)
{
    struct DmaChannelState *active = gHBlankDmas;
    int channel = 0;
    u16 *busy = gDmaReserved;
    volatile u32 * const *hardware = gDmaRegisters;

    for (; channel <= 3; busy++, hardware++, channel++, active++) {
        if (*busy == 0 && active->state == HBLANK_DMA_RUNNING) {
            (*hardware)[2] = 0;
            WaitForDma(channel);
        }
    }
}
