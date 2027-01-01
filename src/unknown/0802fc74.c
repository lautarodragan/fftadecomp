#define ADDRESS_0802F255 0x0802f255
#define ADDRESS_0802F269 0x0802f269

#include "ffta/unsigned_types.h"
typedef signed char s8;
typedef signed short s16;
struct PairMenu {
 u16 column;
 u16 unknown_02;
 u8 state;
 u8 unknown_05[3];
 u8 count;
 u8 unknown_09[3];
 s16 selected;
 u8 unknown_0e;
 u8 second_page;
 u8 unknown_10[0x834];
 u8 graphics[0xa04];
 u8 cursor[4];
 s16 cursor_x;
 s16 field_124e;
 s16 unknown_1250;
 s16 field_1252;
};
extern struct PairMenu *PairContext;
struct InputKeys { u16 held; u16 pressed; u16 repeated; };
extern struct InputKeys InputState;
struct WorkRam { u8 prefix[0x3c34]; u16 pairs[0]; };
extern struct WorkRam WorkRam;
struct EligibilityRecord { u8 unknown_0; u8 blocked; u8 unknown_2[14]; };
extern struct EligibilityRecord EligibilityRecords[];
extern u8 PaletteWork[];
extern u8 ResourceBankA[];
extern u8 ResourceBankB[];
extern u32 CopyRoutineCell;
extern void Call_0802E160(void);
extern void Call_0802F4F4(void);
extern u32 Call_0802E3E0(void);
extern u32 Call_0802E520(void);
extern void Call_0802A2C0(u32,u32,u32,u32);
extern void Call_0802E070(void);
extern void Call_080A9478(u32);
extern void Call_08141540(u32);
extern void Call_08141570(u32,u32);
extern void Call_080023D0(void *);
extern void Call_0802F35C(u32);
extern u8 *Call_080CBA84(u32);
extern void Call_08142250(void *,const void *,u32,u32);
extern void Call_08019A8C(void *,u32,void *,void *);
extern void Call_08013404(u32,u32);
extern void Call_08017FE8(void *);
extern u32 Call_08011860(void);

u32 Source52_0002FC74(void)
{
 if(!PairContext) return 1;
 switch(PairContext->state) {
 case 0:
  Call_0802E160();
  Call_0802A2C0((u8)PairContext->column,(u8)PairContext->unknown_02,26,(u8)(PairContext->count*2+3));
  PairContext->state=3;
  break;
 case 1:
  Call_0802F4F4();
  PairContext=0;
  return 1;
 case 3:
  if((u8)Call_0802E3E0()) PairContext->state=10;
  break;
 case 4:
  if((u8)Call_0802E520()) {
   Call_0802A2C0(0,0,0,0);
   PairContext->state=1;
  }
  break;
 case 10: {
  u32 pressed=InputState.pressed;
  u32 repeated=InputState.repeated;

  if(pressed&3) {
   if(pressed&1) Call_08141540(100);
   else Call_08141570(1,105);
   Call_0802E070();
   PairContext->state=4;
   break;
  }
  if(pressed&4) {
   u16 pair=WorkRam.pairs[PairContext->selected];

   if(pair==0) goto invalid;
   {
    struct EligibilityRecord *record=&EligibilityRecords[pair];

    if(PairContext->second_page && !record->blocked) {
invalid:
     Call_08141570(1,107);
    } else {
     Call_080A9478(2);
     PairContext->state=17;
     Call_08017FE8(PairContext->cursor);
     break;
    }
   }
  }
  if(repeated&48) {
   PairContext->second_page^=1;
   if(!PairContext->second_page) PairContext->cursor_x=(PairContext->column-1)*8+2;
   else PairContext->cursor_x=(PairContext->column+11)*8+6;
   Call_08141540(109);
  }
  if(PairContext->count>1) {
   if(repeated&128) {
    Call_080023D0(&InputState);
    Call_08141540(109);
    if(PairContext->selected<PairContext->count-1) PairContext->selected++;
    else PairContext->selected=0;
   } else if(repeated&64) {
    Call_080023D0(&InputState);
    Call_08141540(109);
    if(PairContext->selected>0) PairContext->selected--;
    else PairContext->selected=PairContext->count-1;
   }
  }
  Call_0802F35C(1);
  break;
 }
 case 17: {
  u16 record=WorkRam.pairs[PairContext->selected]+1208;

  if(PairContext->second_page) record+=262;
  Call_08019A8C(PairContext->graphics,record,ResourceBankA,ResourceBankB);
  Call_08013404(ADDRESS_0802F255,ADDRESS_0802F269);
  PairContext->state=18;
  Call_08017FE8(PairContext->cursor);
  break;
 }
 case 18:
  if(PairContext->field_124e+PairContext->field_1252>63) Call_08017FE8(PairContext->cursor);
  if((u16)Call_08011860()) {
   Call_080A9478(0);
   PairContext->state=10;
  }
  break;
 }
 return 0;
}
