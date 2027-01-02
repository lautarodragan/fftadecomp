/* 0x08001CD0 SwapSpriteBuffers */
#include "ffta/unsigned_types.h"
#define ADDRESS_03000028 0x03000028

/* Access the active IWRAM OAM bank. */
void SwapSpriteBuffers(void)
{
    *(volatile u8 *)ADDRESS_03000028 ^= 1;
}
