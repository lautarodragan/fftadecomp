/* 0x08000A48 InitializeDma */
#include "graphics/dma.h"

extern const u32 gClearBytes;
extern void CallR2Trampoline(void *destination, u32 size, u32 target);

/* Reset queue state and both four-channel shadows during DMA setup. */
void InitializeDma(void)
{
    u32 channel;
    for (channel = 0; channel <= 3; channel++) {
        gDmaReserved[channel] = 0;
    }
    gDmaReserved[1] = 1;
    gDmaQueue = 0;
    {
        /* The ROM passes a RAM routine address in r2 through a Thumb thunk. */
        const u32 *routine_address_word = &gClearBytes;
        struct DmaChannelState *pending = gHBlankDmaRequests;
        CallR2Trampoline(pending, 64, *routine_address_word);
        CallR2Trampoline(gHBlankDmas, 64, *routine_address_word);
    }
}
