/* 0x08018A0C EraseCaptionBar */
typedef unsigned char u8;
typedef unsigned int u32;
extern u8 *gCaption;
extern u32 UpdateCaptionBar(void *);
u32 EraseCaptionBar(void);
u32 EraseCaptionBar(void)
{
    return (u8)UpdateCaptionBar(gCaption+20);
}
