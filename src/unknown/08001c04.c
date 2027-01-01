#include "ffta/unsigned_types.h"

/* Next free OAM slot of each display bank, and the active bank. */
extern u32 data_03003168[2];
extern volatile u8 data_03002F58;

/* Read the active 16-entry OAM bank's next free slot. */
u32 GetOamBank16Index(void)
{
    return data_03003168[data_03002F58];
}
