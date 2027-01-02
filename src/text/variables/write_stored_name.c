/* 0x08018D10 WritePlayerName */
/* 0x08018D24 WriteClanName */
/* 0x08019494 WriteNameArgument */
/* 0x080195F4 WriteOtherClanName */
#include "ffta/unsigned_types.h"

extern u16 CopyText(u8 *output, const u8 *source);

typedef struct {
    const u8 *primary_text;
    u8 reserved_04[4];
    const u8 *secondary_text;
} TextCallbackContext;

#define ADDRESS_020020D0 0x020020d0
#define ADDRESS_02001F1C 0x02001f1c
#define ADDRESS_020021A0 0x020021a0
#define TEXT_CONTEXT ((volatile TextCallbackContext *)ADDRESS_020020D0)

#if defined(CONFIRMED_PLAYER_NAME)
u32 WritePlayerName(u8 *output)
{
    CopyText(output, (const u8 *)ADDRESS_02001F1C);
    return 0;
}
#elif defined(SECONDARY_STORED_TEXT)
u32 WriteClanName(u8 *output)
{
    /* The source at 0x020021a0 is observed but its owner is unresolved. */
    CopyText(output, (const u8 *)ADDRESS_020021A0);
    return 0;
}
#elif defined(CONTEXT_SECONDARY_TEXT)
u32 WriteNameArgument(u8 *output)
{
    const u8 *source = TEXT_CONTEXT->secondary_text;
    CopyText(output, source);
    return 0;
}
#elif defined(CONTEXT_PRIMARY_TEXT)
u32 WriteOtherClanName(u8 *output)
{
    const u8 *source = TEXT_CONTEXT->primary_text;
    CopyText(output, source);
    return 0;
}
#endif
