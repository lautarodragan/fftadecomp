typedef unsigned char u8;
typedef signed short s16;
void UpdateThreeRowScrollFlags(u8 *request,u8 *view)
{
 u8 *scroll=*(u8 **)(view+4);
 if(scroll[26]!=0) {
  unsigned flags=request[16];
  unsigned updated=4;
  updated|=flags;
  request[16]=updated;
 }
 else request[16]&=251;
 scroll=*(u8 **)(view+4);
 if(scroll[26]==*(s16 *)(scroll+24)-3) request[16]&=247;
 else {
  unsigned flags=request[16];
  unsigned updated=8;
  updated|=flags;
  request[16]=updated;
 }
}
