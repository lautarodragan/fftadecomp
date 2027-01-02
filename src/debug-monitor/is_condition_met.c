/* IsConditionMet: [0x08FE1810, 0x08FE18F0), 224 bytes, pool and the
 * 15-entry jump table included.  Linked at the debug monitor's run address
 * 0x09FE3810 (ROM + 0x01002000; the module's link_address, see
 * include/abi/upstream/shubshub/headers-abf21d825bd8/debug_monitor.h): the
 * jump table holds run addresses.
 *
 * GDB's condition_true for the saved CPSR, as the monitor's single steps
 * use it (GetNextThumbAddress, and GetNextArmAddress at 0x08FE1B14); conditions
 * above AL return 0.  The flags are extracted into locals; Z, V and C are
 * shifted and then masked in a second statement, which keeps combine from
 * knowing they are single bits: LT then stays the generic `x != 0` store
 * flag of `n ^ v` (negs; orrs; lsrs #31) the original has, where
 * one-statement extractions fold it to a plain XOR. */
typedef unsigned int u32;
typedef signed int s32;

extern u32 DebugMonitorStatus __asm__("g_debugMonitorStatus09FE2140");

s32 IsConditionMet(u32 cond)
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
