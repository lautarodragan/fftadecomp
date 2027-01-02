/* 0x08000A98 QueueDmaCopy16 */
/* 0x08000ADC QueueDmaCopy32 */
/* 0x08000B20 QueueDmaFill16 */
/* 0x08000B68 QueueDmaFill32 */
/* 0x08000BAC QueueDmaCopyRows16 */
/* 0x08000C08 QueueDmaCopyRows32 */
/* 0x08000C64 QueueDmaFillRows16 */
/* 0x08000CB8 QueueDmaFillRows32 */
#include "graphics/dma.h"

/* Each variant keeps its queue append in place to match the retail call layout. */

/* Queue one immediate 16-bit DMA transfer descriptor. */
void QueueDmaCopy16(struct DmaRequest *request, u32 source, u32 destination,
                    u16 transfer_count)
{
    request->kind = DMA_SINGLE;
    request->flags = DMA_WAIT_FOR_MAIN;
    request->source = source;
    request->destination = destination;
    request->control = transfer_count | DMA_CONTROL_ENABLE;
    request->next = 0;

    if (gDmaQueue == 0) {
        gDmaQueue = request;
    } else {
        struct DmaRequest *tail = gDmaQueue;
        while (tail->next != 0) {
            tail = tail->next;
        }
        tail->next = request;
    }
}

/* Queue one immediate 32-bit DMA transfer descriptor. */
void QueueDmaCopy32(struct DmaRequest *request, u32 source, u32 destination,
                    u16 transfer_count)
{
    request->kind = DMA_SINGLE;
    request->flags = DMA_WAIT_FOR_MAIN;
    request->source = source;
    request->destination = destination;
    request->control = transfer_count | (DMA_CONTROL_ENABLE | DMA_CONTROL_WORD_SIZE_32);
    request->next = 0;

    if (gDmaQueue == 0) {
        gDmaQueue = request;
    } else {
        struct DmaRequest *tail = gDmaQueue;
        while (tail->next != 0) {
            tail = tail->next;
        }
        tail->next = request;
    }
}

/* Store a 16-bit fill value. RunDmaQueue supplies its fixed-source slot. */
void QueueDmaFill16(struct DmaRequest *request, u16 fill_value,
                           u32 destination, u16 transfer_count)
{
    request->kind = DMA_SINGLE;
    request->flags = DMA_WAIT_FOR_MAIN | DMA_FILL;
    request->source = fill_value;
    request->destination = destination;
    request->control = transfer_count | (DMA_CONTROL_ENABLE | DMA_CONTROL_FIXED_SOURCE);
    request->next = 0;

    if (gDmaQueue == 0) {
        gDmaQueue = request;
    } else {
        struct DmaRequest *tail = gDmaQueue;
        while (tail->next != 0) {
            tail = tail->next;
        }
        tail->next = request;
    }
}

/* Store a 32-bit fill value. RunDmaQueue supplies its fixed-source slot. */
void QueueDmaFill32(struct DmaRequest *request, u32 fill_value,
                           u32 destination, u16 transfer_count)
{
    request->kind = DMA_SINGLE;
    request->flags = DMA_WAIT_FOR_MAIN | DMA_FILL;
    request->source = fill_value;
    request->destination = destination;
    request->control = transfer_count | (DMA_CONTROL_ENABLE | DMA_CONTROL_WORD_SIZE_32 | DMA_CONTROL_FIXED_SOURCE);
    request->next = 0;

    if (gDmaQueue == 0) {
        gDmaQueue = request;
    } else {
        struct DmaRequest *tail = gDmaQueue;
        while (tail->next != 0) {
            tail = tail->next;
        }
        tail->next = request;
    }
}

/* Queue a sequence of 16-bit transfers with source and destination strides. */
void QueueDmaCopyRows16(struct DmaRequest *request, u32 source, u32 destination,
                        u16 transfer_count, u16 burst_count, u16 source_stride_bytes,
                        u16 destination_stride_bytes)
{
    request->kind = DMA_ROWS;
    request->flags = DMA_WAIT_FOR_MAIN;
    request->source = source;
    request->destination = destination;
    request->control = transfer_count | DMA_CONTROL_ENABLE;
    request->rows = burst_count;
    request->source_stride = source_stride_bytes;
    request->destination_stride = destination_stride_bytes;
    request->next = 0;

    if (gDmaQueue == 0) {
        gDmaQueue = request;
    } else {
        struct DmaRequest *tail = gDmaQueue;
        while (tail->next != 0) {
            tail = tail->next;
        }
        tail->next = request;
    }
}

/* Queue a sequence of 32-bit transfers with source and destination strides. */
void QueueDmaCopyRows32(struct DmaRequest *request, u32 source, u32 destination,
                        u16 transfer_count, u16 burst_count, u16 source_stride_bytes,
                        u16 destination_stride_bytes)
{
    request->kind = DMA_ROWS;
    request->flags = DMA_WAIT_FOR_MAIN;
    request->source = source;
    request->destination = destination;
    request->control = transfer_count | (DMA_CONTROL_ENABLE | DMA_CONTROL_WORD_SIZE_32);
    request->rows = burst_count;
    request->source_stride = source_stride_bytes;
    request->destination_stride = destination_stride_bytes;
    request->next = 0;

    if (gDmaQueue == 0) {
        gDmaQueue = request;
    } else {
        struct DmaRequest *tail = gDmaQueue;
        while (tail->next != 0) {
            tail = tail->next;
        }
        tail->next = request;
    }
}

/* Repeat a 16-bit fill value while advancing only the destination address. */
void QueueDmaFillRows16(struct DmaRequest *request, u16 fill_value,
                             u32 destination, u16 transfer_count, u16 burst_count,
                             u16 destination_stride_bytes)
{
    request->kind = DMA_ROWS;
    request->flags = DMA_WAIT_FOR_MAIN | DMA_FILL;
    request->source = fill_value;
    request->destination = destination;
    request->control = transfer_count | (DMA_CONTROL_ENABLE | DMA_CONTROL_FIXED_SOURCE);
    request->rows = burst_count;
    request->source_stride = 0;
    request->destination_stride = destination_stride_bytes;
    request->next = 0;

    if (gDmaQueue == 0) {
        gDmaQueue = request;
    } else {
        struct DmaRequest *tail = gDmaQueue;
        while (tail->next != 0) {
            tail = tail->next;
        }
        tail->next = request;
    }
}

/* Repeat a 32-bit fill value while advancing only the destination address. */
void QueueDmaFillRows32(struct DmaRequest *request, u32 fill_value,
                             u32 destination, u16 transfer_count, u16 burst_count,
                             u16 destination_stride_bytes)
{
    request->kind = DMA_ROWS;
    request->flags = DMA_WAIT_FOR_MAIN | DMA_FILL;
    request->source = fill_value;
    request->destination = destination;
    request->control = transfer_count | (DMA_CONTROL_ENABLE | DMA_CONTROL_WORD_SIZE_32 | DMA_CONTROL_FIXED_SOURCE);
    request->rows = burst_count;
    request->source_stride = 0;
    request->destination_stride = destination_stride_bytes;
    request->next = 0;

    if (gDmaQueue == 0) {
        gDmaQueue = request;
    } else {
        struct DmaRequest *tail = gDmaQueue;
        while (tail->next != 0) {
            tail = tail->next;
        }
        tail->next = request;
    }
}
