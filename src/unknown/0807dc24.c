#include "ffta/unsigned_types.h"
typedef signed int s32;
extern u8 *volatile gAbilityMenuOwner;
extern u8 gAbilityMenuBufferRoot[];
extern u8 gAbilityMenuDisplay[];
extern u8 gAbilityMenuTitleWork[];
extern u16 *ResolveAbilityMenuTilemap(u32,u32,u32,u32);
extern void FillAbilityMenuRow(u32,u16*,u32,u32);
extern void ConfigureAbilityMenuGroup(u32,u32,u32,u32,void*,void*,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32);
extern void CpuSetAbilityMenu(const void*,void*,u32);
extern void BuildAbilityMenuContents(u32,void*,u32,u32,u32,u32);
extern void ConfigureAbilityMenuSurface(void*,u32,u32,u32,u32,u32,u32);
extern void ConfigureAbilityMenuFrame(void*,u32,u32,u32,u32,u32,u32);
extern u32 ReadAbilityMenuTitle(void*,u32,u32);
extern void DrawAbilityMenuTitle(u32,u16*,u32,u32);

void InitializeAbilityAssignmentList(u32 mode) __asm__("CoreScene34_0007DC24");
void InitializeAbilityAssignmentList(u32 mode)
{
 u8 *title_work=gAbilityMenuTitleWork;
 if(mode==2){
  s32 row=2;
  s32 remaining=4;
  do{
   u16 *destination=ResolveAbilityMenuTilemap(5,1,0,row);
   FillAbilityMenuRow(5,destination,0,14);
   row+=2;
   --remaining;
  }while(remaining>=0);
 }else{
  u8 *volatile *owner_working=&gAbilityMenuOwner;
  u8 *volatile *owner_cell;
  u8 *owner;
  u32 resource_a;
  u32 resource_b;
  u32 two,six,width;
  u8 *display;
  u32 one,twelve;
  u32 clear_offset;
  register u32 field_offset __asm__("r3");
  u16 zero_half;
  owner_cell=owner_working;
  owner=*owner_working;
  resource_a=*(u32*)(owner+24);
  resource_b=*(u32*)(owner+20);
  {
   const u8 *buffer_root=gAbilityMenuBufferRoot;
   u8 *buffer;
   buffer=*(u8**)(buffer_root+20);
   ConfigureAbilityMenuGroup(5,12,resource_a,resource_b,buffer,buffer+364,
       0,0,(two=2),(six=6),(width=14),13,2,6,14,13,14,13);
  }
  display=gAbilityMenuDisplay;
  __asm__("" : "+r"(display));
  {
   register u32 two_offset __asm__("r2")=0x1b0;
   register u8 *two_destination __asm__("r0");
   __asm__("" : "+r"(two_offset));
   two_destination=display+two_offset;
   *two_destination=two;
  }
  {
   register u32 six_offset __asm__("r3")=0x1b1;
   register u8 *six_destination __asm__("r0");
   __asm__("" : "+r"(six_offset));
   six_destination=display+six_offset;
   *six_destination=six;
  }
  if(mode==0){
   zero_half=mode;
   CpuSetAbilityMenu(&zero_half,(void*)0x0600c520,0x01000900);
  }
  {
   u16 *tag_destination=(u16*)(display+0x18a);
   register u32 zero __asm__("r0");
   u32 tag;
   zero=0;
   tag=0x229;
   *tag_destination=tag;
   clear_offset=0x17d;
   display[clear_offset]=zero;
  }
  field_offset=0x1c4;
  {
   u8 *one_destination=display+field_offset;
   one=1;
   *one_destination=one;
  }
  display[0x1c5]=one;
  clear_offset+=73;
  {
   register u8 *twelve_destination __asm__("r0")=display+clear_offset;
   twelve=12;
   *twelve_destination=twelve;
  }
  field_offset+=3;
  __asm__("" : "+r"(field_offset));
  {
   register u8 *last_twelve_destination __asm__("r0")=display+field_offset;
   *last_twelve_destination=twelve;
  }
  if(mode==0){
   u8 *volatile *content_cell=owner_cell;
   u8 *content_owner;
   register u32 content_offset __asm__("r2");
   content_owner=*content_cell;
   content_offset=0x2d50;
   __asm__("" : "+r"(content_owner), "+r"(content_offset));
   BuildAbilityMenuContents(0,*(void**)(content_owner+content_offset),5,0,mode,mode);
  }
  {
   u32 surface_offset=0x198;
   register u32 x_offset __asm__("r2");
   void *surface;
   u32 x,y;
   surface=*(void**)(display+surface_offset);
   x_offset=0x1a4;
   __asm__("" : "+r"(x_offset));
   {
    register const u8 *x_address __asm__("r1")=display+x_offset;
    x=*x_address;
   }
   surface_offset+=13;
   {
    register const u8 *y_address __asm__("r2")=display+surface_offset;
    y=*y_address;
   }
   ConfigureAbilityMenuSurface(surface,x,y,192,x,5,twelve);
  }
  {
   u32 frame_offset=0x194;
   void **frame_address;
   void *frame;
   register u32 width_argument __asm__("r2");
   frame_address=(void**)(display+frame_offset);
   frame=*frame_address;
   __asm__("" : "+r"(frame), "+r"(width));
   width_argument=width;
   ConfigureAbilityMenuFrame(frame,14,13,192,width_argument,one,twelve);
  }
  {
   u32 title_style=0xc044;
   u16 *title_destination=ResolveAbilityMenuTilemap(5,1,1,1);
   u32 title=ReadAbilityMenuTitle(title_work,68,4);
   DrawAbilityMenuTitle(title_style,title_destination,title,1);
  }
 }
}
