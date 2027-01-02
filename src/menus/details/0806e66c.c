typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
extern u8 *gMenuRoot;
extern u8 gDisplay[];
/* Native item definition: 32-byte row, name H0 and detail H6. */
struct RecordDefinition { u16 name; u8 unknown02[4]; u16 detail; u8 unknown08[24]; };
typedef char record_stride[sizeof(struct RecordDefinition)==32?1:-1];
typedef char record_detail_offset[(u32)&((struct RecordDefinition*)0)->detail==6?1:-1];
extern struct RecordDefinition gRecords[];
extern const void *gNames[];
extern void DecodeIcon(void *,u32);
extern u32 GetListIndex(void *,int);
extern int SignedRemainder(int,int);
extern void CopyTiles(const void *,void *,u32);
extern void DrawTextLine(void *,void *,const void *,u32,u32);
extern u32 GetTextWidthInTiles(const void *);
extern void ClearTextTiles(void *,u32);
extern void DrawNumber(void *,void *,u32,u32,u32);
extern u32 RecordPalette(u32);
extern u32 RecordProperty(u32,u32);
extern u32 RecordDetail(u32,u32);
extern const void *gSpecialLabel;
extern void SetRowPalette(void *,u32,u32,u32);
struct DisplayBuffers { u8 unknown00[16]; u8 *pixels; };
#define DISPLAY_BUFFERS ((struct DisplayBuffers *)gDisplay)
#define TEXT_CONTEXT (gMenuRoot+0x39f4)

void RenderRecordDetailRow(u8 *panel,u16 record_id,u8 value_a,u8 value_b,u8 mode,u16 row,u8 style)
{
 u16 icon[64];
 u16 selected;
 u16 tile;
 u16 used;
 u8 *buffer;

 DecodeIcon(icon,record_id);
 selected=GetListIndex(panel,(s8)row);
 tile=SignedRemainder(selected,panel[22]+1)*panel[21]*2;
 buffer=DISPLAY_BUFFERS->pixels+32*(tile+*(u16 *)(panel+28));
 CopyTiles(icon,buffer,64);
 DrawTextLine(TEXT_CONTEXT,buffer+128,gNames[gRecords[record_id].name],style,1);
 used=GetTextWidthInTiles(gNames[gRecords[record_id].name])+2;
 ClearTextTiles(buffer+64*used,(u16)(2*(13-used)));
 ClearTextTiles(buffer+832,4);
 if (RecordProperty(record_id,3)!=30)
  DrawNumber(TEXT_CONTEXT,buffer+832,value_a,2,style);
 else
  DrawTextLine(TEXT_CONTEXT,buffer+832,gSpecialLabel,style,1);
 DrawNumber(TEXT_CONTEXT,buffer+1024,value_b,2,style);
 switch (mode) {
 case 0:
  break;
 case 1:
  DrawNumber(TEXT_CONTEXT,buffer+1152,RecordDetail(gMenuRoot[0x4bfb],record_id),6,style);
  break;
 case 2:
  DrawNumber(TEXT_CONTEXT,buffer+1152,gRecords[record_id].detail,6,style);
  break;
 }
 SetRowPalette(panel,(u8)row,(u8)selected,(u8)(RecordPalette(record_id)+13));
}
