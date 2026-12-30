typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
extern void Call_08017FBC(u8 *,u32);
extern void Call_08017FB0(u8 *,u32);
extern void Call_08025B54(u8 *,int);
extern void Call_08017884(u8 *,u32,u32);
extern void Call_08017AF4(u8 *,int,u32);

void TaskConstructor45_00028434(u8 *request,u32 input_direction,u32 input_row,u32 input_scroll)
{
 u8 direction=input_direction;
 u8 row=input_row;
 u8 scroll=input_scroll;
 u8 *control=request+88;
 u8 *target=request+108;
 u8 *widget;
 {
  u32 widget_offset=56;
  u8 *widget_address;
  widget_offset += (u32)request;
  widget_address=(u8 *)widget_offset;
  widget=widget_address;
 }
 Call_08017FBC(target,direction);
 if (!scroll) {
  u32 selected=row;
  __asm__("" : "+r"(selected));
  Call_08017FB0(control,selected);
 }
 else {
   Call_08025B54(request,(s8)row);
   Call_08017884(widget,direction,1);
 }
 {
  u8 *current=control;
  Call_08017AF4(widget,*(s8 *)(current+17),11);
 }
}
