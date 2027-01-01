typedef unsigned char u8;
typedef unsigned int u32;

/* Next free OAM slot of each display bank, and the active bank. */
extern u32 data_03000020[2];
extern volatile u8 data_03000028;

/* Read the active 128-entry OAM bank's next free slot. */
u32 GetOamBank128Index(void)
{
    return data_03000020[data_03000028];
}
