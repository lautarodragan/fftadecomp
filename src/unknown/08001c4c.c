#include "ffta/unsigned_types.h"

/* Next free OAM slot of each display bank, and the active bank. */
extern u32 data_03000020[2];
extern volatile u8 data_03000028;

/* Set the active 128-entry OAM bank's next free slot. */
void SetOamBank128Index(u32 next_index)
{
    data_03000020[data_03000028] = next_index;
}
