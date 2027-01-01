typedef unsigned char u8;

extern u8 data_02015738[];

/* Sets bit 6 of byte +0xAE of the 0x02015738 battle workspace. */
void SetBattleWorkFlagSix(void) __asm__("CoreConsumer_000C7378");
void SetBattleWorkFlagSix(void)
{
    data_02015738[174] |= 64;
}
