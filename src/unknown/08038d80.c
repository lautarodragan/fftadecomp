#include "ffta/unsigned_types.h"
extern u32 CopyText(u8 *, const u8 *);
void ConcatenateFiveEncodedText(u8 *, const u8 *, const u8 *, const u8 *, const u8 *, const u8 *) asm("CoreRegion_00038D80");
void ConcatenateFiveEncodedText(u8 *out, const u8 *a, const u8 *b, const u8 *c, const u8 *d, const u8 *e)
{
    out += (u16)CopyText(out, a);
    out += (u16)CopyText(out, b);
    out += (u16)CopyText(out, c);
    out += (u16)CopyText(out, d);
    CopyText(out, e);
}
