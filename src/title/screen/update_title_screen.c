/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08136084.c
 * Original SHA-256: ef3d194da43813daf785cb69d6f37c60787cde1f8bc2ebd8c3c8d2d8f5ec6122
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct {
    u8 phase;
    u8 unknown_01[0x333];
} Effects08136084;

typedef struct {
    u8 unknown_0000[0x8000];
    u16 palettes[2][256];
    u8 scene[0x21C];
    u32 field_861C;
    Effects08136084 effects;
    u8 unknown_8954[6];
    u16 progress;
    u16 duration;
    u8 first;
    u8 second;
    u8 third;
    u8 fourth;
    u8 field_8962;
    u8 unknown_8963;
    u16 delay;
    u8 next_phase;
    u8 result;
    u16 next_duration;
    u8 unknown_896A[0x1E];
    u8 field_8988;
    u8 unknown_8989[2];
    u8 field_898B;
    u8 unknown_898C;
    u8 field_898D;
} Context08136084;

typedef struct {
    u8 unknown_00[0x4C];
    u8 first;
    u8 second;
} Controls08136084;

typedef struct {
    u8 unknown_00[2];
    u8 field_02;
    u8 field_03;
    u8 field_04;
    u8 field_05;
    u8 unknown_06[2];
    u32 *words;
    u8 *flags;
} Runner08136084;

typedef struct PaletteTransition PaletteTransition;
typedef void (*Clear08136084)(void *, u32);
extern Context08136084 *gTitleWork;
extern Runner08136084 gTitleRoutines;
extern u8 gTitleResult;
extern u8 gOpeningSkipped;
extern Controls08136084 gDisplayRegisters;
extern Clear08136084 gClearBytes[];
extern void *AllocateTitleMemory(u32);
extern u8 GetLoadScreenOrigin(void);
extern void func_08135B40(void);
extern void func_08135E88(void);
extern PaletteTransition *FadePaletteToColors(u16, u16, u16, const u16 *);
extern void SlowTitleFade(PaletteTransition *);
extern u32 UpdateTitleLetters(void *);
extern void m4aSoundVSyncOn(void);
extern void func_08135984(void);
extern void func_08135D6C(void);
extern u16 IsMusicPlaying(void);
extern void PlayMusic(u16);
extern u32 UpdatePushStart(void);
extern u32 StepTitleMenuOpening(void);
extern u8 GetExistingSaves(void);
extern void UpdateTitleMenu(u8 *);
/* The two effects helpers receive the same observed 0x8620 object view. */
extern void StopAllFlyerColors(Effects08136084 *);
extern void UpdateTitleFlyers(Effects08136084 *);
extern void StopAllPaletteEffects(void);
extern PaletteTransition *FadePaletteToBlack(u16, u16, u16);
extern void FreePaletteEffectWhenDone(PaletteTransition *);
extern void FadeOutMusic(u16);
extern void BlendTitle(u16, u16, u8, u8, u8, u8);
extern void FreeTitleMemory(u8 *);
extern void DisposeTitleHeap(void);
extern void RemoveCurrentRoutine(Runner08136084 *);

void UpdateTitleScreen(void *task, u8 *phase)
{
    switch (*phase) {
    case 0:
        gTitleWork = AllocateTitleMemory(0x899C);
        gClearBytes[0](gTitleWork, 0x899C);
        if (GetLoadScreenOrigin() == 2 || gOpeningSkipped == 1)
            *phase = 3;
        else
            *phase = 1;
        gTitleWork->effects.phase = 0;
        break;
    case 1:
        func_08135B40();
        func_08135E88();
        SlowTitleFade(FadePaletteToColors(0, 256, 10, gTitleWork->palettes[0]));
        SlowTitleFade(FadePaletteToColors(256, 256, 10, gTitleWork->palettes[1]));
        *phase = 9;
        gTitleWork->next_phase = 2;
        gTitleWork->delay = 40;
        gTitleWork->field_8988 = 0;
        break;
    case 2:
        if ((u8)UpdateTitleLetters(gTitleWork->scene))
            *phase = 3;
        break;
    case 3:
        m4aSoundVSyncOn();
        func_08135984();
        func_08135D6C();
        {
            Context08136084 *context = gTitleWork;
            context->field_898D = 0;
            context->field_898B = 0;
        }
        if (!(u8)IsMusicPlaying() || GetLoadScreenOrigin() == 2)
            PlayMusic(42);
        SlowTitleFade(FadePaletteToColors(0, 256, 10, gTitleWork->palettes[0]));
        SlowTitleFade(FadePaletteToColors(256, 128, 10, gTitleWork->palettes[1]));
        *phase = 9;
        gTitleWork->next_phase = 5;
        gTitleWork->delay = 40;
        break;
    case 5:
        gTitleWork->effects.unknown_01[0] = 1;
        if (gTitleWork->effects.phase == 0)
            gTitleWork->effects.phase = 1;
        if (!(u8)IsMusicPlaying()) {
            *phase = 10;
            gTitleWork->next_duration = 20;
            gTitleWork->result = 5;
            break;
        }
        if ((u8)UpdatePushStart()) {
            gTitleWork->field_861C = 0;
            *phase = 6;
        }
        break;
    case 6:
        if ((u8)StepTitleMenuOpening()) {
            *phase = 7;
            if (GetExistingSaves())
                gTitleWork->field_8962 = 1;
        }
        break;
    case 7:
        if (!(u8)IsMusicPlaying()) {
            *phase = 10;
            gTitleWork->next_duration = 20;
            gTitleWork->result = 5;
            break;
        }
        UpdateTitleMenu(phase);
        break;
    case 10:
        gTitleWork->effects.phase = 3;
        StopAllFlyerColors(&gTitleWork->effects);
        StopAllPaletteEffects();
        FreePaletteEffectWhenDone(FadePaletteToBlack(0, 512, gTitleWork->next_duration));
        FadeOutMusic(5);
        gTitleWork->delay = gTitleWork->next_duration;
        *phase = 9;
        gTitleWork->next_phase = 0xFF;
        break;
    case 11:
        gTitleWork->effects.phase = 3;
        StopAllFlyerColors(&gTitleWork->effects);
        StopAllPaletteEffects();
        FreePaletteEffectWhenDone(FadePaletteToBlack(0, 512, gTitleWork->next_duration));
        FadeOutMusic(5);
        gTitleWork->duration = gTitleWork->next_duration;
        gTitleWork->progress = 0;
        *phase = 8;
        gTitleWork->next_phase = 0xFF;
        gTitleWork->first = gDisplayRegisters.first;
        gTitleWork->second = gDisplayRegisters.second;
        gTitleWork->third = 0;
        gTitleWork->fourth = 0;
        break;
    case 8:
        BlendTitle(gTitleWork->duration, gTitleWork->progress,
                       gTitleWork->first, gTitleWork->second,
                       gTitleWork->third, gTitleWork->fourth);
        if (gTitleWork->progress >= gTitleWork->duration)
            *phase = gTitleWork->next_phase;
        else
            gTitleWork->progress++;
        break;
    case 9:
        if (gTitleWork->delay == 0)
            *phase = gTitleWork->next_phase;
        else
            gTitleWork->delay--;
        break;
    case 0xFF:
        gTitleResult = gTitleWork->result;
        FreeTitleMemory((u8 *)gTitleWork);
        DisposeTitleHeap();
        RemoveCurrentRoutine(&gTitleRoutines);
        break;
    }
    UpdateTitleFlyers(&gTitleWork->effects);
}
