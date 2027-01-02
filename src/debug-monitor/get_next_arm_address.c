/* GetNextArmAddress: [0x08FE1B04, 0x08FE1EC8), 964 bytes (pools and the
 * 16-entry data-processing jump table included), linked at its run address
 * 0x09FE3B04 (ROM + 0x01002000) like 0x08FE1810, because of the jump table.
 * The debug monitor's ARM single step, GDB's arm_get_next_pc
 * (gdb/arm-tdep.c) restructured as an if-chain: B/BL (stepping over BL when
 * flags bit 2 is set), BX, LDM and LDR into the PC, and data processing with
 * Rd = PC.  Shapes the original shows: the data-processing opcode mask is
 * taken before the if-chain; the register-number mask 15 sits in r4 from the
 * entry on (a local `mask` assigned after `*is_arm = 1`); the LDM bit loop
 * sets i before its bit mask; `*is_arm = !(pc & 1)` (MOVS #1 / BICS; `1 & ~pc`
 * gives MVNS / ANDS).  Notable bugs kept: SBC/RSC add the carry without
 * subtracting one, and an LDR immediate offset is always added (the U bit is
 * ignored).
 *
 * Register choice: the original keeps the PC in r5 and the instruction in r6,
 * i.e. global-alloc places `pc` before `insn`.  With a single shared
 * `pc += 4` tail `pc` has 30 references against the instruction's 42
 * (priority 4444 against 6862) and loses; each arm that finds no PC write
 * returning `pc += 4; return pc;` itself adds the references that put `pc`
 * first.  jump2 cross-jumps those copies into the one tail before the
 * return, so the layout is the original's.  The bytes do not single out
 * which arms return inline: any three or more of the seven exits do, as
 * long as one exit still reaches the shared tail (here the failed
 * condition). */
#include "abi/upstream/shubshub/headers-abf21d825bd8/debug_monitor.h"

extern s32 func_08FE1810(u32 cond);
extern u32 func_08FE1638(u32 inst, u32 pc_val);

#define bits(obj, st, fn) (((obj) >> (st)) & ((1L << ((fn) - (st) + 1)) - 1))

u32 GetNextArmAddress(u32 pc, u32 *is_arm)
{
    u32 insn = *(u32 *)pc;
    u32 op;
    u32 mask;

    *is_arm = 1;
    mask = 15;
    if (func_08FE1810(insn >> 28)) {
        op = insn & 0x0DE00000;
        if ((insn & 0x0E000000) == 0x0A000000) {
            /* B, BL */
            if ((DBG_FLAGS & 4) && (insn & 0x01000000)) {
                pc += 4;
                return pc;
            }
            {
                u32 offset = (insn & 0x00FFFFFF) ^ 0x00800000;

                pc = ((offset + 0xFF800000) << 2) + pc + 8;
            }
        } else if ((insn & 0x0FFFFFF0) == 0x012FFF10) {
            /* BX Rm */
            pc = read_register(insn & mask);
            if ((insn & 15) == 15)
                pc += 4;
            *is_arm = !(pc & 1);
        } else if ((insn & 0x0E100000) == 0x08100000) {
            /* LDM with the PC in the list */
            s32 offset;
            u32 base;

            if (!(insn & 0x8000)) {
                pc += 4;
                return pc;
            }
            offset = (insn & 0x00800000) ? 4 : -4;
            base = read_register((insn >> 16) & mask);
            if (insn & 0x01000000)
                base += offset;
            if (insn & 0x00800000) {
                u32 i;
                u32 bit;

                for (i = 0, bit = 1; i <= 15; i++) {
                    if (insn & bit)
                        base += 4;
                    bit <<= 1;
                }
            }
            pc = *(u32 *)base;
        } else if ((insn & 0x0C100000) == 0x04100000) {
            /* LDR into the PC */
            u32 rn;
            u32 base;

            if (bits(insn, 12, 15) != 15) {
                pc += 4;
                return pc;
            }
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
                && op != 0x1800000 && op != 0x1A00000 && op != 0x1C00000 && op != 0x1E00000) {
                pc += 4;
                return pc;
            }
            if (bits(insn, 12, 15) != 15) {
                pc += 4;
                return pc;
            }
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
                pc += 4;
                return pc;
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
    }
    pc += 4;
    return pc;
}
