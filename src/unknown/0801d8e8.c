#include "ffta/unsigned_types.h"
extern u8 gContinuationState[];
extern void SetSharedUpdateFlagTwo(void);

void AlignContinuationCoordinates(void) __asm__("CoreFrontier_0001D8E8");
void AlignContinuationCoordinates(void)
{
    u8 *state = gContinuationState;
    u8 *previous;
    register u32 mask __asm__("r4");
    register u32 mask_value __asm__("r2");
    u32 value;
    previous = state-552;
    value = *(u16 *)(previous+36)-8;
    /* The first load/subtract precedes the shared native mask definition. */
    mask=~7u;
    __asm__("" : "+r"(mask));
    mask_value=mask;
    *(u16 *)(state+10) = value & mask_value;
    *(u16 *)(state+12) = (*(u16 *)(previous+38)-48) & mask_value;
    SetSharedUpdateFlagTwo();
}
