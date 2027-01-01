typedef unsigned char u8;

extern u8 data_02015738[];
extern void ResetSerialSession(void);

/* Requests a serial session reset once: bits 6 and 7 of byte +0xAE of the
 * 0x02015738 battle workspace. */
void RequestBattleWorkSerialReset(void) __asm__("CoreFrontier_000C738C");
void RequestBattleWorkSerialReset(void)
{
    if ((data_02015738[174] & 128) == 0) {
        data_02015738[174] |= 192;
        ResetSerialSession();
    }
}
