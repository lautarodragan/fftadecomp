/* 0x08141520 PlaySoundOnOwnPlayer */
#define ADDRESS_020084D8 0x020084d8

typedef unsigned char u8;
typedef unsigned short u16;
extern void m4aSongNumStart(u16 index);

/* Preserve the real lower service; the wider meaning of flag bit one is unknown. */
void PlaySoundOnOwnPlayer(u16 index);
void PlaySoundOnOwnPlayer(u16 index)
{
    if ((*(u8 *)ADDRESS_020084D8 & 2) != 0)
        m4aSongNumStart(index);
}
