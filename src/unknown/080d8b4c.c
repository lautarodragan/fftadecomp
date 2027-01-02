typedef unsigned char u8;
typedef unsigned int u32;
extern u32 IsCameraMoving(void);

u32 RemainingBand43_000D8B4C(void)
{
    return (u8)IsCameraMoving();
}
