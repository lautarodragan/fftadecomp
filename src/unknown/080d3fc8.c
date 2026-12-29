#include "abi/upstream/shubshub/control_flags.h"

struct BlendState080D3FC8 {
    u8 unknown_00[5];
    u8 effect;
    u8 first_targets;
    u8 second_targets;
};

extern struct BlendState080D3FC8 *func_08005BFC(void *task);

/* Sibling of func_080D3F84: stores the blend effect and rewrites BLDCNT. */
void func_080D3FC8(void *task, u8 effect)
{
    struct BlendState080D3FC8 *blend = func_08005BFC(task);

    blend->effect = effect;
    g_control_flags_03000940.bldcnt_lo = (effect << 6) | blend->first_targets;
    g_control_flags_03000940.bldcnt_hi = blend->second_targets;
}
