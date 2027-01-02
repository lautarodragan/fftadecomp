/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08127D0C.c
 * Original SHA-256: b60c39bbffbe032940a3921624ac542df6ca55a9882cdf6bff2791993dcc9a10
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

/* 08127D0C .. 0812800C: 768 bytes. */
typedef struct {
    u8 unknown_00[6];
    u8 complete;
} Completion;

typedef struct {
    u16 value;
    u8 unknown_02[22];
} Ramp;

typedef struct {
    u16 opcode;
    u16 unknown_02;
    Completion *completion;
    u32 target;
    u8 unknown_0C[8];
    u16 duration;
    u16 channels;
} Command;

typedef struct {
    Completion *completion;
    u32 target;
    s16 duration;
    u8 channels;
    u8 unknown_0B;
    Ramp first;
    Ramp second;
    Ramp third;
} Transition;

extern u32 GetSceneVolume(void);
extern void SetSceneVolume(u32 value, u8 selected);
extern u16 IsMusicPlaying(void);
extern u32 IsSoundPlaying(u16 selector);
extern void InitializeLine16(Ramp *ramp, u16 first, u16 second, u16 target,
                          s16 duration);
extern void StepLine16(Ramp *ramp);
extern u32 IsLineDone16(const void *ramp);
extern void SetMusicVolume(float volume);
extern void SetSoundVolume(u16 selector, float volume);
extern void m4aMPlayAllStop(void);
extern void StopMusic(void);
extern void StopSound(u16 channel);

s32 UpdateSceneVolumeFade(void *context, Command *command, Transition *transition)
{
    switch (command->opcode) {
    case 0:
        transition->completion = command->completion;
        transition->target = command->target;
        transition->duration = command->duration;
        transition->channels = command->channels;
        break;
    case 256:
        {
            u32 current = GetSceneVolume();

            if ((transition->channels & 1) && (u8)IsMusicPlaying())
                InitializeLine16(&transition->first, current & 0xFF, 0,
                              (u8)transition->target,
                              transition->duration);
            if ((transition->channels & 2) && (u8)IsSoundPlaying(1))
                InitializeLine16(&transition->second, (current >> 8) & 0xFF, 0,
                              (transition->target >> 8) & 0xFF,
                              transition->duration);
            if ((transition->channels & 4) && (u8)IsSoundPlaying(2))
                InitializeLine16(&transition->third, (current >> 16) & 0xFF, 0,
                              (transition->target >> 16) & 0xFF,
                              transition->duration);
            command->opcode = 257;
        }
    case 257:
        {
            u8 selected = 0;
            u8 finished = 0;
            u8 inactive = 0;
            u32 packed = 0;
            u8 value;

            if (transition->channels & 1) {
                if ((u8)IsMusicPlaying()) {
                    Ramp *ramp = &transition->first;

                    StepLine16(ramp);
                    value = transition->first.value;
                    if (value > 9)
                        SetMusicVolume((float)(value / 100.0));
                    packed = value;
                    finished = IsLineDone16(ramp);
                } else {
                    packed = (u8)transition->target;
                    inactive = 1;
                }
                selected |= 1;
            } else {
                inactive = 1;
            }
            if (transition->channels & 2) {
                if ((u8)IsSoundPlaying(1)) {
                    Ramp *ramp = &transition->second;

                    StepLine16(ramp);
                    value = transition->second.value;
                    if (value > 9)
                        SetSoundVolume(1, (float)(value / 100.0));
                    packed |= value << 8;
                    finished = IsLineDone16(ramp);
                } else {
                    packed |= (u8)transition->target << 8;
                    inactive |= 2;
                }
                selected |= 2;
            } else {
                inactive |= 2;
            }
            if (transition->channels & 4) {
                if ((u8)IsSoundPlaying(2)) {
                    Ramp *ramp = &transition->third;

                    StepLine16(ramp);
                    value = transition->third.value;
                    if (value > 9)
                        SetSoundVolume(2, (float)(value / 100.0));
                    packed |= value << 16;
                    finished = IsLineDone16(ramp);
                } else {
                    packed |= (u8)transition->target << 16;
                    inactive |= 4;
                }
                selected |= 4;
            } else {
                inactive |= 4;
            }
            inactive |= 8;
            if (selected)
                SetSceneVolume(packed, selected);
            if (finished || inactive == 15)
                command->opcode = 258;
        }
        break;
    case 258:
        {
            u32 current = GetSceneVolume();

            if (current == 0) {
                m4aMPlayAllStop();
            } else {
                if ((transition->channels & 1) && !(current & 0xFF))
                    StopMusic();
                if ((transition->channels & 2) && !(current & 0xFF00))
                    StopSound(1);
                if ((transition->channels & 4) && !(current & 0xFF0000))
                    StopSound(2);
            }
            transition->completion->complete = 1;
            command->opcode = 3;
        }
        break;
    }
    return 0;
}
