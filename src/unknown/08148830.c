#define ADDRESS_03005F30 0x03005f30
typedef unsigned char u8;
typedef unsigned int u32;
struct FrameCounterState {
    u8 unknown_000[448];
    u32 field_1c0;
    u32 field_1c4;
    u32 field_1c8;
    u32 field_1cc;
};

void ResetBattleFrameCounters(void) __asm__("CoreLibrary42_00148830");
void ResetBattleFrameCounters(void)
{
    struct FrameCounterState *state =
        (struct FrameCounterState *)ADDRESS_03005F30;
    u32 *destination;
    u32 zero;
    u32 *sentinel_address;
    register u32 sentinel __asm__("r0");
    /* Native writes four words in this order, retaining one zero value. */
    destination = &state->field_1cc;
    zero = 0;
    *destination = zero;
    destination = &state->field_1c0;
    *destination = zero;
    sentinel_address = &state->field_1c8;
    sentinel = 65535;
    *sentinel_address = sentinel;
    destination = &state->field_1c4;
    *destination = zero;
}
