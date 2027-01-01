typedef unsigned char u8;
typedef unsigned int u32;

extern u8 data_02015738[];

/* Bit 1 of byte +0xAE of the 0x02015738 battle workspace. */
u32 GetBattleWorkFlagOne(void) __asm__("CoreConsumer_000C72E4");
u32 GetBattleWorkFlagOne(void)
{
    return (data_02015738[174] >> 1) & 1;
}
