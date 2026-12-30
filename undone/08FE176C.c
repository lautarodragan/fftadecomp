/* func_08FE176C: [0x08FE176C, 0x08FE1810), 164 bytes; unmatched candidate
 * (fresh reconstruction, near-miss lane 2026-12-30): 164 bytes, 2
 * instructions differ.  The debug monitor's step-breakpoint planter (see
 * src/engine/08fe1ec8.c): saves the instruction at the step address and
 * writes the ARM (0xE7FFFFFF) or Thumb (0xEFFF) breakpoint, setting flags
 * bit 0 (and bit 1 for Thumb); a Thumb one is read back until it took, at
 * most 100 tries.  Needs, besides asm/interfaces/08fe211c.s:
 *   .set g_debugMonitorReadback09FE20CA, 0x09fe20ca
 *   .set g_debugMonitorSaved09FE20E8, 0x09fe20e8
 *   .set g_debugMonitorFlags09FE20F0, 0x09fe20f0
 * Shapes found: the flags are a struct-typed global (`|= 1` keeps the
 * result in the constant's register); the read-back is compared through
 * the stored halfword (CSE forwards it as a HImode value, hence the
 * lsls/lsrs before the compare); the retry is a goto loop (loop.c leaves
 * the address and the compare constant in the loop, as the original
 * does), and the whole body sits in a do { } while (0) (from 9 to 2
 * differences; a permuter find, semantically a no-op, so it probably
 * stands for a statement macro).
 * Remaining: the first read-back's store address is loaded before the
 * read in this source and after it in the original (the original's first
 * read-back looks like a copy of the loop's test with base + 202 folded to
 * a pool word). */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;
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
    Work *work = &DebugMonitorWork;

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
            DebugMonitorReadback.bits = *(vu16 *)address;
            if (DebugMonitorReadback.bits != THUMB_BREAKPOINT) {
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
