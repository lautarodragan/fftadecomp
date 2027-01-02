/* 0x0801624C WriteCharacterName */
#include "ffta/unsigned_types.h"
extern const u8 * const NativeReferenceTextTable[];
extern u32 CopyText(u8 *,const u8 *);
u16 WriteCharacterName(u8 *,u8);
u16 WriteCharacterName(u8 *destination, u8 selector)
{
    return CopyText(destination, NativeReferenceTextTable[selector]);
}
