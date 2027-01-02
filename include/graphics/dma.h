#ifndef FFTA_DMA_QUEUE_H
#define FFTA_DMA_QUEUE_H

#include "ffta/unsigned_types.h"
#include "engine/routines.h"
#include "graphics/dma_channel_state.h"

/* A transfer for the next V-blank. The request belongs to the caller and must stay in
 * memory until then; nothing is copied when it is queued. */
enum DmaRequestKind { DMA_SINGLE = 0, DMA_ROWS = 1 };
enum DmaRequestFlag {
    DMA_WAIT_FOR_MAIN = 1,      /* not while the main loop is late */
    DMA_FILL = 2,               /* source is a value, not an address */
    DMA_DONE = 0x80
};

struct DmaRequest {
    u8 kind;
    u8 flags;
    u16 unused02;
    u32 source;
    u32 destination;
    u32 control;
    u16 rows;
    u16 source_stride;
    u16 destination_stride;
    u16 unused16;
    struct DmaRequest *next;
};

extern struct DmaRequest *gDmaQueue;
extern u32 gDmaFillValue;


void StopHBlankDmasForVBlank(void);
void InitializeDma(void);
void ProcessDmaChannelShadows(void);
void RunDmaQueue(void);
void WaitForDma(u32 channel);
void StopDma(u32 channel);
void StartHBlankDma(u32 channel, u32 source, u32 destination,
                             u32 control);
int StartHBlankDmaOnFreeChannel(u32 source, u32 destination, u32 control);
void StopHBlankDma(u32 channel);
int DmaFill32(u32 value, u32 destination, u32 count);
int DmaFill16(u16 value, u32 destination, u32 count);
int DmaCopy32(u32 source, u32 destination, u16 count);
int DmaCopy16(u32 source, u32 destination, u16 count);

void QueueDmaCopy16(struct DmaRequest *request, u32 source, u32 destination,
                    u16 count);
void QueueDmaCopy32(struct DmaRequest *request, u32 source, u32 destination,
                    u16 count);
void QueueDmaFill16(struct DmaRequest *request, u16 source,
                           u32 destination, u16 count);
void QueueDmaFill32(struct DmaRequest *request, u32 source,
                           u32 destination, u16 count);
void QueueDmaCopyRows16(struct DmaRequest *request, u32 source, u32 destination,
                        u16 count, u16 remaining, u16 source_stride,
                        u16 destination_stride);
void QueueDmaCopyRows32(struct DmaRequest *request, u32 source, u32 destination,
                        u16 count, u16 remaining, u16 source_stride,
                        u16 destination_stride);
void QueueDmaFillRows16(struct DmaRequest *request, u16 source,
                             u32 destination, u16 count, u16 remaining,
                             u16 destination_stride);
void QueueDmaFillRows32(struct DmaRequest *request, u32 source,
                             u32 destination, u16 count, u16 remaining,
                             u16 destination_stride);

#endif
