typedef unsigned char u8;
typedef unsigned short u16;
extern u8 GetGameFlag(u16);
extern void SetGameFlag(u16,u16);

void ConsumeProgressFlag543(void) __asm__("Registered39_00009FF8");
/* The role of flag543 is unknown; retail clears it only after a LOW8 test. */
static inline u8 InlineGetGameFlag(u16 arg0)
{
    return GetGameFlag(arg0);
}

void ConsumeProgressFlag543(void)
{
    if (InlineGetGameFlag(543))
        SetGameFlag(543, 0);
}
