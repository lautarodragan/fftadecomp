typedef unsigned char u8;typedef signed char s8;typedef unsigned short u16;
extern unsigned GetListIndex(void*,int);extern void SetListRowTextPalette(void*,int,unsigned);
void RemainingCore48_00067E48(u8 *panel,u8 row,u8 suppress){unsigned marker=11;if(panel[8]==5){unsigned index=(u16)GetListIndex(panel+80,(s8)row);u8 *root=*(u8 **)panel;unsigned offset=4*index;u8 *entries;u8 *entry;entries=root+0x424;entries+=offset;entry=*(u8 **)entries;if(*(u16 *)(entry+2))marker=10;else if(suppress)return;}SetListRowTextPalette(panel+80,(s8)row,marker);}
