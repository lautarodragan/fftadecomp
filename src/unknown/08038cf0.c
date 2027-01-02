#include "ffta/unsigned_types.h"
extern u32 CopyText(u8 *, const u8 *);
void ConcatenateTwoEncodedText(u8 *, const u8 *, const u8 *) asm("CoreRegion_00038CF0");
void ConcatenateTwoEncodedText(u8 *out, const u8 *a, const u8 *b)
{
    out += (u16)CopyText(out, a);
    CopyText(out, b);
}
