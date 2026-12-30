/* func_08FE1810: [0x08FE1810, 0x08FE18F0), 224 bytes (pool and the
 * 15-entry jump table included); candidate that is exact when linked at
 * the debug monitor's run address 0x09FE3810 (ROM + 0x01002000; see
 * include/abi/upstream/shubshub/headers-abf21d825bd8/debug_monitor.h).
 * The module system links at the ROM address, so the jump table's words
 * come out 0x01002000 low and the module cannot be selected yet.
 * Verify with: agbcc -O2 -mthumb-interwork, ld -Ttext 0x09FE3810 with
 *   .set g_debugMonitorStatus09FE2140, 0x09fe2140
 * and compare the .text with the ROM at 0x08FE1810 (224 bytes).
 *
 * GDB's condition_true for the saved CPSR, as the monitor's single steps
 * use it (func_08FE18F0, and func_08FE1B04 at 0x08FE1B14).  The flags are
 * extracted into locals; Z, V and C are shifted and then masked in a
 * second statement, which keeps combine from knowing they are single bits:
 * LT then stays the generic `x != 0` store flag of `n ^ v` (negs; orrs;
 * lsrs #31) the original has, where one-statement extractions fold it to
 * a plain XOR. */
typedef unsigned int u32;
typedef signed int s32;

extern u32 DebugMonitorStatus __asm__("g_debugMonitorStatus09FE2140");

s32 func_08FE1810(u32 cond)
{
    u32 status = DebugMonitorStatus;
    s32 result = 0;
    u32 z, n, v, c;

    z = status >> 30;
    z &= 1;
    n = status >> 31;
    v = status >> 28;
    v &= 1;
    c = status >> 29;
    c &= 1;

    switch (cond) {
    case 0: /* EQ */
        result = z;
        break;
    case 1: /* NE */
        result = !z;
        break;
    case 2: /* CS */
        result = c;
        break;
    case 3: /* CC */
        result = !c;
        break;
    case 4: /* MI */
        result = n;
        break;
    case 5: /* PL */
        result = !n;
        break;
    case 6: /* VS */
        result = v;
        break;
    case 7: /* VC */
        result = !v;
        break;
    case 8: /* HI */
        result = c && !z;
        break;
    case 9: /* LS */
        result = !c || z;
        break;
    case 10: /* GE */
        result = n == v;
        break;
    case 11: /* LT */
        result = n != v;
        break;
    case 12: /* GT */
        result = !z && n == v;
        break;
    case 13: /* LE */
        result = z || n != v;
        break;
    case 14: /* AL */
        result = 1;
        break;
    }
    return result;
}
