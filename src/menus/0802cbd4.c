typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
struct Unit {u8 unknown0[9];u8 level,experience;u8 unknown11[13];u16 current_hp,max_hp,current_mp,max_mp;u8 unknown32[182];u16 value214;};
struct Panel {u8 unknown0[6];s16 y;u8 unknown8[4];struct Unit *unit;u16 flags;u8 unknown18[6];u8 parts,index;u16 part_bytes;void *graphics,*vram,*overlay;u8 unknown40[768];u16 map[119];u8 unknown1046[274];u8 first_glyphs[128],second_glyphs[128];};
struct Assets {u8 unknown0[20];u8 *map;};
extern void *gCopyBytes,*gClearBytes;
extern u8 gPanelPalette[],gPanelAccent[];
extern const u16 data_083BD948[68], data_083BD78C[119];
extern u8 *gPanelStorage;
extern struct Assets gBackground2;
typedef char FirstGlyphOffset[(u32)&((struct Panel *)0)->first_glyphs==1320?1:-1];
extern u32 HasAlternatePanel(struct Unit *);
extern void ResetAlternatePanel(struct Panel *);
extern const u8 *GetPalette(u32);
extern const u8 *GetSubpalette(u32);
extern void CopyData(void *,const void *,u32,void *);
extern void ClearData(void *,u32,void *);
extern u32 ReadPanelUnitProperty(struct Unit *,u8);
extern void GetPanelMetrics(struct Panel *,struct Unit *,u16 *,u16 *);
extern void BuildMetricGlyphs(void *,u16,u32);
extern void *GetTransferContext(void);
extern void QueueDmaCopy32(void *,const void *,void *,u32);
extern void DrawPanelValue(u16 *,u16,u32,u32);
extern void DrawPanelSmallValue(u16 *,u16,u32,u32);
extern void AddUnitDecoration(u16 *,struct Unit *);
extern void AddPanelDecoration(u16 *);
extern void QueueDmaCopyRows16(void *,const void *,void *,u32,u32,u32,u32);
extern u32 GetUnitGraphicsBytes(struct Unit *);
extern u32 Remainder(u32,u32);
extern u32 Quotient(u32,u32);
extern void *GetUnitOverlay(struct Unit *);
extern void DecodeUnitGraphics(void *,struct Unit *);
extern u32 HasStatusBit15(struct Unit *);
extern u32 GetUnitPaletteId(struct Unit *,u32);
extern void DecodeUnitPalette(void *,u8);
void TaskConstructor45_0002CBD4(struct Panel *panel,u8 flags)
{
 u16 *map=panel->map;
 u16 metrics[2]; /* array: both halves stay in memory, at sp+12 and sp+14 */
 u8 *first_glyphs; /* one variable for both arms, as the original's r5 shows */
 void **copy_slot;
 if((u8)HasAlternatePanel(panel->unit)) {
  u32 palette;
  int count;
  ResetAlternatePanel(panel);
  /* The slot address is kept across the palette callbacks; its contents
   * are read after each of them. */
  copy_slot=&gCopyBytes;
  CopyData(gPanelPalette,GetPalette(10),32,*copy_slot);
  CopyData(gPanelPalette+88,GetSubpalette(23)+24,2,*copy_slot);
  ClearData(map,238,gClearBytes);
  map=panel->map+51;
  CopyData(map,data_083BD948,136,*copy_slot);
  palette=13;
  switch(ReadPanelUnitProperty(panel->unit,1)) {case 20:palette=14;break;case 22:palette=15;break;}
  {
   struct Unit *unit=panel->unit;
   u16 *second_output=&metrics[1];
   u8 *second_glyphs=panel->second_glyphs;
   for(count=0;count<6;count++) map[34+count]=(map[34+count]&0xfff)+(palette<<12);
   first_glyphs=panel->first_glyphs;
   GetPanelMetrics(panel,unit,&metrics[0],second_output);
   BuildMetricGlyphs(first_glyphs,metrics[0],416);
   BuildMetricGlyphs(second_glyphs,*second_output,608);
  }
 } else {
  struct Unit *unit;
  u16 *second_output;
  QueueDmaCopy32(GetTransferContext(),gPanelStorage+0xbdc,(void *)0x06009740,32);
  copy_slot=&gCopyBytes;
  CopyData(gPanelPalette+88,GetPalette(12)+24,2,*copy_slot);
  CopyData(map,data_083BD78C,238,*copy_slot);
  DrawPanelValue(map,panel->unit->current_hp,42,1);
  DrawPanelValue(map,panel->unit->max_hp,46,0);
  DrawPanelValue(map,panel->unit->current_mp,59,1);
  DrawPanelValue(map,panel->unit->max_mp,63,0);
  DrawPanelSmallValue(map,panel->unit->value214,77,1);
  DrawPanelSmallValue(map,panel->unit->level,87,0);
  DrawPanelSmallValue(map,panel->unit->experience,91,0);
  first_glyphs=panel->first_glyphs;
  unit=panel->unit;
  second_output=&metrics[1];
  GetPanelMetrics(panel,unit,&metrics[0],second_output);
  BuildMetricGlyphs(first_glyphs,metrics[0],416);
  BuildMetricGlyphs(panel->second_glyphs,*second_output,608);
  AddUnitDecoration(map,panel->unit);
  if(panel->flags&2)AddPanelDecoration(map);
 }
 QueueDmaCopyRows16(GetTransferContext(),panel->map,gBackground2.map+panel->y*64,17,7,34,64);
 if(flags&1) {
  u16 bytes=GetUnitGraphicsBytes(panel->unit);
  if((u16)Remainder(bytes,6)==0) {panel->part_bytes=Quotient(bytes,6);panel->parts=6;}
  else {panel->part_bytes=bytes>>2;panel->parts=4;}
  panel->index=0;
  panel->graphics=gPanelStorage+0xf9c;
  panel->vram=(void *)0x06014800;
  panel->overlay=GetUnitOverlay(panel->unit);
  DecodeUnitGraphics(gPanelStorage+0xf9c,panel->unit);
  DecodeUnitPalette(gPanelStorage+0x1f9c,GetUnitPaletteId(panel->unit,(u8)HasStatusBit15(panel->unit)==0));
 }
}
