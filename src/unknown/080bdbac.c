#define ADDRESS_0836D4B8 0x0836D4B8

typedef unsigned int u32;
typedef void (*ClearRoutine)(void *, u32);
extern void InvokeClearRoutine(void *destination, u32 bytes, ClearRoutine routine);
/* Reset the game-owned grid and record pool through the existing IWRAM clear. */
void ResetBattleGrid(void *grid)
{
    ClearRoutine volatile *callback_cell = (ClearRoutine volatile *)ADDRESS_0836D4B8;
    /* Materialize the actual callback-cell address before the count argument. */
    InvokeClearRoutine(grid, 0x4504, *callback_cell);
}
