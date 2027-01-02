#ifndef FFTA_ENGINE_SYSTEM_H
#define FFTA_ENGINE_SYSTEM_H

#include "ffta/unsigned_types.h"

enum { RESET_CODE_LOW = 0xA3, RESET_CODE_HIGH = 0x5D };

typedef struct SystemState {
    u8 reset_code_low;          /* both set: ResetOnRequest restarts the game */
    u8 reset_code_high;
    u8 unknown_02[2];
    u8 clock_frames;            /* 0 to 59 */
    u8 running;                 /* 0: the play time and the keys stand still */
} SystemState;

extern SystemState gSystem;

typedef struct InterruptState {
    u16 unknown_00[3];
    u16 enabled;                /* copy of the interrupt enable register */
    u16 display_status;         /* copy of the display status register */
} InterruptState;

#endif
