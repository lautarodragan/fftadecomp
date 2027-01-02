/* PlantStepBreakpoint: [0x08FE176C, 0x08FE1810), 164 bytes.  The debug monitor's
 * step-breakpoint planter (see src/debug-monitor/plant_next_step.c, its only caller, and
 * include/abi/upstream/shubshub/headers-abf21d825bd8/debug_monitor.h):
 * records the step address, saves the instruction there and writes the ARM
 * (0xE7FFFFFF) or Thumb (0xEFFF) breakpoint, setting flags bit 0 (and bit 1
 * for a Thumb one).  A Thumb breakpoint is read back until it took, at most
 * 100 times.  Returns whether the breakpoint is in place.
 *
 * Source shapes the original shows:
 * - the work area is addressed through an integer pointer: the first
 *   read-back's address folds to a pool word (0x09FE20CA) after the read,
 *   while the retry loop forms work + 202 on every pass;
 * - the flags word is a struct-typed global: `|= 1` keeps the result in
 *   the constant's register (movs r0, #1; orrs r0, r1);
 * - the read-back is compared through the stored halfword (CSE forwards it
 *   as a HImode value: lsls/lsrs before the compare);
 * - the retry is a label-and-goto loop, which loop.c leaves alone (the
 *   address and the compare constant stay inside it);
 * - the body sits in a do { } while (0) statement, the agbcc-era statement
 *   macro form (as in src/menus/navigation/0804e358.c); without the loop
 *   context agbcc forms the first read-back's address differently. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef volatile u16 vu16;
typedef volatile u32 vu32;

#define ARM_BREAKPOINT 0xE7FFFFFF
#define THUMB_BREAKPOINT 0xEFFF

typedef struct {
    u8 unknown_00[0xCA];
    u16 readback;
    u8 unknown_CC[0x1C];
    u32 saved;
    u32 step_address;
    u16 flags;
} DebugMonitorWork_08FE176C;

typedef struct {
    u16 bits;
} StepFlags;

extern u32 DebugMonitorSaved asm("g_debugMonitorSaved09FE20E8");
extern StepFlags DebugMonitorFlags asm("g_debugMonitorFlags09FE20F0");

#define DEBUG_MONITOR_WORK ((DebugMonitorWork_08FE176C *)0x09FE2000)

u32 PlantStepBreakpoint(u32 address, u32 is_arm)
{
    u32 result = 0;
    DebugMonitorWork_08FE176C *work = DEBUG_MONITOR_WORK;

    address &= ~1;
    work->step_address = address;
    do {
        if (is_arm) {
            DebugMonitorSaved = *(vu32 *)address;
            *(vu32 *)address = ARM_BREAKPOINT;
            DebugMonitorFlags.bits |= 1;
            if (*(vu32 *)address == ARM_BREAKPOINT)
                result = 1;
        } else {
            u32 tries;

            DebugMonitorSaved = *(vu16 *)address;
            *(vu16 *)address = THUMB_BREAKPOINT;
            DebugMonitorFlags.bits |= 3;
            tries = 0;
            work->readback = *(vu16 *)address;
            if (work->readback != THUMB_BREAKPOINT) {
            retry:
                if (++tries > 99)
                    goto done;
                work->readback = *(vu16 *)address;
                if (work->readback != THUMB_BREAKPOINT)
                    goto retry;
            }
            result = 1;
        }
    } while (0);
done:
    return result;
}
