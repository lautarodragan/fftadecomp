/* 0x080032F8 SetBackgroundMatrix */
#include "abi/upstream/shubshub/control_flags.h"

typedef struct {
    u16 control[4];
    s32 position[2];
} DisplayShadowBank;

/* Read the previous shadow value before every write, as the retail routine does. */
#define SHADOW gDisplayRegisters

void SetBackgroundMatrix(const DisplayShadowBank *source, u32 bank)
{
    switch (bank) {
    case 2:
        SHADOW.bg2pa = source->control[0];
        SHADOW.bg2pb = source->control[1];
        SHADOW.bg2pc = source->control[2];
        SHADOW.bg2pd = source->control[3];
        SHADOW.bg2x_l = source->position[0];
        SHADOW.bg2x_h = source->position[0] >> 16;
        SHADOW.bg2y_l = source->position[1];
        SHADOW.bg2y_h = source->position[1] >> 16;
        break;
    case 3:
        SHADOW.bg3pa = source->control[0];
        SHADOW.bg3pb = source->control[1];
        SHADOW.bg3pc = source->control[2];
        SHADOW.bg3pd = source->control[3];
        SHADOW.bg3x_l = source->position[0];
        SHADOW.bg3x_h = source->position[0] >> 16;
        SHADOW.bg3y_l = source->position[1];
        SHADOW.bg3y_h = source->position[1] >> 16;
        break;
    }
}
