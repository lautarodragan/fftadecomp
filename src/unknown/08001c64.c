#include "ffta/unsigned_types.h"

/* Next free OAM slot of each display bank, and the active bank. */
extern u32 data_03003168[2];
extern volatile u8 data_03002F58;

/* Set the active 16-entry OAM bank's next free slot. */
void SetOamBank16Index(u32 next_index)
{
    data_03003168[data_03002F58] = next_index;
}
