typedef unsigned char u8;
typedef signed char s8;
extern unsigned int IsMapCell(u8 x, u8 y);
extern unsigned int GetCellHeight(u8 x, u8 y);

int ReadAdmissibleBattleCell(int x, int y) asm("CoreRegion30_0009D79C");
int ReadAdmissibleBattleCell(int x, int y)
{
    y = (s8)y;
    if ((s8)x < 0 || (s8)y < 0 || (s8)x > 15 || (s8)y > 15 ||
        (u8)IsMapCell((u8)x, (u8)y) == 0)
        return -1;
    return (u8)GetCellHeight((u8)x, (u8)y);
}
