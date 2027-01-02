/* 0x0812C670 LimitEvasion */
typedef signed int s32;
/* Battle avoidance uses the original inclusive5..95 result,with guard94. */
s32 LimitEvasion(s32 value);
s32 LimitEvasion(s32 value)
{
    if (value <= 4)
        value = 5;
    else if (value > 94)
        value = 95;
    return value;
}
