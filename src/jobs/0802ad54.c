/* Complete original unit/job modal transaction. Helpers retain original ABI. */
typedef unsigned char u8;typedef signed char s8;typedef unsigned short u16;typedef unsigned int u32;
union StyleCode {u8 raw;struct {u8 orientation:1;u8 variant:7;} __attribute__((packed)) bits;} __attribute__((packed));
struct Modal {u8 gap0[38],waiting,gap39[1940-39];u16 text;union StyleCode style;u8 state,unit_id,job_id,argument2,argument1,clear_region;};
extern const u8 gStyle[];extern u8 gBackground2[],gBackground3[];
extern void ClearRegion(u8,u8,u8,u8),StartDialog(void*,int,int,void*,void*,int,int,int,int,int),SetDialogUnitPortrait(void*,u8),SetDialogPortrait(u8,u8,u8,u32),SetDialogConfirmKeys(u16),ContinueDialog(void),ChangeDialogText(u8,u16),DrawDialogPortrait(void);
extern void *FindRecord(u32);extern u32 GetJobProperty(u8,u8,u8);extern u16 UpdateDialog(void);















struct Message {u8 prefix[38],waiting;};

void SceneRegisteredRoot_0002AD54(struct Modal *modal)
{
 u8 first,second;struct Message *message=(struct Message*)modal;
 switch(modal->state) {
 case 1:
  if(modal->clear_region) {
   if(modal->style.raw<=1) ClearRegion(0,0,30,9);
   else ClearRegion(0,12,30,9);
  }
  StartDialog(modal,modal->argument1,modal->argument2,gBackground2,gBackground3,(s8)gStyle[modal->style.raw*4],(s8)(gStyle+1)[modal->style.raw*4],(gStyle+2)[modal->style.raw*4],(gStyle+3)[modal->style.raw*4],modal->text);
  {
  u8 orientation;
  void *actor=FindRecord(modal->unit_id);
  orientation=0;
  {
   u32 style_work=modal->style.raw;
   u32 style_mask=1;
   style_work &= style_mask;
   if(style_work==0) orientation=1;
  }SetDialogUnitPortrait(actor,orientation);}
  SetDialogConfirmKeys(3);modal->state=3;break;
 case 2: {
  u8 orientation;
  if(modal->clear_region) ClearRegion(0,0,30,9);
  StartDialog(modal,modal->argument1,modal->argument2,gBackground2,gBackground3,(s8)gStyle[modal->style.raw*4],(s8)(gStyle+1)[modal->style.raw*4],(gStyle+2)[modal->style.raw*4],(gStyle+3)[modal->style.raw*4],modal->text);
  first=GetJobProperty(modal->job_id,modal->job_id,9);
  second=GetJobProperty(modal->job_id,modal->job_id,10);
  orientation=0;
  {
   u32 style_work=modal->style.raw;
   u32 style_mask=1;
   style_work &= style_mask;
   if(style_work==0) orientation=1;
  }SetDialogPortrait(first,second,orientation,18432);SetDialogConfirmKeys(3);modal->state=3;break;
 }
 case 4:
  if(modal->clear_region) ClearRegion(0,0,30,9);
  ContinueDialog();ChangeDialogText(modal->argument1,modal->argument2);modal->state=3;break;
 case 3:
  if(message->waiting) modal->state=5;
  else if(UpdateDialog()==1) {
   if(modal->clear_region) ClearRegion(0,0,0,0);
   modal->state=0;
  }
  break;
 case 5:UpdateDialog();break;
 case 6:ContinueDialog();modal->state=7;break;
 case 7:
  if(UpdateDialog()==1) {
   modal->state=0;
   if(modal->clear_region) ClearRegion(0,0,0,0);
  }
  break;
 case 0:break;
 }
 DrawDialogPortrait();
}
