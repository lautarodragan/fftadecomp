#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/08FE18F0.c; SHA256 a9fce474bff73fff687f6907a55f458ec05fd5b0739b8d18d1e615f0852a9265; original notices retained. Local adaptation: hex dump removed from a comment. */
#include "abi/upstream/shubshub/headers-abf21d825bd8/debug_monitor.h"

extern s32 IsConditionMet(u32 cond);

/* Complete [0x08FE18F0, 0x08FE1B02): 530 bytes, 234 instructions, four
 * alignment halfwords and thirteen literal words.
 */

/* The debug monitor's Thumb single step (see debug_monitor.h), doing the
 * work of GDB's thumb_get_next_pc: returns the address of the instruction
 * that runs after the Thumb instruction at pc, and sets *is_arm when a BX
 * enters ARM state.  PlantNextStep passes the saved PC and hands the result
 * to PlantStepBreakpoint, which plants the step breakpoint there (an ARM one when
 * is_arm is set).  The three register reads are copies of read_register
 * (0x08FE191A-0x08FE195C, 0x08FE1A30-0x08FE1A62 with SP_REGNUM folded in,
 * 0x08FE1AB4-0x08FE1AEE). */
u32 GetNextThumbAddress(u32 pc, u32 *is_arm)
{
    u16 insn = *(u16 *)pc;

    *is_arm = 0;
    if ((insn & 0xFF80) == 0x4700) {
        /* BX Rm */
        u32 rm = (insn >> 3) & 7;
        if (insn & 0x40)
            rm += 8;
        pc = read_register(rm);
        if (rm == 15)
            pc += 4;
        *is_arm = !(pc & 1);
    } else if ((insn & 0xF000) == 0xE000) {
        /* B */
        u32 offset = (insn & 0x7FF) << 1;
        if (offset & 0x800)
            offset |= 0xFFFFF000;
        pc += offset + 4;
    } else if ((insn & 0xF000) == 0xD000) {
        /* B<cond> */
        if (IsConditionMet((insn >> 8) & 0xF)) {
            u32 offset = (insn & 0xFF) << 1;
            if (insn & 0x80)
                offset |= 0xFFFFFE00;
            pc += offset + 4;
        } else
            pc += 2;
    } else if ((insn & 0xF800) == 0xF800) {
        /* The second half of BL; the first half is the halfword before. */
        if (!(DBG_FLAGS & 4)) {
            u16 prefix = *(u16 *)(pc - 2);
            u32 offset = ((prefix & 0x7FF) << 12) + ((insn & 0x7FF) << 1);
            if (offset & 0x400000)
                offset |= 0xFF800000;
            pc += offset + 2;
        } else
            pc += 2;
    } else if ((insn & 0xFE00) == 0xBC00) {
        /* POP with PC in the list: PC is the word above the low registers */
        if (insn & 0x100) {
            u32 sp, bit, i;
            sp = read_register(SP_REGNUM);
            for (i = 0, bit = 1; i < 8; i++) {
                if (insn & bit)
                    sp += 4;
                bit <<= 1;
            }
            pc = *(u32 *)sp;
        } else
            pc += 2;
    } else if ((insn & 0xFF00) == 0x4600) {
        /* MOV Rd, Rm with a high register */
        u32 rd = insn & 7;
        if (insn & 0x80)
            rd += 8;
        if (rd == 15) {
            u32 rm = (insn >> 3) & 7;
            if (insn & 0x40)
                rm += 8;
            pc = read_register(rm);
            /* BUG: for MOV PC, PC (0x46FF) this is the saved r15, the address
             * of the MOV itself, so the step breakpoint replaces the
             * instruction being stepped and the step stops before the MOV
             * runs.  The CPU reads PC as the address + 4, which the BX path
             * above adds (0x08FE195E-0x08FE1962); this path returns the
             * register as read (0x08FE1AE8-0x08FE1AEE).  See
             * docs/bugs/08FE18F0/. */
#ifdef BUGFIX
            if (rm == 15)
                pc += 4;
#endif
        } else
            pc += 2;
    } else
        pc += 2;
    return pc;
}
