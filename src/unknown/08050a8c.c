typedef unsigned char u8;
typedef signed char s8;
extern void *identity(void *,unsigned);
extern void SetListCursorRow(void *,unsigned);
extern void prepare_row(void *,int);
extern void ScrollList(void *,unsigned,unsigned);
extern unsigned refresh_row(void *,unsigned,unsigned);
void CoreRegion_00050A8C(u8 *panel,u8 direction,u8 row,u8 wrap) {
 u8 *cursor=panel+104;
 u8 *scroll=panel+124;
 u8 *list=panel+72;
 identity(scroll,direction);
 if (!wrap) { unsigned selected=row; SetListCursorRow(cursor, (u8)selected); }
 else { prepare_row(panel,(s8)row); ScrollList(list,direction,1); }
 refresh_row(panel,cursor[17],0);
}
