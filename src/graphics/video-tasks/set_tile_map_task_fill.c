/* 0x08006904 SetTileMapTaskFill */
/* Byte-identical upstream C import: c9e042201cbff2afeb0108cda849e8eb036ee382.
 * Linkage aliases only; no emitted instructions or helper implementations. */

#define SetTileMapTaskFill SetTileMapTaskFill
#include "ffta/types.h"

typedef struct {
    u8 unknown_00[0x0C];
    u16 first;
    u16 second;
} TaskPayload;

void *GetTaskData(void *task);

void SetTileMapTaskFill(void *task, u16 first, u16 second)
{
    TaskPayload *payload = GetTaskData(task);

    payload->first = first;
    payload->second = second;
}
