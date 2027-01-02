#include "graphics/dma.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/08005E7C.c; SHA256 144460a8217000fcc672ce7b96ac3df75998afab8f2e03a6b3c862bebf875196; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

/* Target: complete [0x08005E7C, 0x08005EF8), 124 bytes, 61 instructions.
 */

typedef struct {
    u8 unknown_00[4];
    u16 chunk_byte_limit;
    u8 unknown_06[6];
    u16 queued_bytes;
    u8 unknown_0E[0x0A];
    struct DmaRequest request;
} StreamFillTransferState;

typedef struct __attribute__((packed)) {
    u32 fill_source_address;
    u32 destination_base;
    u16 byte_count;
} StreamFillDescriptor;

void QueueDmaFixedSource32(struct DmaRequest *entry, u32 source, u32 destination, u16 count)
    __asm__("func_08000B68");

u8 QueueStreamFillChunk(StreamFillTransferState *state, const StreamFillDescriptor *descriptor)
    __asm__("func_08005E7C");

u8 QueueStreamFillChunk(StreamFillTransferState *state, const StreamFillDescriptor *descriptor)
{
    u32 position = descriptor->destination_base + state->queued_bytes;
    u16 remaining = descriptor->byte_count - state->queued_bytes;
    u16 amount = remaining > state->chunk_byte_limit ? state->chunk_byte_limit : remaining;

    QueueDmaFixedSource32(&state->request, descriptor->fill_source_address, position, amount >> 2);
    state->queued_bytes += amount;
    return state->queued_bytes >= descriptor->byte_count;
}
