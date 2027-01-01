/* Contributed by gg; original source and attribution follow. */
/* CoreRegion30_0005F708
   entry 0x0805F708, 106 bytes, restored from the US retail ROM (AFXE).
   Self-contained: headers inlined. Address-named targets (f_XXXXXXXX)
   are bound by symbols/aliases.s. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
extern void Call_08017FBC(u8 *,u32);
extern void Call_08017FB0(u8 *,u8);
extern void Call_08025B54(u8 *,int);
extern void Call_08017884(u8 *,u32,u32);
extern void Call_08017AF4(u8 *,int,u32);
__asm__(".global Call_08017FBC\n.thumb_set Call_08017FBC,0x08017FBD\n.global Call_08017FB0\n.thumb_set Call_08017FB0,0x08017FB1\n.global Call_08025B54\n.thumb_set Call_08025B54,0x80601D1\n.global Call_08017884\n.thumb_set Call_08017884,0x08017885\n.global Call_08017AF4\n.thumb_set Call_08017AF4,0x08017AF5");
static inline void InlineCall_08017FB0(u8 * arg0, u32 arg1)
{
    Call_08017FB0(arg0, arg1);
}

void f_target(u8 *request,u8 direction,u8 row,u8 scroll)
{
 u8 *control=request+92;
 u8 *target=request+112;
 u8 *widget=request+60;

 Call_08017FBC(target,direction);
 if (!scroll) {
  InlineCall_08017FB0(control,row);
 } else {
  Call_08025B54(request,(s8)row);
  Call_08017884(widget,direction,1);
 }
 Call_08017AF4(widget,*(s8 *)(control+17),11);
}
