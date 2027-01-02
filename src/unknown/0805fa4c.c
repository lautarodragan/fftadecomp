#include "ffta/unsigned_types.h"
typedef signed char s8;
typedef signed short s16;
typedef struct {u8 prefix[17];s8 index;} IndexView;
extern u16 gInput[] asm("Input");
extern u8 *gOwner asm("Owner");
extern void AcknowledgeInput(void *) asm("RetailCall_080023d0");
extern u32 GetListIndex(void *,int);
extern u32 GetLastListIndex(void *);
extern u32 CountVisibleListRows(void *);
extern void SetListRowPalette(void *,int,u32);
extern u32 CanScrollList(void *,u32);
extern void FastStep(void *,u32) asm("RetailCall_0805f774");
extern void Step(void *,u32,int,u32) asm("RetailCall_0805f708");
extern void Sound(u32) asm("RetailCall_08141540");
u32 UpdateRepeatSelection(u8 *object) asm("CoreRegion30_0005FA4C");
u32 UpdateRepeatSelection(u8 *object) {
 void *data=object+60;
 IndexView *view=(IndexView *)(object+92);
 u16 repeat=gInput[2];
 u16 held=gInput[0];
 if(repeat&128) {
  int index;
  int next;
  u16 current;
  AcknowledgeInput(gInput);
  if(held&512) {FastStep(object,128);return 1;}
  index=view->index;
  current=GetListIndex(data,index);
  if(current<(s16)GetLastListIndex(data))SetListRowPalette(data,index,255);
  next=(s8)(index+1);
  if(next<(u16)CountVisibleListRows(data)) {
   if((s8)object[1]>1)Sound(109);
   Step(object,128,next,0);
   return 1;
  }
  if((u8)CanScrollList(data,128)) {
   Sound(109);Step(object,128,next,1);gOwner[22]=5;return 2;
  }
 } else if(repeat&64) {
  int index;
  int next;
  AcknowledgeInput(gInput);
  if(held&512) {FastStep(object,64);return 1;}
  index=view->index;
  if((u16)GetListIndex(data,index))SetListRowPalette(data,index,255);
  next=(s8)(index-1);
  if(next>=0) {
   if((s8)object[1]>1)Sound(109);
   Step(object,64,next,0);
   return 1;
  }
  if((u8)CanScrollList(data,64)) {
   Sound(109);Step(object,64,next,1);gOwner[22]=5;return 2;
  }
 }
 return 0;
}
