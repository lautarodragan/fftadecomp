/* 0x08019740 WriteThreeDigitArgument */
#include "ffta/unsigned_types.h"

typedef struct {
    u8 fields_00_0d[14];
    volatile u16 field_0e;
} TextRecordContext;

extern volatile TextRecordContext gTextContext;
#define TEXT_RECORD_CONTEXT (&gTextContext)

extern void WriteZeroPaddedNumber(u8 *output, u16 value, u32 field_width);

/* This caller retains void/U16-value ABI; producer061 returns U16 length. */
u32 WriteThreeDigitArgument(u8 *output);

u32 WriteThreeDigitArgument(u8 *output)
{
    u16 value = TEXT_RECORD_CONTEXT->field_0e;

    WriteZeroPaddedNumber(output, value, 3);
    return 0;
}
