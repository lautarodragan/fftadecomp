/* 0x0800A5D4 RunBattleEventsAtArrival */
typedef unsigned char u8;
typedef unsigned int u32;

extern u32 RunBattleEvents(u32 group);
/* Linkage for the existing exact C helper; emits no instructions. */


/* Mission continuation uses the full policy result, not its low byte. */
u32 RunBattleEventsAtArrival(u8 mode)
{
    u32 group = 0;
    if (mode == 0)
        group = 1;
    return RunBattleEvents(group);
}
