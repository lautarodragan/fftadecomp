/* 0x08009FF8 EndStoryScene_Maybe */
typedef unsigned char u8;
typedef unsigned short u16;
extern u8 GetGameFlag(u16);
extern void SetGameFlag(u16,u16);

void EndStoryScene_Maybe(void);
/* The role of flag543 is unknown; retail clears it only after a LOW8 test. */
static inline u8 InlineGetGameFlag(u16 arg0)
{
    return GetGameFlag(arg0);
}

void EndStoryScene_Maybe(void)
{
    if (InlineGetGameFlag(543))
        SetGameFlag(543, 0);
}
