/* 0x081256BC SetAllTeamsStance */
typedef unsigned int u32;
extern void SetTeamStance(u32 selector);
void SetAllTeamsStance(void);
void SetAllTeamsStance(void)
{
 SetTeamStance(255);
}
