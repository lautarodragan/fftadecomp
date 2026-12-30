#define ADDRESS_02015738 0x02015738
typedef unsigned char u8;
typedef unsigned int u32;

void SetBattleWorkFlagSix(void) __asm__("CoreConsumer_000C7378");
void SetBattleWorkFlagSix(void)
{
    u8 *region = (u8 *)ADDRESS_02015738;
    u32 current_flags;
    u32 changed_flags;
    /* Retain the native base literal plus ADD174; a defined read/write operand
     * constrains address formation and emits no instructions or memory effects. */
    __asm__("" : "+r"(region));
    current_flags = region[174];
    changed_flags = 64;
    changed_flags |= current_flags;
    region[174] = (u8)changed_flags;
}
