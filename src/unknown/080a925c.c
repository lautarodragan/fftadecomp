typedef unsigned char u8;
extern u8 data_0200F9E8[];
void ClearBattleTreeVisitFlag(void)
{
    u8 *state_base = data_0200F9E8;
    /* Base and offset are separate loads. */
    state_base += 0x5dc;
    *state_base = 0;
}
