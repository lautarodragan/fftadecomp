#include "ffta/unsigned_types.h"
extern u32 CopyText(u8 *, const u8 *);
void ConcatenateThreeEncodedText(u8 *, const u8 *, const u8 *, const u8 *) asm("CoreRegion_00038D10");
void ConcatenateThreeEncodedText(u8 *out, const u8 *a, const u8 *b, const u8 *c)
{
    out += (u16)CopyText(out, a);
    out += (u16)CopyText(out, b);
    CopyText(out, c);
}
