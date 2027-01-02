typedef unsigned char u8;
typedef unsigned short u16;
extern u16 CopyText(u8 *output,const u8 *source);
/* Each copy terminates its own segment. Advance by its actual LOW16 byte count
 * before the next copy; encoded token pairs remain the helper's responsibility.
 * The fourth result is ignored, as in the original void-return frame. */
void AppendFourEncodedTextSegments(u8*,const u8*,const u8*,const u8*,const u8*) asm("CoreRegion_00038D40");
void AppendFourEncodedTextSegments(u8 *output,const u8 *first,const u8 *second,const u8 *third,const u8 *fourth)
{
    output+=CopyText(output,first);
    output+=CopyText(output,second);
    output+=CopyText(output,third);
    CopyText(output,fourth);
}
