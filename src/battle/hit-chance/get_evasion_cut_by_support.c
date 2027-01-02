/* 0x0812C610 GetEvasionCutBySupport */
/* Method-local interface declarations from the frozen build. */
typedef unsigned char u8;
extern u8 ReadAbilitySlotBValue(const u8 *unit);


int GetEvasionCutBySupport(const u8 *unit);
int GetEvasionCutBySupport(const u8 *unit)
{
    u8 value = ReadAbilitySlotBValue(unit);
    if (value == 13)
        return -50;
    if (value == 4)
        return -15;
    return 0;
}
