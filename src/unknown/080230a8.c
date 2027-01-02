typedef unsigned char u8;
typedef unsigned short u16;
struct BattleWorkspaceMode {
    u8 mode;
    u8 unknown_0001[149];
    u16 selector;
};
extern struct BattleWorkspaceMode gTitleResult;

void SetBattleWorkspaceMode17(void)
{
    gTitleResult.selector = 3;
    gTitleResult.mode = 17;
}
