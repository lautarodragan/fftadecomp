#include "ffta/unsigned_types.h"
struct DmaRequest;
struct EffectSurfaceConfig { u8 unaccessed0[20]; u32 destination; };
extern struct EffectSurfaceConfig gBackground2;
extern struct DmaRequest gEffectClearRequest;
extern void QueueDmaFill16(struct DmaRequest *, u16 value, u32 destination, u16 count);

void QueueEffectSurfaceClear(void)
{
    QueueDmaFill16(&gEffectClearRequest, 0,
                          gBackground2.destination, 1024);
}
