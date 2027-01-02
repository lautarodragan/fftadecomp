/* 0x08013380 GetDialogChoice */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
extern u8 ReadSaveByte(u16 index);

/* Preserve the original signed-byte extension, even for low-byte-only callers. */
int GetDialogChoice(void)
{
    return (s8)ReadSaveByte(19);
}
