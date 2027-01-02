#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/08FE1638.c; SHA256 c211a50ee3ed83e8f1592a40d54324581f87b82780771bb6fd7021da4e8d3059; original notices retained. Local adaptation: hex dump removed from a comment. */
#include "abi/upstream/shubshub/headers-abf21d825bd8/debug_monitor.h"

/* Complete [0x08FE1638, 0x08FE176A): 306 bytes, 141 instructions, two
 * alignment halfwords and five literal words.
 */

/* GDB's shifted_reg_val (gdb/arm-tdep.c; the same text from GDB 4.18 to
 * 6.0): the value of a data-processing instruction's shifted-register
 * operand, which the monitor's ARM single step GetNextArmAddress (calls at
 * 0x08FE1D00 and 0x08FE1E20) uses to predict where a step lands.  GDB's
 * carry and status_reg parameters are gone: the carry comes from the saved
 * CPSR.  The register reads are two copies of read_register
 * (0x08FE1660-0x08FE169A, 0x08FE16BE-0x08FE16FA; see debug_monitor.h).  The
 * RRX carry read calls read_status_register: the shifted value is computed before
 * the CPSR test (0x08FE1744) and both arms assign the result (0x08FE1758,
 * 0x08FE1760), the expansion of `x | (c ? 0x80000000 : 0)` when c has side
 * effects.  A plain read of the CPSR word gives `x; if (c) x |= 0x80000000`
 * with one arm.  The fields are extracted with GDB's bits(); the bit 4
 * tests are masks (`inst & 0x10` at 0x08FE164A-0x08FE164C), not GDB's
 * bit(), which shifts first. */
#define submask(x) ((1L << ((x) + 1)) - 1)
#define bits(obj, st, fn) (((obj) >> (st)) & submask((fn) - (st)))
#define FLAG_C 0x20000000

u32 GetShiftedRegister(u32 inst, u32 pc_val)
{
    u32 res, shift;
    u32 shifttype = bits(inst, 5, 6);
    int rm = bits(inst, 0, 3);

    if (inst & 0x10) {
        int rs = bits(inst, 8, 11);

        shift = rs == 15 ? pc_val + 8 : read_register(rs);
        shift &= 0xFF;
    } else {
        shift = bits(inst, 7, 11);
    }

    res = (rm == 15
           ? (pc_val + ((inst & 0x10) ? 12 : 8))
           : read_register(rm));

    switch (shifttype) {
    case 0: /* LSL */
        res = shift >= 32 ? 0 : res << shift;
        break;
    case 1: /* LSR */
        res = shift >= 32 ? 0 : res >> shift;
        break;
    case 2: /* ASR */
        if (shift >= 32)
            shift = 31;
        res = ((res & 0x80000000)
               ? ~((~res) >> shift) : res >> shift);
        break;
    case 3: /* ROR/RRX */
        shift &= 31;
        if (shift == 0)
            res = (res >> 1) | ((read_status_register() & FLAG_C) ? 0x80000000 : 0);
#ifdef BUGFIX
        else
            res = (res >> shift) | (res << (32 - shift));
#endif
        /* BUG: a rotate by a nonzero amount returns the operand unrotated:
         * the test at 0x08FE1740 branches straight to the return at
         * 0x08FE1762.  GDB rotates here, so stepping over a PC write whose
         * operand is `Rm, ROR #n` predicts the wrong next PC.  See
         * docs/bugs/08FE1638/. */
        break;
    }
    return res;
}
