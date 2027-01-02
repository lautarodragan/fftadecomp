/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0800C3CC.c
 * Original SHA-256: ebd9eeb133cd1596de2f355dc63c8d75d461f4eadc34a4078086ddc7a5240769
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

/* Complete [0x0800C3CC, 0x0800C4B4), 232 bytes.
 */

typedef void (*ObjectCallback)(void *state, u16 *destination);
typedef void (*BufferInitializer)(void *destination, u32 size);

typedef struct ScanlineTask {
    ObjectCallback callback;
    u16 *destination;
    u32 control;
    u16 enabled;
    u16 unknown_0E;
    u16 payload_bytes;
    u16 element_size;
    u8 *payload;
    u8 *first_buffer;
    u8 *second_buffer;
} ScanlineTask;

typedef struct {
    ScanlineTask *objects[4];
    s16 handles[4];
} ObjectSlots;

extern ObjectSlots data_02009148;
extern void *data_02009140;
extern BufferInitializer const g_callbacks_0836D4B8[];
extern void *func_08007138(void *owner, u32 bytes);

ScanlineTask *func_0800C3CC(ObjectCallback callback, u16 payload_bytes,
                          u16 element_size, u16 *destination)
{
    s32 slot;
    u32 total_bytes;
    u32 buffer_bytes;
    u32 control;
    ScanlineTask *task;

    for (slot = 0; slot < 4; slot++) {
        if (data_02009148.objects[slot] == 0)
            break;
    }
    if (slot == 4)
        return 0;
    if (payload_bytes & 3)
        payload_bytes = (payload_bytes & ~3) + 4;
    total_bytes = payload_bytes + sizeof(ScanlineTask);
    buffer_bytes = (element_size << 7) + (element_size << 5) + element_size;
    if (buffer_bytes & 3) {
        buffer_bytes &= ~3;
        buffer_bytes += 4;
    }
    total_bytes += buffer_bytes * 2;

    task = func_08007138(data_02009140, total_bytes);
    g_callbacks_0836D4B8[0](task, total_bytes);
    task->callback = callback;
    task->destination = destination;
    task->payload_bytes = payload_bytes;
    task->element_size = element_size;
    task->enabled = 1;
    task->payload = (u8 *)(task + 1);
    task->first_buffer = task->payload + payload_bytes;
    task->second_buffer = task->first_buffer + buffer_bytes;
    control = 0x22600000;
    task->control = (element_size >> 1) | control;
    data_02009148.objects[slot] = task;
    return task;
}
