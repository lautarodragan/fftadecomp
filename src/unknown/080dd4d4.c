typedef unsigned short u16;typedef signed short s16;typedef unsigned int u32;
int RemainingBand43_000DD4D4(void *record)
{
 u32 flags=*(u16*)((char*)record+12);
 u32 value;
 u32 bit=1;
 int signed_value;
 bit &= flags;
 value=32767;
 if(bit)value=*(u16*)((char*)record+30);
 signed_value=(s16)value;
 if(signed_value==32767) {
  bit=2;bit &= (u16)flags;value=signed_value;
  if(bit)value=*(u16*)((char*)record+32);
 }
 return (s16)value;
}
