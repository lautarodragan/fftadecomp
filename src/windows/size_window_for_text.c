/* 0x08013B50 SizeWindowForText */
#include "ffta/unsigned_types.h"
struct RequestBytePair { u8 unaccessed_00[2]; u8 first; u8 second; u16 unaccessed_04; u16 selector; };
typedef char SelectorOffset[(u32)&(((struct RequestBytePair *)0)->selector)==6?1:-1];
/* Caller-provided values and consumed results; callee internals remain opaque. */
extern u32 GetWindowWidthForText(u32,u32);
extern u32 GetWindowHeightForText(u32,u32);
extern u32 CountWindowTextTiles(u32,u32,u32);
u16 SizeWindowForText(struct RequestBytePair *request)
{
    request->first=GetWindowWidthForText(request->first,request->selector);
    request->second=GetWindowHeightForText(request->second,request->selector);
    return CountWindowTextTiles(request->first,request->second,request->selector);
}
