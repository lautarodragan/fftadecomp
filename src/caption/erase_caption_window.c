/* 0x08018A90 EraseCaptionWindow */
typedef unsigned char u8;
typedef unsigned int u32;
extern u8 *gCaption;
extern u32 UpdateWindow(void *);
u32 EraseCaptionWindow(void);
u32 EraseCaptionWindow(void)
{
    return (u8)UpdateWindow(gCaption+20);
}
