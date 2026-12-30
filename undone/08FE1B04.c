/* func_08FE1B04: [0x08FE1B04, 0x08FE1EC8), 964 bytes (pools and the
 * 16-entry data-processing jump table included); unmatched candidate
 * (fresh reconstruction, near-miss lane 2026-12-30).  The debug monitor's
 * ARM single step, GDB's arm_get_next_pc (gdb/arm-tdep.c) restructured as
 * an if-chain: B/BL (stepping over BL when flags bit 2 is set), BX, LDM and
 * LDR into the PC, and data processing with Rd = PC.  Like 0x08FE1810 it
 * can only be checked linked at the run address 0x09FE3B04 (ROM +
 * 0x01002000), because of the jump table; linked there with the bindings
 *   .thumb_set func_08FE1810, 0x09fe3811
 *   .thumb_set func_08FE1638, 0x09fe3639
 *   .set g_debugMonitorFlags09FE20F0, 0x09fe20f0
 *   .set g_debugMonitorRegisters09FE2100, 0x09fe2100
 *   .set g_debugMonitorStatus09FE2140, 0x09fe2140
 * it is 964 bytes with 77 halfwords different, all from one register swap
 * (the original keeps the PC in r5 and the instruction in r6).
 * Shapes the original shows: the data-processing opcode mask is taken
 * before the if-chain; the register-number mask 15 sits in r4 from the
 * entry on (a local `mask` assigned after `*is_arm = 1`; plain constants
 * leave it to each use); `*is_arm = 1 & ~pc` (bics); the default is
 * `pc += 4` falling into the return.  Notable bugs kept: SBC/RSC add the
 * carry without subtracting one, and an LDR immediate offset is always
 * added (the U bit is ignored). */
#include "abi/upstream/shubshub/headers-abf21d825bd8/debug_monitor.h"

extern s32 func_08FE1810(u32 cond);
extern u32 func_08FE1638(u32 inst, u32 pc_val);

#define bits(obj, st, fn) (((obj) >> (st)) & ((1L << ((fn) - (st) + 1)) - 1))

u32 func_08FE1B04(u32 pc, u32 *is_arm)
{
    u32 insn = *(u32 *)pc;
    u32 op;
    u32 mask;

    *is_arm = 1;
    mask = 15;
    if (!func_08FE1810(insn >> 28))
        goto next_insn;
    op = insn & 0x0DE00000;
    if ((insn & 0x0E000000) == 0x0A000000) {
        /* B, BL */
        if ((DBG_FLAGS & 4) && (insn & 0x01000000))
            goto next_insn;
        insn &= 0x00FFFFFF;
        insn ^= 0x00800000;
        pc = ((insn + 0xFF800000) << 2) + pc + 8;
    } else if ((insn & 0x0FFFFFF0) == 0x012FFF10) {
        /* BX Rm */
        pc = read_register(insn & mask);
        if ((insn & 15) == 15)
            pc += 4;
        *is_arm = 1 & ~pc;
    } else if ((insn & 0x0E100000) == 0x08100000) {
        /* LDM with the PC in the list */
        s32 offset;
        u32 base;

        if (!(insn & 0x8000))
            goto next_insn;
        offset = (insn & 0x00800000) ? 4 : -4;
        base = read_register((insn >> 16) & mask);
        if (insn & 0x01000000)
            base += offset;
        if (insn & 0x00800000) {
            u32 i;
            u32 mask = 1;

            for (i = 0; i <= 15; i++) {
                if (insn & mask)
                    base += 4;
                mask <<= 1;
            }
        }
        pc = *(u32 *)base;
    } else if ((insn & 0x0C100000) == 0x04100000) {
        /* LDR into the PC */
        u32 rn;
        u32 base;

        if (bits(insn, 12, 15) != 15)
            goto next_insn;
        rn = bits(insn, 16, 19);
        if (rn == 15)
            base = pc + 8;
        else
            base = read_register(rn);
        if (insn & 0x01000000) {
            if (!(insn & 0x02000000)) {
                base += insn & 0xFFF;
            } else {
                u32 offset = func_08FE1638(insn, pc);

                if (insn & 0x00800000)
                    base += offset;
                else
                    base -= offset;
            }
        }
        pc = *(u32 *)base;
    } else {
        u32 c;
        u32 rn;
        u32 operand1;
        u32 operand2;

        if (op != 0x0000000 && op != 0x0200000 && op != 0x0400000 && op != 0x0600000
            && op != 0x0800000 && op != 0x0A00000 && op != 0x0C00000 && op != 0x0E00000
            && op != 0x1000000 && op != 0x1200000 && op != 0x1400000 && op != 0x1600000
            && op != 0x1800000 && op != 0x1A00000 && op != 0x1C00000 && op != 0x1E00000)
            goto next_insn;
        if (bits(insn, 12, 15) != 15)
            goto next_insn;
        c = (DBG_CPSR >> 29) & 1;
        rn = bits(insn, 16, 19);
        if (rn == 15)
            operand1 = pc + 8;
        else
            operand1 = read_register(rn);
        if (insn & 0x02000000) {
            u32 immval = insn & 0xFF;
            u32 rotate = 2 * bits(insn, 8, 11);

            operand2 = (immval >> rotate) | (immval << (32 - rotate));
        } else {
            operand2 = func_08FE1638(insn, pc);
        }
        switch (bits(insn, 21, 24)) {
        case 0x0: /* AND */
            pc = operand1 & operand2;
            break;
        case 0x1: /* EOR */
            pc = operand1 ^ operand2;
            break;
        case 0x2: /* SUB */
            pc = operand1 - operand2;
            break;
        case 0x3: /* RSB */
            pc = operand2 - operand1;
            break;
        case 0x4: /* ADD */
            pc = operand1 + operand2;
            break;
        case 0x5: /* ADC */
            pc = operand1 + operand2 + c;
            break;
        case 0x6: /* SBC */
            pc = operand1 - operand2 + c;
            break;
        case 0x7: /* RSC */
            pc = operand2 - operand1 + c;
            break;
        case 0x8: /* TST */
        case 0x9: /* TEQ */
        case 0xa: /* CMP */
        case 0xb: /* CMN */
            goto next_insn;
        case 0xc: /* ORR */
            pc = operand1 | operand2;
            break;
        case 0xd: /* MOV */
            pc = operand2;
            break;
        case 0xe: /* BIC */
            pc = operand1 & ~operand2;
            break;
        case 0xf: /* MVN */
            pc = ~operand2;
            break;
        }
    }
    return pc;

next_insn:
    pc += 4;
    return pc;
}
