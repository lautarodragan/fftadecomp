#define ADDRESS_03002890 0x03002890
#define ADDRESS_030028A0 0x030028a0
#define ADDRESS_03002B50 0x03002b50
#define ADDRESS_03002B68 0x03002b68

typedef unsigned char u8;typedef unsigned short u16;
struct RuntimeMode {u8 mode;u8 unknown1[293];u16 value294;};
void CpuSet(const u16 *,u16 *,unsigned int) __asm__("RetailCall_0814186c");
void CoreFrontier_00005028(void)
{
    u16 first_zero,second_zero;
    u16 *first_buffer,*second_buffer;
    unsigned int value;
    struct RuntimeMode *mode;
    unsigned int clear_zero;
    unsigned int offset;
    u16 *destination;
    u16 *reset=(u16 *)ADDRESS_03002B68;
    /* Native materializes this real address before defining the zero value. */
    value=0;
    *reset=value;
    mode=(struct RuntimeMode *)ADDRESS_030028A0;
    if(mode->mode!=8)value=5;
    /* Native retains a defined 294-byte offset in r3 and stores via r0. */
    offset=294;
    destination=(u16 *)((u8 *)mode+offset);
    /* Native keeps this defined zero in r5 across all four halfword stores
     * and both real BIOS calls, beginning before the mode-value store. */
    clear_zero=0;
    *destination=value;
    first_buffer=(u16 *)ADDRESS_03002890;
    *first_buffer=clear_zero;
    second_buffer=(u16 *)ADDRESS_03002B50;
    *second_buffer=clear_zero;
    first_zero=clear_zero;
    CpuSet(&first_zero,first_buffer+1,0x01000006);
    second_zero=clear_zero;
    CpuSet(&second_zero,second_buffer+1,0x01000006);
}
