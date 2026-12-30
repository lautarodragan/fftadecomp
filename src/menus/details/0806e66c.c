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
extern u32 ResolveRow(void *,int);
extern int SignedRemainder(int,int);
extern void CopyTiles(const void *,void *,u32);
extern void DrawText(void *,void *,const void *,u32,u32);
extern u32 TextWidth(const void *);
extern void ClearTiles(void *,u32);
extern void DrawNumber(void *,void *,u32,u32,u32);
extern u32 RecordPalette(u32);
extern u32 RecordProperty(u32,u32);
extern u32 RecordDetail(u32,u32);
extern const void *gSpecialLabel;
extern void SetRowPalette(void *,u32,u32,u32);
void RenderRecordDetailRow(u8 *panel,u32 identifier,u32 number_a,u32 number_b,u32 mode,u32 row,u32 style)
{
 u16 icon[64];
 u16 record_id=identifier;
 u8 value_a=number_a;
 u8 value_b=number_b;
 int detail_mode=(u8)mode;
 u16 row_index=row;
 u8 text_style=style;
 u16 selected;
 u8 *buffer;
 struct RecordDefinition *record;
 u16 used;
 u8 *number_buffer;
 register u8 **cell asm("r9");
 u8 *panel_view;
 register u32 scaled asm("r0");
 u8 *display;
 /* Preserve the actual incoming panel value across icon decoding and the
  * later row-palette call; keep the original formal, not a new hard-reg copy. */
 asm("" : "+r" (panel));
 DecodeIcon(icon,record_id);
 selected=ResolveRow(panel,(s8)row_index);
 scaled=SignedRemainder(selected,panel[22]+1);
 panel_view=panel;
 asm("" : "+r" (panel_view));
 scaled=(u32)(scaled*panel_view[21])<<17;
 display=gDisplay;
 scaled >>= 16;
 {
  register u32 tile_origin asm("r3")=*(u16 *)(panel_view+28);
  /* Original H28 is a separate initialized short-lived value, not the base. */
  asm("" : "+r" (tile_origin));
  buffer=*(u8 **)(display+16)+32*(scaled+tile_origin);
 }
 CopyTiles(icon,buffer,64);
 {
  register u8 **first_cell asm("r4")=&gMenuRoot;
  /* Actual short first-root value and long retained root cell. */
  cell=first_cell;
  DrawText(*first_cell+0x39f4,buffer+128,gNames[({
  struct RecordDefinition *table=gRecords;
  /* The native table base is defined before scaling the actual record ID.
   * Keep this inside the real name argument, after the names-table base. */
  {
   u32 ordinal=record_id;
   {
    u32 byte_offset=ordinal<<5;
    byte_offset+=(u32)table;
    record=(struct RecordDefinition *)byte_offset;
   }
  }
  record->name;
 })],text_style,1);
 }
 used=TextWidth(gNames[record->name])+2;
 ClearTiles(buffer+64*used,(u16)(2*(13-used)));
 {
  u32 number_offset=832;
  /* Real byte displacement, ending when the number buffer is formed. */
  number_buffer=buffer+number_offset;
 }
 ClearTiles(number_buffer,4);
 if(RecordProperty(record_id,3)!=30){
  register u8 **active_cell asm("r1")=cell;
  {
   u8 *root=*active_cell;
   register u32 font_offset asm("r2")=0x39f4;
   /* Native context offset is consumed before R2 becomes the number. */
   asm("" : "+r" (font_offset));
   DrawNumber(root+font_offset,number_buffer,value_a,2,text_style);
  }
 } else {
  register u8 **active_cell asm("r3")=cell;
  {
   u8 *root=*active_cell;
   u32 font_offset=0x39f4;
   DrawText(root+font_offset,number_buffer,gSpecialLabel,text_style,({
    u32 reset=1;
    reset;
   }));
  }
 }
 DrawNumber(gMenuRoot+0x39f4,buffer+1024,value_b,2,text_style);
 switch(detail_mode){
 case 0:
  break;
 case 1: {
  u32 detail=RecordDetail(gMenuRoot[0x4bfb],record_id);
  DrawNumber(gMenuRoot+0x39f4,buffer+1152,detail,6,text_style);
  break;
 }
 case 2:
  DrawNumber(gMenuRoot+0x39f4,buffer+1152,gRecords[record_id].detail,6,text_style);
  break;
 default:
  break;
 }
 SetRowPalette(panel,(u8)row_index,(u8)selected,(u8)(RecordPalette(record_id)+13));
}
