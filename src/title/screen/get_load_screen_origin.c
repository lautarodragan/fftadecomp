/* 0x08137B14 GetLoadScreenOrigin */
#define ADDRESS_0300284C 0x0300284c
typedef unsigned char u8;

u8 GetLoadScreenOrigin(void)
{
    return *(u8 *)ADDRESS_0300284C;
}
