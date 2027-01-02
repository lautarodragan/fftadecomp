typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
extern const u8 resource[];
extern void *make_model(const void*,unsigned,int,int,int,unsigned,unsigned);
extern unsigned f10884(void*,unsigned),SetSpriteDoubleSize(void*,unsigned),SetSpriteVisible(void*,unsigned),SetSpriteRepeatCount(void*,int),SetSpriteFlicker(void*,unsigned),SetSpritePaused(void*,unsigned);
void *RemainingBand43_001021E8(u8 mode,const s16 *point,void **slots)
{
 void *primary;
 u8 i;
 primary=make_model(resource,mode,point[0],(s16)(point[1]+56),point[2],640,12);
 f10884(primary,1);SetSpriteDoubleSize(primary,1);SetSpriteVisible(primary,0);SetSpriteRepeatCount(primary,-1);
 for(i=0;i<4;i++) {
  slots[i]=make_model(resource,mode,point[0],(s16)(point[1]+56),point[2],640,12);
  SetSpriteVisible(slots[i],0);SetSpriteFlicker(slots[i],1);SetSpriteRepeatCount(slots[i],-1);SetSpritePaused(slots[i],1);
 }
 return primary;
}
