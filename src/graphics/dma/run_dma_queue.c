/* 0x080007C8 RunDmaQueue */
#include "graphics/dma.h"

/* Drain each queued request's DMA bursts, then retain deferred requests. */
void RunDmaQueue(void)
{
    struct DmaRequest *request = gDmaQueue;
    struct DmaRequest *tail;

    while (request != 0) {
        u16 *busy;
        u32 source;
        u32 loaded_source;
        u32 cartridge_limit;

        if (gMainRoutines.working == 1 &&
            (request->flags & DMA_WAIT_FOR_MAIN) != 0) {
            request = request->next;
            continue;
        }

        if ((request->flags & DMA_FILL) != 0) {
            gDmaFillValue = request->source;
        }
        busy = gDmaReserved;

        for (;;) {
            int channel;
            volatile u32 *hardware;

            /* A cartridge-address source or destination requires DMA 3. */
            loaded_source = request->source;
            cartridge_limit = LAST_RAM_ADDRESS;
            if ((source = loaded_source) > cartridge_limit ||
                request->destination > cartridge_limit) {
                channel = 3;
            } else {
                channel = 0;
            }
            while (channel <= 3 && busy[channel] != 0) {
                channel++;
            }
            if (channel > 3) {
                break;
            }

            hardware = gDmaRegisters[channel];
            hardware[0] = (request->flags & DMA_FILL) != 0
                              ? (u32)&gDmaFillValue : source;
            hardware[1] = request->destination;
            hardware[2] = request->control;
            WaitForDma(channel);

            if (request->kind != DMA_ROWS ||
                --request->rows == 0) {
                break;
            }
            if ((request->flags & DMA_FILL) == 0) {
                request->source += request->source_stride;
            }
            request->destination += request->destination_stride;
        }

        request->flags |= DMA_DONE;
        request = request->next;
    }

    /* Relink live nodes; the retail routine does not clear the final next link. */
    request = gDmaQueue;
    tail = 0;
    gDmaQueue = tail;
    while (request != 0) {
        if ((request->flags & DMA_DONE) == 0) {
            if (tail == 0) {
                tail = request;
                gDmaQueue = request;
            } else {
                tail->next = request;
                tail = request;
            }
        }
        request = request->next;
    }
}
