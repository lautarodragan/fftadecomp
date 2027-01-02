/* 0x08018D10 WritePlayerName */
/* 0x08018D24 WriteClanName */
/* 0x08019494 WriteNameArgument */
/* 0x080195F4 WriteOtherClanName */
#include "text/text_variables.h"
#include "game/state.h"

/* Four codes that copy a text from a fixed place. */
#if defined(CONFIRMED_PLAYER_NAME)

u32 WritePlayerName(u8 *output)
{
    CopyText(output, gGame.player_name);
    return 0;
}

#elif defined(SECONDARY_STORED_TEXT)

u32 WriteClanName(u8 *output)
{
    CopyText(output, gGame.clan_name);
    return 0;
}

#elif defined(CONTEXT_SECONDARY_TEXT)

u32 WriteNameArgument(u8 *output)
{
    CopyText(output, gTextContext.value.name);
    return 0;
}

#elif defined(CONTEXT_PRIMARY_TEXT)

u32 WriteOtherClanName(u8 *output)
{
    CopyText(output, gTextContext.subject.name);
    return 0;
}

#endif
