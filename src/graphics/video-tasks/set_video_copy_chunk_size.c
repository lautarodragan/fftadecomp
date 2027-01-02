/* 0x080068AC SetVideoCopyChunkSize */
/* Byte-identical upstream C import: c9e042201cbff2afeb0108cda849e8eb036ee382.
 * Linkage aliases only; no emitted instructions or helper implementations. */

#define SetVideoCopyChunkSize SetVideoCopyChunkSize
#include "ffta/types.h"

typedef struct {
    u8 unknown_00[4];
    u16 size;
    u8 unknown_06[2];
    void *buffer;
} TaskPayload;

void *GetTaskData(void *task);
void FreeTaskMemory(void *object);
void *AllocateTaskMemory(u32 byte_count);

void SetVideoCopyChunkSize(void *task, u16 size)
{
    TaskPayload *payload = GetTaskData(task);

    if (payload->size != size) {
        FreeTaskMemory(payload->buffer);
        payload->size = size;
        payload->buffer = AllocateTaskMemory(payload->size);
    }
}
