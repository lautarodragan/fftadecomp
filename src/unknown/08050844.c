#include "ffta/unsigned_types.h"
extern u8 gInputState[];
extern void ResetInputState(void *);
extern void PageMenu(void *,u32);
extern void ClearSelection(void *,u32);
extern void PlaySound(u32);
extern void SetListCursorRow(void *,u32);
extern void UpdateSelectionStyle(void *,u32,u32);
typedef signed char s8;

void HandleWrappedMenuInput(u8 *menu,u16 direction,u16 modifier)
{
 u8 *cursor=menu+104;
 s8 selected=0;
 u32 update=0;

 if(direction&128){
  ResetInputState(gInputState);
  if(modifier&512){PageMenu(menu,128);return;}
  selected=cursor[17];
  ClearSelection(menu,(u8)selected);
  if(menu[10]>1)PlaySound(109);
  selected++;
  if(selected>=menu[10])selected=0;
  SetListCursorRow(cursor,(u8)selected);
  update=1;
 }else if(direction&64){
  ResetInputState(gInputState);
  if((modifier&512) && menu[8]!=1){PageMenu(menu,64);return;}
  selected=cursor[17];
  ClearSelection(menu,(u8)selected);
  if(menu[10]>1)PlaySound(109);
  selected--;
  if(selected<0)selected=menu[10]-1;
  update=1;
 }
 if(update!=0){
  SetListCursorRow(cursor,(u8)selected);
  UpdateSelectionStyle(menu,(u8)selected,0);
 }
}
