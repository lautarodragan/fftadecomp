#include "ffta/unsigned_types.h"
#define ADDRESS_030034D4 0x030034d4
#define ADDRESS_030034B8 0x030034b8

/* The meanings of the state bytes are not yet established from callers. */
extern volatile u8 data_030034D1;
extern volatile u16 data_030034D2;
#define STATE_FLAG data_030034D1
#define STATE_VALUE data_030034D2

#if defined(DISPLAY_STATE_HIGH_BIT)
void SetDisplayStateValueWithHighBit(u16 value)
{
    STATE_FLAG = 0;
    STATE_VALUE = value | 0x8000;
}
#elif defined(DISPLAY_STATE_VALUE)
void SetDisplayStateValue(u16 value)
{
    STATE_FLAG = 0;
    STATE_VALUE = value;
}
#elif defined(DISPLAY_STATE_FLAG_VALUE)
void SetDisplayStateFlagAndValue(u16 value, u32 flag)
{
    STATE_FLAG = flag;
    STATE_VALUE = value;
}
#elif defined(DISPLAY_STATE_CLEAR)
void ClearDisplayStateValue(void)
{
    STATE_FLAG = 0;
    STATE_VALUE = 0xfffe;
}
#elif defined(DISPLAY_STATE_FLAG_CLEAR)
void SetDisplayStateFlagAndClearValue(u32 flag)
{
    STATE_FLAG = flag;
    STATE_VALUE = 0xfffe;
}
#elif defined(DISPLAY_STATE_RESULT)
u16 GetDisplayStateResult(void)
{
    return *(volatile u16 *)ADDRESS_030034D4;
}
#elif defined(DISPLAY_STATE_ACTIVE)
int IsDisplayStatePointerActive(void)
{
    volatile unsigned int *state = *(volatile unsigned int **)ADDRESS_030034B8;
    if (state == 0)
        return 0;
    return *state != 0;
}
#elif defined(DISPLAY_STATE_FLAG_HIGH_BIT)
void SetDisplayStateFlagAndValueWithHighBit(u16 value, u32 flag)
{
    STATE_FLAG = flag;
    STATE_VALUE = value | 0x8000;
}
#else
#error Select one display-state routine
#endif
