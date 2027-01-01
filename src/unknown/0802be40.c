#include "ffta/unsigned_types.h"
struct UnitStatusFlagView;
struct DmaRequest;
extern void *gUnitTaskContext;
extern int UnitField27HasBit14(const struct UnitStatusFlagView *);
extern int UnitField27HasBit6(const struct UnitStatusFlagView *);
extern struct DmaRequest *TakeUnitTaskRingRecord(void);
extern void QueueDmaCopy32(struct DmaRequest *, u32, u32, u16);
extern void QueueDmaFixedSource32(struct DmaRequest *, u16, u32, u16);
/* Keep both live status queries and each post-allocation context reload. */
void UpdateUnitTaskStatusIndicators(const struct UnitStatusFlagView *unit)
{
    if ((u8)UnitField27HasBit14(unit) != 0)
        QueueDmaCopy32(TakeUnitTaskRingRecord(), (u32)((u8 *)gUnitTaskContext + 3836), 0x060138c0, 16);
    if ((u8)UnitField27HasBit6(unit) != 0)
        QueueDmaCopy32(TakeUnitTaskRingRecord(), (u32)((u8 *)gUnitTaskContext + 3900), 0x06013d60, 8);
    else
        QueueDmaFixedSource32(TakeUnitTaskRingRecord(), 0, 0x06013d60, 8);
}
