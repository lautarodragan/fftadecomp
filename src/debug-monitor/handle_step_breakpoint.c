#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/08FE1F04.c; SHA256 6a58163e1c4df1a57ccdf5207cb853518398ca27a259609636b73261f7ab79d0; original notices retained. Local adaptation: hex dump removed from a comment. */
#include "abi/upstream/shubshub/headers-abf21d825bd8/debug_monitor.h"

extern u32 PlantNextStep(void);

/* Complete [0x08FE1F04, 0x08FE1FCC): 200 bytes, 88 instructions, one
 * alignment halfword and five literal words.
 */

/* plausible: Hardware interrupt-master enable. */
#define REG_IME (*(volatile u16 *)0x04000208)

/* The monitor's work area (see debug_monitor.h).  PlantStepBreakpoint plants a
 * step breakpoint: it stores the address at +0xEC and the instruction it
 * replaces at +0xE8, and sets flags bit 0, with bit 1 for a Thumb one.  Bit 3
 * of the flags steps while the PC stays within [+0xE0, +0xE4]; the flags are
 * DBG_FLAGS and +0xB2 is DBG_CMD_ARG.  The halfword at +0xC2 is not known. */
typedef struct {
    u8 unknown_000[0xB2];
    u16 cmd_arg;
    u8 unknown_0B4[0xC2 - 0xB4];
    u16 unknown_0C2;
    u8 unknown_0C4[0xE0 - 0xC4];
    u32 step_start;
    u32 step_end;
    u32 saved_insn;
    u32 bp_address;
    u16 flags;
} Monitor08FE1F04;

extern Monitor08FE1F04 MonitorWorkArea asm("g_debugMonitorWork09FE2000");
#define MONITOR (&MonitorWorkArea)

/* An inlined copy of EndStep (src/08FE1FCC.c): 0x08FE1F9A-0x08FE1FB4
 * repeats 0x08FE1FCC-0x08FE1FE6 instruction for instruction, in the same
 * registers and with the same three pool words.  It addresses the flags as
 * DBG_FLAGS, by number (pool word 0x08FE1FC8), where the rest of this
 * function adds +0xF0 to the work area's base in r2.  EndStep itself,
 * which hand-written Thumb code calls (bl at 0x08FE102E), is the last
 * function of this Thumb run, where agbcc writes the out-of-line copy of an
 * inline function. */
static inline void end_step(void)
{
    if (!(REG_IME & 1))
        REG_IME |= DBG_SAVED_IME;
    DBG_FLAGS = 0;
}

/* The monitor's step breakpoint was hit: put back the instruction it
 * replaced, and when a range step (flags bit 3) is still inside its range,
 * plant the next step breakpoint (PlantNextStep returns nonzero when it
 * did) and let the target run on; otherwise the step ends. */
void HandleStepBreakpoint(void)
{
    Monitor08FE1F04 *m = MONITOR;

    if (m->flags & 1) {
        u32 stop = 1;

        if (m->flags & 2)
            *(u16 *)m->bp_address = m->saved_insn;
        else
            *(u32 *)m->bp_address = m->saved_insn;
        m->flags &= 0xD;
        if (!(m->cmd_arg & 0x8000) && (m->unknown_0C2 & 3)) {
            if (m->flags & 8) {
                u32 pc = DBG_REGS[PC_REGNUM];

                if (m->step_start <= pc && pc <= m->step_end)
                    stop = !PlantNextStep();
            }
            if (!stop)
                return;
        }
        end_step();
    }
}
