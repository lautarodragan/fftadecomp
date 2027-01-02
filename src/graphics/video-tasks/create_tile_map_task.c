/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080068D4.c
 * Original SHA-256: c3e02424280046e95e6a6790e99d8c10a638a3c19c194ad62e8d28c646b5f636
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x080068D4: complete 48-byte caller, including callback literal at 0x08006900. */
#include "ffta/types.h"

enum { TILE_MAP_TRANSFER_ENTRY_SHIFT = 4, TILE_MAP_TRANSFER_BASE_BYTES = 0x40 };

typedef struct BatchDescriptor {
    u16 state;
    u8 unknown_02[2];
    void *items;
    u8 unknown_08[0xC];
    u16 count;
    u8 unknown_16[6];
} BatchDescriptor;

typedef struct BatchPayload BatchPayload;
typedef u32 (*TaskCallback)(void *task, void *descriptor, void *payload);

u32 UpdateTileMapTask(void *task, BatchDescriptor *descriptor, BatchPayload *payload);
void *CreateTask(TaskCallback callback, u16 payload_size,
                  void *descriptor, void *parent);

void *CreateTileMapTask(void *items, u16 count, void *parent);

void *CreateTileMapTask(void *items, u16 count, void *parent)
{
    BatchDescriptor descriptor;
    u16 entry_bytes = count << TILE_MAP_TRANSFER_ENTRY_SHIFT;

    descriptor.items = items;
    descriptor.count = count;
    return CreateTask((TaskCallback)UpdateTileMapTask,
                         entry_bytes + TILE_MAP_TRANSFER_BASE_BYTES, &descriptor, parent);
}
