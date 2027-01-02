/* 0x08019608 WriteOtherClanLevel */
/* 0x08019680 WriteOtherClanJointWins */
/* 0x080196B0 WriteOtherClanJointLosses */
/* 0x080196E0 WriteOtherClanWins */
/* 0x08019710 WriteOtherClanLosses */
#include "ffta/unsigned_types.h"

/* The owner of this record is not yet established. */
#define ADDRESS_020020D0 0x020020d0
#define SELECTED_TEXT_RECORD (*(const u8 *volatile *)ADDRESS_020020D0)

extern u16 WriteTextSpace(u8 *output, u8 value);
extern u16 WriteNumber(u8 *output, u8 value);

#define DEFINE_RECORD_NUMBER_CALLBACK(name, offset) \
u32 name(u8 *output) \
{ \
    const u8 *record = SELECTED_TEXT_RECORD; \
    u8 *number_output = output; \
    if (record[offset] <= 9) \
        number_output += (u16)WriteTextSpace(number_output, 8); \
    WriteNumber(number_output, record[offset]); \
    return 0; \
}

#if defined(RECORD_BYTE_20)
DEFINE_RECORD_NUMBER_CALLBACK(WriteOtherClanLevel, 20)
#elif defined(RECORD_BYTE_22)
DEFINE_RECORD_NUMBER_CALLBACK(WriteOtherClanJointWins, 22)
#elif defined(RECORD_BYTE_23)
DEFINE_RECORD_NUMBER_CALLBACK(WriteOtherClanJointLosses, 23)
#elif defined(RECORD_BYTE_24)
DEFINE_RECORD_NUMBER_CALLBACK(WriteOtherClanWins, 24)
#elif defined(RECORD_BYTE_25)
DEFINE_RECORD_NUMBER_CALLBACK(WriteOtherClanLosses, 25)
#endif
