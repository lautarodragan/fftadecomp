/* 0x0801D938 ClearRangeOverlay */
#define ADDRESS_0836D4B8 0x0836D4B8

#include "ffta/unsigned_types.h"
typedef void (*BufferCallback)(void *, u32);
extern void CpuFastSet(const u32 *, void *, u32);
extern void CallBufferCallback(void *, u32, BufferCallback);

extern BufferCallback data_0836D4B8[];
extern u8 gRangeOverlay[];
static inline void ** DestinationCell(u8 * state)
{
    return (void **)(state + 16);
}

static inline u16 * FillCell(u8 * state)
{
    return (u16 *)(state + 8);
}

void ClearRangeOverlay(void)
{
    BufferCallback *callback_cell;
    u8 *state = gRangeOverlay;
    u32 flags;
    u32 fill = *FillCell(state);
    CpuFastSet(&fill, *DestinationCell(state), 0x01001000);
    callback_cell = (BufferCallback *)ADDRESS_0836D4B8;
    CallBufferCallback(state + 40, 512, *callback_cell);
    state -= 552;
    flags = *(u16 *)(state + 44) | 2;
    *(u16 *)(state + 44) = flags;
}
