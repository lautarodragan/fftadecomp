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

    state->field_1cc = 0;
    state->field_1c0 = 0;
    state->field_1c8 = 65535;
    state->field_1c4 = 0;
}
