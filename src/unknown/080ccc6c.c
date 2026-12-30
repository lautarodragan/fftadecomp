typedef unsigned char u8;
typedef unsigned int u32;

extern u32 UnsignedDivide(u32 dividend, u32 divisor);

/* Scale the tens count of byte +9 by byte +0xf0, capping at 99999. */
u32 CalculateUnitByteAmount(const u8 *unit)
{
    u32 factor;
    u32 multiplier;
    u32 amount;

    factor = (u8)UnsignedDivide(unit[9], 10) * 2 + 1;
    multiplier = (u32)unit[0xf0] * 1000;
    amount = factor * multiplier;
    if (amount > 99999)
        amount = 99999;
    return amount;
}
