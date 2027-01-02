/* 0x081379C8 StopAllFlyerColors */
typedef unsigned char u8;
struct ContentRange { u8 prefix[28]; u8 range[108]; };
struct ContentRangeSet { u8 prefix[4]; struct ContentRange entries[6]; };
extern void StopFlyerColors(void *range);
void ClearContentRanges(struct ContentRangeSet *set)
{
 u8 index;
 for(index=0;index<6;index++)
  StopFlyerColors(set->entries[index].range);
}
asm(".global StopAllFlyerColors\n.thumb_set StopAllFlyerColors,ClearContentRanges\n");
