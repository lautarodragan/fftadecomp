typedef unsigned char u8; typedef signed char s8;
extern void identity(void *,unsigned); extern void SetListCursorRow(void *,u8); extern void prepare_row(int); extern void ScrollList(void *,unsigned,unsigned); extern void SetListRowPalette(void *,int,unsigned); extern unsigned GetListIndex(void *,int); extern void refresh(unsigned);
extern u8 *data_02009188;

static inline void InlineSet_cursor(void * arg0, unsigned arg1)
{
    SetListCursorRow(arg0, arg1);
}

void CoreFrontier_00009394(u8 direction,u8 row,u8 wrap)
{
 u8 *root=data_02009188;
 u8 *cursor=root+784;
 u8 *scroll=root+804;
 u8 *list=root+752;

 identity(scroll,direction);
 if (!wrap) {
  InlineSet_cursor(cursor,row);
 } else {
  prepare_row((s8)row);
  ScrollList(list,direction,1);
 }
 SetListRowPalette(list,*(s8 *)(cursor+17),11);
 refresh((u8)GetListIndex(list,*(s8 *)(cursor+17)));
}
