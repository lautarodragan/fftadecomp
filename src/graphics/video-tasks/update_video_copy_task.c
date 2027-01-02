#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h" /* Imported shubshub/fftadecomp f6df61ff17768901c47265fab4b261ca541e802c src/08005EF8.c; original notices retained; no additional license grant. Local adaptation: hex dump removed from a comment. */

/* Target: complete [0x08005EF8, 0x08005FC4), 204 bytes, 93 instructions,
 * including the literal word at 0x08005FC0 (gClearBytes).
 */

typedef struct TransferRecord {
    u8 status;
    u8 kind;
    u8 unknown_02[2];
    const void *source;
    void *destination;
    u32 control;
    u8 unknown_10[8];
    struct TransferRecord *next;
} TransferRecord;

typedef struct __attribute__((packed)) {
    u32 source;
    u32 destination;
    u16 size;
} TransferDescriptor;

typedef struct __attribute__((packed)) TransferEntry {
    TransferDescriptor descriptor;
    u8 kind;
    u8 value;
} TransferEntry;

typedef struct TransferProgress {
    u16 consumed;
    u8 unknown_02[2];
    u32 offset;
    u32 cursor;
} TransferProgress;

typedef struct TransferPayload {
    u16 count;
    u16 current;
    u16 limit;
    u8 unknown_06[2];
    u8 *buffer;
    TransferProgress progress;
    TransferRecord request;
    TransferEntry entries[0];
} TransferPayload;

typedef struct TransferEvent {
    u16 state;
    u8 unknown_02[2];
    const TransferEntry *entries;
    u8 unknown_08[12];
    u16 count;
    u8 unknown_16[6];
} TransferEvent;

typedef void (*BufferInitializer)(void *destination, u32 size);

extern BufferInitializer const gClearBytes[];

void *AllocateTaskMemory(u32 byte_count);
void FreeTaskMemory(void *object);
u8 QueueVideoCopyChunk(TransferPayload *state, const TransferEntry *entry);
u8 QueueVideoFillChunk(TransferPayload *state, const TransferDescriptor *descriptor);

u32 UpdateVideoCopyTask(void *task, TransferEvent *event, TransferPayload *payload)
{
    switch (event->state) {
    case 0:
    {
        const TransferEntry *entries = event->entries;
        u16 index;

        payload->count = event->count;
        for (index = 0; index < payload->count; index++)
            payload->entries[index] = entries[index];
        payload->limit = 0x800;
        payload->buffer = AllocateTaskMemory(0x800);
        break;
    }
    case 1:
        if (payload->buffer != 0) {
            FreeTaskMemory(payload->buffer);
            payload->buffer = 0;
        }
        break;
    case 0x100:
    {
        u8 done = 0;

        if (payload->current >= payload->count) {
            event->state = 2;
        } else {
            const TransferEntry *entry = &payload->entries[payload->current];

            switch (entry->kind & 0xF) {
            case 0:
                done = QueueVideoCopyChunk(payload, entry);
                break;
            case 0xF:
                done = QueueVideoFillChunk(payload, &entry->descriptor);
                break;
            }
            if (done) {
                payload->current++;
                gClearBytes[0](&payload->progress, sizeof(payload->progress));
            }
        }
        break;
    }
    }
    return 0;
}
