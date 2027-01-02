/* 0x08013404 SetDialogCallbacks */
typedef unsigned int u32;
typedef unsigned char u8;
extern u8 *gDialog;

void SetDialogCallbacks(u32 first,u32 second)
{
 u8 *context=gDialog;
 *(u32 *)(context+1868)=first;
 *(u32 *)(context+1872)=second;
}
