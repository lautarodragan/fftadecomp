typedef unsigned short u16;typedef signed short s16;typedef unsigned int u32;
extern u32 object_id(void*);
void RemainingBand43_000DC224(void *object,u32 x,u32 y,s16 *out_x,s16 *out_y)
{
 u32 raw_x=(u16)x;
 u32 raw_y;
 raw_y=(u16)y;
 if(out_x) {
  int center=16;
  int signed_x=(s16)raw_x;
  center-=signed_x;
  *out_x=center;
 }
 if(out_y) {
  int center=48;
  int signed_y=(s16)raw_y;
  __asm__("" : "+r"(center), "+r"(signed_y));
  *out_y=center-signed_y;
  if((u16)object_id(object)==81)*out_y-=4;
 }
}
