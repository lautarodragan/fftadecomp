typedef unsigned char u8;typedef signed char s8;typedef unsigned short u16;typedef short s16;
#define W(p,n) (*(u8 **)((p)+(n)))
extern unsigned gBackground2[];
extern unsigned GetListRowTile(void*,int);extern void ClearTextTiles(void*,unsigned);extern unsigned GetListIndex(void*,int);extern unsigned row_value(void*,int);extern u8 *row_content(void*,void*,unsigned);extern void DrawTextLine(void*,void*,unsigned,unsigned,unsigned);extern void extra(void*,void*,void*,unsigned);
void RemainingCore48_000676F8(u8 *panel,s8 row){u8 *list=panel+80;unsigned style=0;u8 *buffer;unsigned index,value;u8 *content;buffer=(u8 *)gBackground2[4]+32*(u16)GetListRowTile(list,row);ClearTextTiles(buffer,2*list[21]);{unsigned normalized=(u16)GetListIndex(list,row);index=normalized;}if(*(s8 *)(W(panel,152)+index)==0)style=1;value=row_value(panel,(s16)index);content=row_content(panel,buffer,index);DrawTextLine(W(panel,0)+20,content,value,style,1);if(panel[8]==4)extra(panel,W(panel,0)+20,content,index);}
