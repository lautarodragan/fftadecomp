/* 0x0812B340 SetUpNameEntryLayers */
typedef unsigned int u32;
extern void SetUpBackground(u32,u32,u32,u32,u32,void *,void *);

void SetUpNameEntryLayers(void);
void SetUpNameEntryLayers(void)
{
    SetUpBackground(2,1,0,208,0,(void *)0x06008000,(void *)0x0600e000);
    SetUpBackground(3,1,1,208,0,(void *)0x06008000,(void *)0x06005000);
}
