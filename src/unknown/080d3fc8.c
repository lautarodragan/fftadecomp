#include "abi/upstream/shubshub/control_flags.h"

struct BlendState080D3FC8 {
    u8 unknown_00[5];
    u8 effect;
    u8 first_targets;
    u8 second_targets;
};

extern struct BlendState080D3FC8 *GetTaskData(void *task);

/* Sibling of func_080D3F84: stores the blend effect and rewrites BLDCNT. */
void func_080D3FC8(void *task, u8 effect)
{
    struct BlendState080D3FC8 *blend = GetTaskData(task);

    blend->effect = effect;
    gDisplayRegisters.bldcnt_lo = (effect << 6) | blend->first_targets;
    gDisplayRegisters.bldcnt_hi = blend->second_targets;
}
