/* func_08FE176C: [0x08FE176C, 0x08FE1810), 164 bytes; unmatched candidate
 * (fresh reconstruction, near-miss lane 2026-12-30): 164 bytes, 24
 * instructions differ.  The debug monitor's step-breakpoint planter (see
 * src/engine/08fe1ec8.c): saves the instruction at the step address and
 * writes the ARM (0xE7FFFFFF) or Thumb (0xEFFF) breakpoint, setting flags
 * bit 0 (and bit 1 for Thumb); a Thumb one is read back until it took, at
 * most 100 times.  Needs, besides asm/interfaces/08fe211c.s:
 *   .set g_debugMonitorReadback09FE20CA, 0x09fe20ca
 *   .set g_debugMonitorSaved09FE20E8, 0x09fe20e8
 *   .set g_debugMonitorFlags09FE20F0, 0x09fe20f0
 * Remaining: the original keeps the work base in ip and does not hoist the
 * read-back address or the compare constant out of the retry loop (its
 * first read-back stores through a literal, the loop through base + 202);
 * this source's loop is optimized by loop.c. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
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
} Work;

extern Work DebugMonitorWork asm("g_debugMonitorWork09FE2000");
extern u32 DebugMonitorSaved asm("g_debugMonitorSaved09FE20E8");
typedef struct {
    u16 bits;
} StepFlags;

extern StepFlags DebugMonitorFlags asm("g_debugMonitorFlags09FE20F0");
extern StepFlags DebugMonitorReadback asm("g_debugMonitorReadback09FE20CA");

u32 func_08FE176C(u32 address, u32 is_arm)
{
    u32 result = 0;

    address &= ~1;
    DebugMonitorWork.step_address = address;
    if (is_arm) {
        DebugMonitorSaved = *(vu32 *)address;
        *(vu32 *)address = ARM_BREAKPOINT;
        DebugMonitorFlags.bits |= 1;
        if (*(vu32 *)address == ARM_BREAKPOINT)
            result = 1;
    } else {
        u32 tries;
        short value;

        DebugMonitorSaved = *(vu16 *)address;
        *(vu16 *)address = THUMB_BREAKPOINT;
        DebugMonitorFlags.bits |= 3;
        tries = 0;
        while ((DebugMonitorReadback.bits = (value = *(vu16 *)address)) != THUMB_BREAKPOINT) {
            if (++tries > 99)
                goto done;
        }
        result = 1;
    }
done:
    return result;
}
