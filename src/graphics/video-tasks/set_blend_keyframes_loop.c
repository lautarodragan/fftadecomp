/* 0x08006940 SetBlendKeyframesLoop */
/* Byte-identical upstream C import: c9e042201cbff2afeb0108cda849e8eb036ee382.
 * Linkage aliases only; no emitted instructions or helper implementations. */

#define SetBlendKeyframesLoop SetBlendKeyframesLoop
#include "ffta/types.h"

void *GetTaskData(void *task);

void SetBlendKeyframesLoop(void *task, u8 value)
{
    u8 *payload = GetTaskData(task);

    payload[8] = value;
}
