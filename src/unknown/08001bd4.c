typedef unsigned char u8;
typedef unsigned int u32;

/* Next free OAM slot of each display bank, and the active bank. */
extern u32 data_03002F60[2];
extern volatile u8 data_03002F58;

/* Read the active 32-entry OAM bank's next free slot. */
u32 GetOamBank32Index(void)
{
    return data_03002F60[data_03002F58];
}
