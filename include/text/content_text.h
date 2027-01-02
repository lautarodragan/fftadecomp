#ifndef FFTA_TEXT_CONTENT_TEXT_H
#define FFTA_TEXT_CONTENT_TEXT_H

#include "ffta/unsigned_types.h"

/* Content-text entry points retain their original linker identities. */
extern u8 WriteTextVariable(u8 *destination, u8 code);
extern u32 WriteTradeGoodName(u8 *destination);
extern u32 WriteIdentifiedItemName(u8 *destination);
extern u32 WriteItemArgumentName(u8 *destination);
extern u32 WriteUnitArgumentName(u8 *destination);

#endif
