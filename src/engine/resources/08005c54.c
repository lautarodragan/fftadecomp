#include "graphics/dma.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/08005C54.c; SHA256 8cb0c56fa2fc79a44a4a3a7774db0d3e442488f002d040622234199621197c90; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

/* Target: complete [0x08005C54, 0x08005E7A), 550 bytes, 272 instructions,
 * including the literal word at 0x08005D70 (data_0836D490).
 */

enum {
    STREAM_CHUNK_FORMAT_MASK = 0xF0,
    STREAM_CHUNK_COPY_BYTES = 0,
    STREAM_CHUNK_EXPAND_BITS = 0x10,
    STREAM_CHUNK_EXPAND_NIBBLES = 0x20,
    STREAM_NIBBLE_MASK = 0xF,
};

typedef struct __attribute__((packed)) {
    u32 source;
    u32 destination;
    u16 source_byte_count;
} TransferDescriptor;

typedef struct __attribute__((packed)) TransferEntry {
    TransferDescriptor descriptor;
    u8 kind;
    u8 value;
} TransferEntry;

typedef struct TransferProgress {
    u16 source_bytes_consumed;
    u8 unknown_02[2];
    u32 destination_byte_offset;
    u32 source_unit_cursor;
} TransferProgress;

typedef struct TransferPayload {
    u16 count;
    u16 current;
    u16 chunk_byte_limit;
    u8 unknown_06[2];
    u8 *buffer;
    TransferProgress progress;
    struct DmaRequest request;
    TransferEntry entries[0];
} TransferPayload;

extern const u8 StreamSourceBitMasks[] __asm__("data_0836D490");

void QueueDmaCopy32(struct DmaRequest *entry, u32 source, u32 destination, u16 words)
    __asm__("func_08000ADC");

u8 ExpandAndQueueStreamChunk(TransferPayload *state, const TransferEntry *entry) __asm__("func_08005C54");

u8 ExpandAndQueueStreamChunk(TransferPayload *state, const TransferEntry *entry)
{
    TransferProgress *progress = &state->progress;
    u8 *destination = (u8 *)entry->descriptor.destination + progress->destination_byte_offset;
    const u8 *source = (const u8 *)entry->descriptor.source;
    u16 produced_bytes = 0;

    switch (entry->kind & STREAM_CHUNK_FORMAT_MASK) {
    case STREAM_CHUNK_COPY_BYTES:
        while (produced_bytes < state->chunk_byte_limit && progress->source_bytes_consumed < entry->descriptor.source_byte_count) {
            state->buffer[produced_bytes] = source[progress->source_bytes_consumed];
            produced_bytes++;
            progress->source_bytes_consumed++;
        }
        break;
    case STREAM_CHUNK_EXPAND_BITS:
        while (produced_bytes < state->chunk_byte_limit && progress->source_bytes_consumed < entry->descriptor.source_byte_count) {
            u32 byte_index;
            u32 bit_index;

            state->buffer[produced_bytes] = 0;
            byte_index = progress->source_unit_cursor >> 3;
            bit_index = progress->source_unit_cursor & 7;
            if (source[byte_index] & StreamSourceBitMasks[bit_index])
                state->buffer[produced_bytes] = entry->value << 4;
            else
                state->buffer[produced_bytes] = 0;
            progress->source_unit_cursor++;
            byte_index = progress->source_unit_cursor >> 3;
            bit_index = progress->source_unit_cursor & 7;
            if (source[byte_index] & StreamSourceBitMasks[bit_index])
                state->buffer[produced_bytes] |= entry->value & STREAM_NIBBLE_MASK;
            progress->source_unit_cursor++;
            progress->source_bytes_consumed = progress->source_unit_cursor >> 3;
            produced_bytes++;
        }
        break;
    case STREAM_CHUNK_EXPAND_NIBBLES:
        while (produced_bytes < state->chunk_byte_limit && progress->source_bytes_consumed < entry->descriptor.source_byte_count) {
            u32 byte_index = progress->source_unit_cursor >> 1;
            u8 nibble;

            if (progress->source_unit_cursor & 1)
                nibble = source[byte_index] >> 4;
            else
                nibble = source[byte_index] & STREAM_NIBBLE_MASK;
            state->buffer[produced_bytes] = (entry->value << 4) | nibble;
            progress->source_unit_cursor++;
            progress->source_bytes_consumed = progress->source_unit_cursor >> 1;
            produced_bytes++;
        }
        break;
    }
    QueueDmaCopy32(&state->request, (u32)state->buffer, (u32)destination, produced_bytes >> 2);
    progress->destination_byte_offset += produced_bytes;
    return progress->source_bytes_consumed >= entry->descriptor.source_byte_count;
}
