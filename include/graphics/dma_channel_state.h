#ifndef FFTA_DMA_CHANNEL_STATE_H
#define FFTA_DMA_CHANNEL_STATE_H

#include "ffta/unsigned_types.h"

/* H-blank DMA: a transfer that is repeated for each line of the picture, for effects
 * that change from line to line. Requests become active at the next V-blank. */
enum HBlankDmaState {
    HBLANK_DMA_OFF = 0,
    HBLANK_DMA_START = 1,       /* in gHBlankDmaRequests */
    HBLANK_DMA_STOP = 2,
    HBLANK_DMA_RUNNING = 3
};
enum { HBLANK_DMA_WAIT_FOR_MAIN = 0x80 };   /* not while the main loop is late */

#define DMA_CONTROL_ENABLE 0x80000000u
#define DMA_CONTROL_WORD_SIZE_32 0x04000000u
#define DMA_CONTROL_FIXED_SOURCE 0x01000000u
#define DMA_EVERY_HBLANK 0xA2000000u        /* enable, at H-blank, repeat */

/* A cartridge address needs DMA channel 1 to 3 as a source, 3 as a destination. */
enum { LAST_RAM_ADDRESS = 0x07FFFFFF };

struct DmaChannelState {
    u32 source;
    u32 destination;
    u32 control;
    u8 state;
    u8 flags;
    u16 unused0e;
};

extern struct DmaChannelState gHBlankDmas[4];
extern struct DmaChannelState gHBlankDmaRequests[4];
extern u16 gDmaReserved[4];
extern volatile u32 * const gDmaRegisters[4];
extern volatile u32 * const gDmaWaitHardwareChannels[4];

#endif
