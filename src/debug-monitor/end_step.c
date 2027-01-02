/* EndStep: [0x08FE1FCC, 0x08FE1FF8), 44 bytes.  The debug monitor's
 * end of a step (see include/abi/upstream/shubshub/headers-abf21d825bd8/
 * debug_monitor.h): when IME is off, OR back the IME bit the monitor saved
 * before it turned interrupts off, then clear the monitor flags.  The
 * monitor's hand-written Thumb code calls it (bl at 0x08FE102E), and
 * HandleStepBreakpoint (src/debug-monitor/handle_step_breakpoint.c) holds an inlined copy of it.
 *
 * Built with the debug monitor's library profile, agbcc -O2
 * -mthumb-interwork -fprologue-bugfix (docs/debug-monitor-toolchain.md):
 * this leaf contains a branch and returns with a bare `bx lr`, which the
 * game's agbcc never emits (it saves lr in every such leaf). */
#include "abi/upstream/shubshub/headers-abf21d825bd8/debug_monitor.h"

/* plausible: Hardware interrupt-master enable. */
#define REG_IME (*(volatile u16 *)0x04000208)

void EndStep(void)
{
    if (!(REG_IME & 1))
        REG_IME |= DBG_SAVED_IME;
    DBG_FLAGS = 0;
}
