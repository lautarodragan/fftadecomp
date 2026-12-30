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
    const u8 *state_bytes = (const u8 *)&gSharedPhaseState;
    register u32 condition_offset asm("r2") = 552;
    u32 selector_offset;
    const u8 *read_address;
    /* The original keeps base, independent offsets and read addresses separate. */
    asm("" : "+r" (state_bytes), "+r" (condition_offset));
    read_address = state_bytes + condition_offset;
    if (*read_address != 0) {
        selector_offset = 553;
        read_address = state_bytes + selector_offset;
        if (*read_address == 3)
            return 1;
    }
    return 0;
}
