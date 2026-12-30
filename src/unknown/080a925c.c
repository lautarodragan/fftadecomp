#define ADDRESS_0200F9E8 0x0200f9e8
typedef unsigned char u8;
void ClearBattleTreeVisitFlag(void)
{
    u8 *state_base = (u8 *)ADDRESS_0200F9E8;
    /* Original loads the base and offset separately; retain this defined address role. */
    __asm__("" : "+r" (state_base));
    state_base += 0x5dc;
    *state_base = 0;
}
