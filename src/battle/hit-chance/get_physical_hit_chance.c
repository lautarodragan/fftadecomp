/* 0x0812C7F4 GetPhysicalHitChance */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
extern u8 CanEvade(void *target);
extern u8 CheckTargetFacing(void *target, s8 x, s8 y);
extern u8 AvoidsByReaction(void *target, u16 ability, u8 mode);
extern int GetEvasion(void *target);
extern int GetAttackSide(s8 sourceX, s8 sourceY, s8 targetX, s8 targetY, s8 targetHeight);
extern int GetStatusEvasion(void *source, void *target);
extern int GetEvasionCutBySupport(void *source);
extern int LimitEvasion(int value);
extern s8 gFacingDivisors[];

int GetPhysicalHitChance(void *source, void *target, u16 ability,
    u8 sourceX, u8 sourceY, u8 targetX, u8 targetY, u8 targetHeight,
    int enableAbilityGate, u8 abilityMode)
{
    int avoidance;
    if (!CanEvade(target))
        return 100;
    if (enableAbilityGate != 0 &&
        CheckTargetFacing(target, (s8)targetX, (s8)targetY) &&
        AvoidsByReaction(target, ability, abilityMode))
        return 0;
    avoidance = GetEvasion(target);
    avoidance /= gFacingDivisors[GetAttackSide((s8)sourceX,
        (s8)sourceY, (s8)targetX, (s8)targetY, (s8)targetHeight)];
    avoidance += GetStatusEvasion(source, target);
    avoidance += GetEvasionCutBySupport(source);
    avoidance = LimitEvasion(avoidance);
    return 100 - avoidance;
}
