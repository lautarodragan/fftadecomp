#include "ffta/unsigned_types.h"

struct BattleColorOscillation {
    u8 unknown_00[69];
    u8 channel_directions[16];
};
extern u16 BattleColorShadow[];

void StepBattleColorOscillation(struct BattleColorOscillation *state, u32 bank)
{
    u16 *color = BattleColorShadow + bank * 16;
    int entry;

    /* Colors 2 to 15 of the bank oscillate, starting at the bank's first color. */
    for (entry = 2; entry <= 15; entry++, color++) {
        u16 red = *color & 31;
        u16 green = (*color & 992) >> 5;
        u16 blue = (*color & 31744) >> 10;

        if ((state->channel_directions[entry] & 1) != 0) {
            red++;
            if (red > 31) {
                red = 30;
                state->channel_directions[entry] &= 254;
            }
        } else if (red <= 15) {
            red++;
            state->channel_directions[entry] |= 1;
        } else {
            red--;
        }
        if ((state->channel_directions[entry] & 2) != 0) {
            green++;
            if (green > 31) {
                green = 30;
                state->channel_directions[entry] &= 253;
            }
        } else if (green <= 15) {
            green++;
            state->channel_directions[entry] |= 2;
        } else {
            green--;
        }
        if ((state->channel_directions[entry] & 4) != 0) {
            blue++;
            if (blue > 31) {
                blue = 30;
                state->channel_directions[entry] &= 251;
            }
        } else if (blue <= 15) {
            blue++;
            state->channel_directions[entry] |= 4;
        } else {
            blue--;
        }
        *color = red | (green << 5) | (blue << 10);
    }
}
