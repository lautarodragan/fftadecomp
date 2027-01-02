#ifndef FFTA_TEXT_RECORD_CALLBACKS_H
#define FFTA_TEXT_RECORD_CALLBACKS_H

#include "ffta/unsigned_types.h"

u32 WriteDispatchedUnitName(u8 *destination);
u32 WriteMissionItemName(u8 *destination);
u32 WriteRequiredMissionItemName(u8 *destination, u8 code);

#endif
