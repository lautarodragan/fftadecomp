/* 0x0801AE00 GetMapNumber */
typedef unsigned short u16;

extern u16 gMapGrid;

/* The global state's wider meaning is unknown; preserve the low-halfword wrap. */
u16 GetMapNumber(void);
u16 GetMapNumber(void)
{
    return (u16)(*(u16 *)(&gMapGrid) + 1);
}
