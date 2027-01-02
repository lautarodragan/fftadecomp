/* 0x081258AC FinishUnitPlacementScreen */
#define ADDRESS_0200F390 0x0200f390

#include "story/entities/interfaces/081247b4_entity_abi.h"
struct TransitionState {u8 first_byte;u8 phase;u8 reserved[0x92];u16 flags;};
void FinishUnitPlacementScreen(void)
{
    struct TransitionState *state=(struct TransitionState *)ADDRESS_0200F390;
    state->phase=1;
    state->flags|=1;
    EndTeamStance(255);
}
