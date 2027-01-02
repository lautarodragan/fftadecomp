/* 0x0801D8E8 CenterRangeOverlay */
#include "ffta/unsigned_types.h"

struct ContinuationScroll {
    u8 unknown_000[36];
    u16 x;
    u16 y;
    u8 unknown_028[512];
};
struct ContinuationState {
    u8 unknown_000[10];
    u16 x;
    u16 y;
};
extern struct ContinuationState gRangeOverlay;
extern void RequestRangeRedraw(void);

void CenterRangeOverlay(void);
void CenterRangeOverlay(void)
{
    struct ContinuationState *state = &gRangeOverlay;
    struct ContinuationScroll *previous = (struct ContinuationScroll *)state - 1;

    state->x = (previous->x - 8) & ~7;
    state->y = (previous->y - 48) & ~7;
    RequestRangeRedraw();
}
