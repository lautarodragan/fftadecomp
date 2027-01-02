/* PlantNextStep: [0x08FE1EC8, 0x08FE1F04), 60 bytes.  The debug monitor's
 * single step (see include/abi/upstream/shubshub/headers-abf21d825bd8/
 * debug_monitor.h): predicts the address of the instruction after the
 * stopped PC, with the Thumb decoder GetNextThumbAddress when the saved CPSR has
 * the T bit and with the ARM decoder GetNextArmAddress otherwise, and has
 * PlantStepBreakpoint plant the step breakpoint there (an ARM one when the
 * decoder reports ARM state).  Returns whether the breakpoint took.
 *
 * Source shapes the original shows:
 * - the saved registers are read through the block's integer address, so
 *   CSE derives the CPSR slot (0x09FE2140) from the PC slot's pool word
 *   (0x09FE213C) with one add; an array symbol is loaded as its base and
 *   indexed instead;
 * - the predicted address is assigned back to `pc`: the decoders' result
 *   goes through the register that held the PC (adds r2, r0; adds r0, r2). */
typedef unsigned int u32;

#define PC_REGNUM 15
#define PS_REGNUM 16
#define FLAG_T 0x20

#define DEBUG_MONITOR_REGISTERS ((u32 *)0x09FE2100)

extern u32 GetNextThumbAddress(u32 pc, u32 *is_arm);
extern u32 GetNextArmAddress(u32 pc, u32 *is_arm);
extern u32 PlantStepBreakpoint(u32 address, u32 is_arm);

u32 PlantNextStep(void)
{
    u32 is_arm;
    u32 pc = DEBUG_MONITOR_REGISTERS[PC_REGNUM];

    if (DEBUG_MONITOR_REGISTERS[PS_REGNUM] & FLAG_T)
        pc = GetNextThumbAddress(pc, &is_arm);
    else
        pc = GetNextArmAddress(pc, &is_arm);
    return PlantStepBreakpoint(pc, is_arm);
}
