typedef unsigned char u8;
typedef unsigned int u32;
struct SharedPhaseState {
    u8 unknown_0000[552];
    u8 condition;
    u8 selector;
};
extern struct SharedPhaseState gSharedPhaseState;

u32 IsSharedStateSelectorThree(void)
{
    if (gSharedPhaseState.condition == 0)
        return 0;
    if (gSharedPhaseState.selector != 3)
        return 0;
    return 1;
}
