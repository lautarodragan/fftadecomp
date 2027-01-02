/* 0x081417E8 GetPlayingMusic */
#define ADDRESS_020084D4 0x020084d4
extern unsigned char IsMusicPlaying(void);

unsigned short GetPlayingMusic(void)
{
    unsigned short result;
    if (IsMusicPlaying())
        result = *(unsigned short *)ADDRESS_020084D4;
    else
        result = 0xffff;
    return result;
}
