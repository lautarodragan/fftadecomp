typedef unsigned char u8;typedef signed char s8;typedef unsigned short u16;typedef signed short s16;typedef unsigned int u32;
extern u32 record_flag(void*,u8);
int RemainingBand43_000DC4E0(void *record,u8 *descriptor)
{
 u8 i;
 if((u8)(descriptor[8]+1)<=1)return 1;
 for(i=0;i<(s8)descriptor[8];i++) {
  u32 value=0;
  u8 *cursor;u32 selector;
  cursor=descriptor+9;
  cursor+=i;selector=*cursor;
  {
   u32 flags;
   if(selector==0) {
    flags=*(u16*)((char*)record+12);
    if(flags&1) {value=*(u16*)((char*)record+30);goto value_ready;}
   } else if(selector==1)flags=*(u16*)((char*)record+12);
   else goto next_item;
   {u32 bit=2;
bit &= flags;
    if(bit)value=*(u16*)((char*)record+32);
   }
  }
 value_ready: {
  int signed_value=(s16)value;
  if(signed_value>0)return 1;
  if(signed_value<0) {if((u8)record_flag(record,5))return -1;}
  else return 0;
 }
 next_item:;
 }
 return 1;
}
