#define ADDRESS_0200F428 0x0200F428

typedef unsigned char u8;typedef signed char s8;typedef unsigned short u16;
extern unsigned CountVisibleListRows(void*);extern void mark(void*,int,unsigned,unsigned,unsigned);
void SceneTaskDependency_00052790(void){u8 *root=*(u8 **)ADDRESS_0200F428;u8 *list=root+0xD1C;u8 *cursor=root+0xD3C;u8 i;int selected;i=0;selected=*(s8 *)(cursor+17);for(;(unsigned)i<(u16)CountVisibleListRows(list);i++){if(i==selected)mark(list,i,11,2,(u8)(list[21]-2));else mark(list,(s8)i,255,2,(u8)(list[21]-2));}}
