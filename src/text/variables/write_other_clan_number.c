/* 0x08019608 WriteOtherClanLevel */
/* 0x08019680 WriteOtherClanJointWins */
/* 0x080196B0 WriteOtherClanJointLosses */
/* 0x080196E0 WriteOtherClanWins */
/* 0x08019710 WriteOtherClanLosses */
#include "text/text_variables.h"

/* The numbers of a clan that helps with a mission. */
#define WRITE_CLAN_NUMBER(name, field) \
u32 name(u8 *output) \
{ \
    const TextClan *clan = gTextContext.subject.clan; \
    u8 *cursor = output; \
 \
    if (clan->field < 10) \
        cursor += WriteTextSpace(cursor, DIGIT_WIDTH); \
    WriteNumber(cursor, clan->field); \
    return 0; \
}

#if defined(RECORD_BYTE_20)
WRITE_CLAN_NUMBER(WriteOtherClanLevel, level)
#elif defined(RECORD_BYTE_22)
WRITE_CLAN_NUMBER(WriteOtherClanJointWins, joint_wins)
#elif defined(RECORD_BYTE_23)
WRITE_CLAN_NUMBER(WriteOtherClanJointLosses, joint_losses)
#elif defined(RECORD_BYTE_24)
WRITE_CLAN_NUMBER(WriteOtherClanWins, wins)
#elif defined(RECORD_BYTE_25)
WRITE_CLAN_NUMBER(WriteOtherClanLosses, losses)
#endif
