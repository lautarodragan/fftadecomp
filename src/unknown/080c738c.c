#define ADDRESS_02015738 0x02015738

typedef unsigned char u8;
typedef unsigned int u32;
extern void ResetSerialSession(void);


void RequestBattleWorkSerialReset(void) __asm__("CoreFrontier_000C738C");
void RequestBattleWorkSerialReset(void)
{
    u8 *region = (u8 *)ADDRESS_02015738;
    u8 *flags_address;
    u32 current_flags;
    register u32 masked_flags __asm__("r0");
    /* Preserve the native R0 base followed by the R2 field-address lifetime. */
    __asm__("" : "+r"(region));
    flags_address = region + 174;
    current_flags = *flags_address;
    masked_flags = 128;
    masked_flags &= current_flags;
    if (masked_flags == 0) {
        masked_flags = 192;
        masked_flags |= current_flags;
        *flags_address = (u8)masked_flags;
        ResetSerialSession();
    }
}
