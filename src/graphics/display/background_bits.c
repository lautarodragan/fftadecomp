/* 0x080035A8 GetBackgroundDisplayBit */
/* 0x080035D0 GetFirstBlendTargetBit */
/* 0x080035F8 GetFirstBlendTargetBit2 */
#include "ffta/unsigned_types.h"

extern void memcpy(void *destination, const void *source, u32 length);

#if defined(DISPLAY_TABLE_HIGH_BITS)
#define TABLE_GETTER_NAME GetBackgroundDisplayBit
#define TABLE_ADDRESS 0x08149550
#elif defined(DISPLAY_TABLE_LOW_BITS_A)
#define TABLE_GETTER_NAME GetFirstBlendTargetBit
#define TABLE_ADDRESS 0x08149558
#elif defined(DISPLAY_TABLE_LOW_BITS_B)
#define TABLE_GETTER_NAME GetFirstBlendTargetBit2
#define TABLE_ADDRESS 0x08149558
#else
#error Select one display-shadow table getter
#endif

/* The retail getter copies four masks to the stack before indexing them. */
u16 TABLE_GETTER_NAME(u8 index)
{
    u16 masks[4];
    memcpy(masks, (const void *)TABLE_ADDRESS, 8);
    return masks[index];
}
