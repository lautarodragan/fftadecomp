/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/081264B8.c
 * Original SHA-256: 7e926da2289db229e9090a9517f02ef1160ef58ea2e39f05f6ca18afbd01d044
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/control_flags.h"

typedef struct {
    u8 unknown_00[6];
    u8 complete;
} Owner081264B8;

typedef struct {
    Owner081264B8 *owner;
    u8 count;
    s8 direction;
    u8 level;
    u8 brightness;
} State081264B8;

typedef struct {
    u16 command;
    u16 unknown_02;
    Owner081264B8 *owner;
    u8 unknown_08[0xC];
    s16 direction;
    u16 count;
    u16 level;
} Request081264B8;

extern u16 data_0200F3D4[];
extern void PrepareSceneFade(State081264B8 *state);
extern void InitializeLine16(u16 *transition, u16 first, u16 second,
                          u16 target_first, u16 target_second);
extern u32 IsLineDone16(const void *state);
extern void StepLine16(u16 *transition);
extern void SetSceneBrightness(u8 level);

// Complete [0x081264B8, 0x081265B8): 256 bytes, 107 instructions.
u32 UpdateSceneFade(void *unused, Request081264B8 *request, State081264B8 *state)
{
    u8 brightness;
    u8 target;

    switch (request->command) {
    case 0:
        state->owner = request->owner;
        state->direction = request->direction;
        state->count = request->count;
        state->level = request->level;
        PrepareSceneFade(state);
        break;
    case 0x100:
        if (state->count == 0) {
            request->command = 0x102;
            break;
        }
        brightness = state->brightness;
        target = ((100 - state->level) * 16) / 100;
        InitializeLine16(data_0200F3D4, brightness, 0, target, state->count);
        request->command = 0x101;
        break;
    case 0x101:
        if (IsLineDone16(data_0200F3D4)) {
            if (state->direction <= 0) {
                gDisplayRegisters.bldy_lo =
                    ((100 - state->level) * 16) / 100;
                if (state->level == 100)
                    gDisplayRegisters.bldcnt_lo = 0;
            }
            SetSceneBrightness(state->level);
            request->command = 0x102;
            break;
        }
        StepLine16(data_0200F3D4);
        gDisplayRegisters.bldy_lo = data_0200F3D4[0];
        break;
    case 0x102:
        state->owner->complete = 1;
        request->command = 3;
        break;
    }
    return 0;
}
