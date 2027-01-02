#define ADDRESS_02003CB0 0x02003CB0
#define ADDRESS_083C5744 0x083C5744

typedef unsigned char u8;typedef unsigned short u16;extern u16 *glyph(unsigned,unsigned,unsigned,unsigned);extern void label(unsigned,void*,unsigned,unsigned,unsigned);extern void DecodeDictionaryEntries(void*,void*,unsigned,unsigned);extern void CpuSet(void*,void*,unsigned);
static inline void CopyTiles(void *source, void *destination, unsigned halfwords)
{
    CpuSet(source, destination, halfwords);
}

void CoreScene34_0007BCD8(unsigned category){u8 *scratch=(u8*)ADDRESS_02003CB0;unsigned index;label(8,glyph(8,1,0,2),0x241,5,0xE000);if(category==2){*glyph(8,1,2,2)=0xE245;*glyph(8,1,3,2)=0xE247;index=1;}else if(category==3){*glyph(8,1,2,2)=0xD245;*glyph(8,1,3,2)=0xD247;index=2;}else if(category==5){*glyph(8,1,2,2)=0xE245;*glyph(8,1,3,2)=0xE247;index=3;}else{*glyph(8,1,2,2)=0xD245;*glyph(8,1,3,2)=0xD247;index=0;}DecodeDictionaryEntries((void*)ADDRESS_083C5744,scratch,index,1);{u8 *source=scratch;
CopyTiles(source,(void*)0x0600C820,160);}}
