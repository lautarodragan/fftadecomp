/* Complete [0x08096FB0, 0x08096FD8): 40 bytes, four functions with their
 * pools.  None is referenced by a call or pointer in the ROM.  They access
 * the same 0x54-byte state at 0x0200F6A0 as func_08096FD8 that follows. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;

typedef struct {
    u32 field_00;
    u8 selector;
    s8 selection;
    u8 unknown_06[0x4E];
} State08096FB0;

extern State08096FB0 data_0200F6A0;

u32 func_08096FB0(void)
{
    return 1;
}

u32 func_08096FB4(void)
{
    return data_0200F6A0.field_00;
}

void func_08096FC0(u32 value)
{
    data_0200F6A0.field_00 = value;
}

void func_08096FCC(u8 selector, s8 selection)
{
    State08096FB0 *state = &data_0200F6A0;

    state->selector = selector;
    state->selection = selection;
}
