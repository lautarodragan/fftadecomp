typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
extern void Call_08017FBC(u8 *,u32);
extern void SetListCursorRow(u8 *,u8);
extern void Call_08025B54(u8 *,int);
extern void ScrollList(u8 *,u32,u32);
extern void SetListRowPalette(u8 *,int,u32);

static inline void InlineCall_08017FB0(u8 * arg0, u32 arg1)
{
    SetListCursorRow(arg0, arg1);
}

void TaskConstructor45_00028434(u8 *request,u8 direction,u8 row,u8 scroll)
{
 u8 *control=request+88;
 u8 *target=request+108;
 u8 *widget=request+56;

 Call_08017FBC(target,direction);
 if (!scroll) {
  InlineCall_08017FB0(control,row);
 } else {
  Call_08025B54(request,(s8)row);
  ScrollList(widget,direction,1);
 }
 SetListRowPalette(widget,*(s8 *)(control+17),11);
}
