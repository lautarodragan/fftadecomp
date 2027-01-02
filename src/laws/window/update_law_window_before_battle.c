/* 0x0802FC74 UpdateLawWindowBeforeBattle */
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
 s16 row;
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
extern struct PairMenu *gLawWindow;
struct InputKeys { u16 held; u16 pressed; u16 repeated; };
extern struct InputKeys InputState;
struct WorkRam { u8 prefix[0x3c34]; u16 laws[0]; };
extern struct WorkRam WorkRam;
struct EligibilityRecord { u8 unknown_0; u8 recommended; u8 unknown_2[14]; };
extern struct EligibilityRecord gLaws[];
extern u8 PaletteWork[];
extern u8 ResourceBankA[];
extern u8 ResourceBankB[];
extern u32 CopyRoutineCell;
extern void DrawLawWindowText(void);
extern void CloseLawWindow(void);
extern u32 StepLawWindowOpening(void);
extern u32 StepLawWindowClosing(void);
extern void Call_0802A2C0(u32,u32,u32,u32);
extern void StartLawWindowClosing(void);
extern void Call_080A9478(u32);
extern void Call_08141540(u32);
extern void Call_08141570(u32,u32);
extern void Call_080023D0(void *);
extern void DrawLawWindowCursor(u32);
extern u8 *Call_080CBA84(u32);
extern void Call_08142250(void *,const void *,u32,u32);
extern void OpenHelpDialog(void *,u32,void *,void *);
extern void SetDialogCallbacks(u32,u32);
extern void DrawCursorSprite(void *);
extern u32 UpdateDialog(void);

u32 UpdateLawWindowBeforeBattle(void)
{
 if(!gLawWindow) return 1;
 switch(gLawWindow->state) {
 case 0:
  DrawLawWindowText();
  Call_0802A2C0((u8)gLawWindow->column,(u8)gLawWindow->unknown_02,26,(u8)(gLawWindow->count*2+3));
  gLawWindow->state=3;
  break;
 case 1:
  CloseLawWindow();
  gLawWindow=0;
  return 1;
 case 3:
  if((u8)StepLawWindowOpening()) gLawWindow->state=10;
  break;
 case 4:
  if((u8)StepLawWindowClosing()) {
   Call_0802A2C0(0,0,0,0);
   gLawWindow->state=1;
  }
  break;
 case 10: {
  u32 pressed=InputState.pressed;
  u32 repeated=InputState.repeated;

  if(pressed&3) {
   if(pressed&1) Call_08141540(100);
   else Call_08141570(1,105);
   StartLawWindowClosing();
   gLawWindow->state=4;
   break;
  }
  if(pressed&4) {
   u16 pair=WorkRam.laws[gLawWindow->row];

   if(pair==0) goto invalid;
   {
    struct EligibilityRecord *record=&gLaws[pair];

    if(gLawWindow->second_page && !record->recommended) {
invalid:
     Call_08141570(1,107);
    } else {
     Call_080A9478(2);
     gLawWindow->state=17;
     DrawCursorSprite(gLawWindow->cursor);
     break;
    }
   }
  }
  if(repeated&48) {
   gLawWindow->second_page^=1;
   if(!gLawWindow->second_page) gLawWindow->cursor_x=(gLawWindow->column-1)*8+2;
   else gLawWindow->cursor_x=(gLawWindow->column+11)*8+6;
   Call_08141540(109);
  }
  if(gLawWindow->count>1) {
   if(repeated&128) {
    Call_080023D0(&InputState);
    Call_08141540(109);
    if(gLawWindow->row<gLawWindow->count-1) gLawWindow->row++;
    else gLawWindow->row=0;
   } else if(repeated&64) {
    Call_080023D0(&InputState);
    Call_08141540(109);
    if(gLawWindow->row>0) gLawWindow->row--;
    else gLawWindow->row=gLawWindow->count-1;
   }
  }
  DrawLawWindowCursor(1);
  break;
 }
 case 17: {
  u16 record=WorkRam.laws[gLawWindow->row]+1208;

  if(gLawWindow->second_page) record+=262;
  OpenHelpDialog(gLawWindow->graphics,record,ResourceBankA,ResourceBankB);
  SetDialogCallbacks(ADDRESS_0802F255,ADDRESS_0802F269);
  gLawWindow->state=18;
  DrawCursorSprite(gLawWindow->cursor);
  break;
 }
 case 18:
  if(gLawWindow->field_124e+gLawWindow->field_1252>63) DrawCursorSprite(gLawWindow->cursor);
  if((u16)UpdateDialog()) {
   Call_080A9478(0);
   gLawWindow->state=10;
  }
  break;
 }
 return 0;
}
