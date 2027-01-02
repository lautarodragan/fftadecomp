/* 0x0813C0EC UpdateSnowOpening */
#define ADDRESS_0200F3A0 0x0200F3A0
#define ADDRESS_03000940 0x03000940
#define ADDRESS_083A8EAC 0x083A8EAC
#define ADDRESS_083A8FE0 0x083A8FE0
#define ADDRESS_083A8FE8 0x083A8FE8
#define ADDRESS_083A8FF0 0x083A8FF0
#define ADDRESS_083A8FF8 0x083A8FF8
#define ADDRESS_083A9000 0x083A9000
#define ADDRESS_083A9008 0x083A9008
#define ADDRESS_083A9010 0x083A9010
#define ADDRESS_083A9018 0x083A9018
#define ADDRESS_083A9020 0x083A9020
#define ADDRESS_083A9028 0x083A9028
#define ADDRESS_083A9030 0x083A9030
#define ADDRESS_083A9038 0x083A9038
#define ADDRESS_083A9040 0x083A9040
#define ADDRESS_083A9048 0x083A9048
#define ADDRESS_083A9050 0x083A9050

/* Original5044B authored timeline. Raw helper declarations retain each physical caller argument. */
#include "abi/upstream/shubshub/control_flags.h"
struct Rectangle {u16 left,top,right,bottom;};
struct Counted { u8 unknown_0000[0x510]; };
struct CueObject { u8 unknown_00[0x4C]; };
struct SceneOwner { u8 unknown_0000[0x11BC]; };
struct CueDefinition {
    s32 start;
    s32 stop;
    u32 first;
    u32 second;
    u8 kind;
    u8 mode;
    u16 duration;
};
struct SceneWorkspace {
    u8 unknown_0000[0x8364];
    struct Counted first_group;
    u8 second_group[0x2F8];
    u8 unknown_8b6c[0x14];
    u16 skip_timer;
    u8 unknown_8b82[2];
    u8 transition[8];
    u8 rectangles[2][0x24];
    u8 unknown_8bd4[6];
    u8 saved_8bda[0x1DE];
    u8 saved_8db8[0x1E];
    u8 saved_8dd6[0x202];
    s32 tick;
    s32 counters[100];
    u8 cues[100];
    u8 flags[100];
    u8 skipping;
    u8 unknown_9235[3];
    void *skip_transition;
    u8 unknown_923c[0x284];
    struct SceneOwner owners[3];
    struct CueObject cue_objects[5];
};
#define SHADOW gDisplayRegisters
#define W gTitleWork
struct SceneBufferGlobals { u8 prefix[20]; void *first; u8 between[28]; void *second; };
extern struct SceneBufferGlobals gBackground0;
extern struct SceneBufferGlobals gBackground1;
extern struct SceneWorkspace *gTitleWork;
extern void *gClearBytes;
extern u8 gTitleResult,gOpeningSkipped;
struct SceneInputState { u16 prior; u16 pressed; };
extern struct SceneInputState gKeys;
extern const struct CueDefinition cue_table[];
extern const u8 cue_selectors[];
extern u8 gPaletteBuffer[];
extern const u32 cue_timestamps[];
void UpdateSnowOpening(void *,u8 *);
extern void SetRandomSeed(u32);
extern void StopHBlankDma(u32);
extern void RemoveCurrentRoutine(void *);
extern u32 ReadSceneFlag(u32);
extern void * AllocateOpeningMemory(u32);
extern void FreeOpeningMemory(void *);
extern void StartOpeningActor(u32);
extern void UpdateOpeningActors(void);
extern u32 UpdateOpeningTitles(void *, void *, void *, void *);
extern void SlowOpeningFade(void *);
extern void StepOpeningWindow(void *);
extern u32 ScrollOpeningBackground(u32,u32,u32,s32,s32,s32,s32);
extern void FillWithSnow(void *,u32,u32,u32,u32);
extern void UpdateSnow(void *,u32,u32,u32);
extern void StartOpeningGlow(void *,u32,u32,u32,u32,u32);
extern void StepOpeningGlow(void *);
extern void StepOpeningBrightness(void *);
extern void InitializeOpeningWindow(void *,const void *,u32,u32);
extern void MoveOpeningWindow(void *,const void *,u32);
extern void ShowOpeningWindow(void *,const void *,u32);
extern void SetOpeningWindowState(void *,u32);
extern void GetOpeningWindow(void *,struct Rectangle *);
extern void SetOpeningAnimationLoop(void *,u32);
extern void InitializeSnow(void *,const void *,u32,u32,u32,u32,u32,u32,u32,s32,u32,u32);
extern void StartSnow(void *,const void *);
extern void SetSnowSwing(void *,u32);
extern void SetSnowDrawMode(void *,u32);
extern void SetSnowRegion(void *,const struct Rectangle *);
extern void ResetOpeningGlow(void *);
extern void StopOpeningGlow(void *);
extern void ResetOpeningBrightness(void *);
extern void SetOpeningBrightnessState(void *,u32);
extern void StartOpeningBrightness(void *,u32,u32,u32,u32);
extern void PlayMusic(u32);
extern u32 IsMusicPlaying(void);
extern void CpuSet(const void *,void *,u32);
extern void CallClearViaR2(void *,u32,void *);
extern void * FadePaletteToBlack(u32,u32,u32);
extern void * FadePaletteToWhite(u32,u32,u32);
extern void * FadePaletteToColors(u32,u32,u32,const void *);
extern void StopAllPaletteEffects(void);
extern void FreePaletteEffectWhenDone(void *);
extern void InitializeOpeningPictures(void);
extern void LoadOpeningPicture1(void);
extern void ShowOpeningTown(void);
extern void LoadOpeningTownSecondHalf_Maybe(void);
extern void m4aSoundVSyncOn(void);
extern void InitializeOpeningDisplay(void);
extern void LoadOpeningTown(void);
extern void LoadOpeningPicture5(void);
extern void LoadOpeningPicture2(void);
extern void LoadOpeningPicture3(void);
extern void LoadOpeningPicture4(void);
extern void FrameOpeningPicture(void);

/* A clear through the callback cell, whose address is taken first. */
#define CLEAR_ONE(target, bytes) { \
        void *const *cell = (void *const *)&gClearBytes; \
        CallClearViaR2((target), (bytes), *cell); \
    }
/* The same as one statement, for the runs of clears. */
#define CLEAR_RANGE(target, bytes) do CLEAR_ONE(target, bytes) while (0)

void UpdateSnowOpening(void *unused, u8 *state)
{
    u16 first_fill;
    u16 second_fill;
    volatile u16 *fill;
    struct Rectangle rectangle;
    u8 i;

    switch (*state) {
    case 0x0:
        SetRandomSeed(0x31A);
        W = AllocateOpeningMemory(0xCB70);
        CLEAR_ONE(W, 0xCB70);
        CLEAR_RANGE(W->counters, 0x190);
        CLEAR_RANGE(W->cues, 0x64);
        CLEAR_RANGE(W->flags, 0x64);
        ResetOpeningBrightness(&W->transition);
        m4aSoundVSyncOn();
        InitializeOpeningDisplay();
        LoadOpeningTown();
        SetSnowDrawMode(&W->owners[0], 0);
        SetSnowDrawMode(&W->owners[1], 0);
        SetSnowDrawMode(&W->owners[2], 0);
        InitializeOpeningWindow(&W->rectangles[0], (const void *)ADDRESS_083A9008, 0, 0);
        InitializeOpeningWindow(&W->rectangles[1], (const void *)ADDRESS_083A9008, 1, 0);
        ShowOpeningWindow(&W->rectangles[0], 0, 0);
        SHADOW.bg0hofs = 0xFFB0;
        SHADOW.bg0vofs = 0xFFF8;
        W->tick = 0;
        *state = 1;
        for (i = 0; i < 5; i++)
            ResetOpeningGlow(&W->cue_objects[i]);
        break;
    case 0x1:
        if (W->tick == 0x3C && W->skipping == 0 && (u8)ReadSceneFlag(0x44) == 0)
            W->flags[0] = 1;
        if (W->tick == 1 && W->skipping == 0)
            W->flags[1] = 1;
        if (W->tick == 1 && W->skipping == 0)
            W->flags[2] = 1;
        if (W->tick == 0x3C && W->skipping == 0)
            W->flags[3] = 1;
        if (W->tick == 0xF0 && W->skipping == 0)
            W->flags[4] = 1;
        if (W->tick == 0x14A && W->skipping == 0)
            W->flags[5] = 1;
        if (W->tick == 0x14E && W->skipping == 0)
            W->flags[6] = 1;
        if (W->tick == 0x14F && W->skipping == 0)
            W->flags[7] = 1;
        if (W->tick == 0x1FE && W->skipping == 0)
            W->flags[8] = 1;
        if (W->tick == 0x294 && W->skipping == 0)
            W->flags[9] = 1;
        if (W->tick == 0x2D0 && W->skipping == 0)
            W->flags[10] = 1;
        if (W->skipping == 0) {
            for (i = 0; i < 5; i++) {
                if (cue_table[i].start == W->tick)
                    StartOpeningGlow(&W->cue_objects[i], cue_table[i].kind, cue_table[i].first,
                                   cue_table[i].second, cue_table[i].duration, cue_table[i].mode);
                else if (cue_table[i].stop == W->tick)
                    StopOpeningGlow(&W->cue_objects[i]);
                StepOpeningGlow(&W->cue_objects[i]);
            }
        }
        if (W->flags[0] != 0) {
            W->flags[0] = UpdateOpeningTitles(W->cues, &W->cues[1], W->counters, &W->counters[1]);
        }
        if (W->flags[1] != 0) {
            SlowOpeningFade(FadePaletteToColors(1, 0xEF, 0x1E, W->saved_8bda));
            SlowOpeningFade(FadePaletteToColors(0xFF, 1, 0x1E, W->saved_8dd6));
            SlowOpeningFade(FadePaletteToColors(0xF0, 0xF, 0x1E, W->saved_8db8));
            W->flags[1] = 0;
        }
        if (W->flags[2] != 0) {
            W->flags[2] = ScrollOpeningBackground(0, 0x12C, (u16)W->counters[2], -80, -8, -0x50, 0x68);
            W->counters[2]++;
        }
        if (W->flags[3] != 0) {
            if ((ReadSceneFlag(0x44) << 0x18) == 0) {
                PlayMusic(0x2A);
            }
            W->flags[3] = 0;
            SetSnowDrawMode(&W->owners[0], 1);
            InitializeSnow(&W->owners[0], (const void *)ADDRESS_083A8FE0, 0, 0x2BC, 0x19, 0, 0, 0, 2, -1, 0, 0);
            StartSnow(&W->owners[0], (const void *)ADDRESS_083A8EAC);
        }
        if (W->flags[4] != 0) {
            SlowOpeningFade(FadePaletteToWhite(1, 0xEF, 0x19));
            W->flags[4] = 0;
        }
        if (W->flags[5] != 0) {
            ShowOpeningTown();
            W->flags[5] = 0;
        }
        if (W->flags[6] != 0) {
            LoadOpeningTownSecondHalf_Maybe();
            SlowOpeningFade(FadePaletteToColors(1, 0xEF, 0x19, W->saved_8bda));
            InitializeSnow(&W->owners[1], (const void *)ADDRESS_083A8FE8, 6, 0x2BC, 0x19, 4, 1, 2, 2, -1, 0, 0);
            SetSnowDrawMode(&W->owners[1], 1);
            W->flags[6] = 0;
        }
        if (W->flags[7] != 0) {
            W->flags[7] = ScrollOpeningBackground(0, 0xF0, (u16)W->counters[3], -72, -8, -0x48, 0x68);
            W->counters[3]++;
        }
        if (W->flags[8] != 0) {
            MoveOpeningWindow(&W->rectangles[0], (const void *)ADDRESS_083A9010, 0x32);
            W->flags[8] = 0;
        }
        if (W->flags[9] != 0) {
            for (i = 0; i < 5; i++)
                StopOpeningGlow(&W->cue_objects[i]);
            StopAllPaletteEffects();
            SlowOpeningFade(FadePaletteToBlack(0x170, 0x50, 0xA));
            SlowOpeningFade(FadePaletteToBlack(1, 0xEF, 0xA));
            SlowOpeningFade(FadePaletteToBlack(0x160, 0x10, 0xA));
            W->flags[9] = 0;
        }
        if (W->flags[10] != 0) {
            fill = &first_fill;
            *fill = 0;
            CpuSet(&first_fill, gPaletteBuffer, 0x01000100);
            fill = &second_fill;
            *fill = 0;
            CpuSet(&second_fill, gPaletteBuffer + 512, 0x01000100);
            SetSnowDrawMode(&W->owners[0], 0);
            SetSnowDrawMode(&W->owners[1], 0);
            *state = 2;
        }
        break;
    case 0x2:
        SetOpeningWindowState(&W->rectangles[0], 0);
        SetOpeningWindowState(&W->rectangles[1], 0);
        CLEAR_RANGE(W->counters, 0x190);
        CLEAR_RANGE(W->cues, 0x64);
        CLEAR_RANGE(W->flags, 0x64);
        CLEAR_RANGE(W->unknown_8b6c, 0x14);
        StopAllPaletteEffects();
        InitializeOpeningPictures();
        LoadOpeningPicture1();
        SetSnowSwing(&W->owners[0], 0);
        SetRandomSeed(9);
        InitializeSnow(&W->owners[1], (const void *)ADDRESS_083A9018, 6, 0xFA, 0x32, 4, 1, 1, 2, -1, 0, 0);
        FillWithSnow(&W->owners[1], 0x64, 0x46, 0x100, 0x10);
        *state = 3;
        break;
    case 0x3:
        for (i = 0; i < 40; i++) {
            if (W->tick == cue_timestamps[i] && (W->skipping == 0 || cue_selectors[i] == 0))
                W->flags[i] = 1;
        }
        if (W->flags[0] != 0) {
            ShowOpeningWindow(&W->rectangles[0], (const void *)ADDRESS_083A9018, 0);
            SetSnowDrawMode(&W->owners[1], 1);
            StartOpeningBrightness(&W->transition, 0x10, 0, 0xD1, 0x3C);
            W->flags[0] = 0;
        }
        if (W->flags[1] != 0) {
            InitializeOpeningWindow(&W->rectangles[0], (const void *)ADDRESS_083A9018, 0, 0);
            MoveOpeningWindow(&W->rectangles[0], (const void *)ADDRESS_083A9020, 0xB4);
            W->flags[1] = 0;
        }
        if (W->flags[3] != 0) {
            StartOpeningBrightness(&W->transition, 0, 0x10, 0xD1, 0x28);
            W->flags[3] = 0;
        }
        if (W->flags[2] != 0) {
            GetOpeningWindow(&W->rectangles[0], &rectangle);
            rectangle.left = (u16) (rectangle.left - 0x10);
            rectangle.top = (u16) (rectangle.top - 0x10);
            rectangle.right = (u16) (rectangle.right + 0x10);
            rectangle.bottom = (u16) (rectangle.bottom + 0x10);
            SetSnowRegion(&W->owners[1], &rectangle);
        }
        if (W->flags[4] != 0) {
            SetSnowDrawMode(&W->owners[1], 0);
            CLEAR_ONE(gBackground0.first, 0x800);
            W->flags[4] = 0;
            W->flags[2] = 0;
            SetOpeningWindowState(&W->rectangles[0], 0);
        }
        if (W->flags[5] != 0) {
            StartOpeningActor(0);
            W->flags[5] = 0;
        }
        if (W->flags[6] != 0) {
            StartOpeningActor(1);
            W->flags[6] = 0;
        }
        if (W->flags[7] != 0) {
            StartOpeningActor(3);
            W->flags[7] = 0;
        }
        if (W->flags[8] != 0) {
            StartOpeningActor(4);
            W->flags[8] = 0;
        }
        if (W->flags[9] != 0) {
            StartOpeningActor(2);
            W->flags[9] = 0;
        }
        if (W->flags[10] != 0) {
            LoadOpeningPicture5();
            SetRandomSeed(2);
            InitializeSnow(&W->owners[2], (const void *)ADDRESS_083A8FF0, 6, 0xFA, 0x19, 4, 1, 1, 2, 1, 0x88, 0x10);
            FillWithSnow(&W->owners[2], 0x64, 0x46, 0x100, 0xC);
            SetSnowDrawMode(&W->owners[2], 1);
            InitializeOpeningWindow(&W->rectangles[1], (const void *)ADDRESS_083A9028, 1, 0);
            ShowOpeningWindow(&W->rectangles[1], (const void *)ADDRESS_083A9028, 0);
            StartOpeningBrightness(&W->transition, 0x10, 0, 0xD2, 0x28);
            SHADOW.winin_lo &= ~0x20;
            SHADOW.winin_hi |= 0x20;
            W->flags[10] = 0;
        }
        if (W->flags[11] != 0) {
            W->flags[11] = ScrollOpeningBackground(1, 0xB4, (u16)W->counters[1], -0x88, -0x10, -0x60, 0x18);
            W->counters[1]++;
        }
        if (W->flags[12] != 0) {
            StartOpeningBrightness(&W->transition, 0, 0x10, 0xD2, 0x28);
            SHADOW.winin_lo &= ~0x20;
            SHADOW.winin_hi |= 0x20;
            W->flags[12] = 0;
        }
        if (W->flags[13] != 0) {
            SetSnowDrawMode(&W->owners[2], 0);
            CLEAR_ONE(gBackground1.first, 0x800);
            W->flags[13] = 0;
            SetOpeningWindowState(&W->rectangles[1], 0);
        }
        if (W->flags[14] != 0) {
            StartOpeningActor(5);
            W->flags[14] = 0;
        }
        if (W->flags[15] != 0) {
            StartOpeningActor(6);
            W->flags[15] = 0;
        }
        if (W->flags[16] != 0) {
            SetOpeningAnimationLoop(&W->first_group, 2);
            W->flags[16] = 0;
        }
        if (W->flags[17] != 0) {
            LoadOpeningPicture2();
            SetRandomSeed(2);
            InitializeSnow(&W->owners[1], (const void *)ADDRESS_083A8FF8, 6, 0xFA, 0x19, 4, 1, 1, 2, 0, 0x20, 0x28);
            FillWithSnow(&W->owners[1], 0x64, 0x46, 0x100, 0xC);
            SetSnowDrawMode(&W->owners[1], 1);
            InitializeOpeningWindow(&W->rectangles[0], (const void *)ADDRESS_083A9030, 0, 0);
            ShowOpeningWindow(&W->rectangles[0], (const void *)ADDRESS_083A9030, 0);
            StartOpeningBrightness(&W->transition, 0x10, 0, 0xD1, 0x28);
            SHADOW.winin_hi &= ~0x20;
            SHADOW.winin_lo |= 0x20;
            W->flags[17] = 0;
        }
        if (W->flags[18] != 0) {
            W->flags[18] = ScrollOpeningBackground(0, 0xF0, (u16)W->counters[2], -32, -0x28, -0x20, 8);
            W->counters[2]++;
        }
        if (W->flags[19] != 0) {
            SHADOW.winin_hi &= ~0x20;
            SHADOW.winin_lo |= 0x20;
            StartOpeningBrightness(&W->transition, 0, 0x10, 0xD1, 0x28);
            SHADOW.winin_hi |= 0x20;
            SHADOW.winin_lo |= 0x20;
            W->flags[19] = 0;
        }
        if (W->flags[20] != 0) {
            SetSnowDrawMode(&W->owners[1], 0);
            SetOpeningWindowState(&W->rectangles[0], 0);
            CLEAR_ONE(gBackground0.first, 0x800);
            W->flags[20] = 0;
        }
        if (W->flags[21] != 0) {
            StartOpeningActor(7);
            W->flags[21] = 0;
        }
        if (W->flags[22] != 0) {
            StartOpeningActor(8);
            W->flags[22] = 0;
        }
        if (W->flags[23] != 0) {
            LoadOpeningPicture3();
            SetRandomSeed(0xB);
            InitializeSnow(&W->owners[2], (const void *)ADDRESS_083A9000, 6, 0xFA, 0x32, 4, 1, 1, 2, 1, 0x58, 8);
            FillWithSnow(&W->owners[2], 0x64, 0x46, 0x100, 0x10);
            SetSnowDrawMode(&W->owners[2], 1);
            InitializeOpeningWindow(&W->rectangles[1], (const void *)ADDRESS_083A9038, 1, 0);
            ShowOpeningWindow(&W->rectangles[1], (const void *)ADDRESS_083A9038, 0);
            StartOpeningBrightness(&W->transition, 0x10, 0, 0xD2, 0x3C);
            W->flags[23] = 0;
        }
        if (W->flags[24] != 0) {
            W->flags[24] = ScrollOpeningBackground(1, 0xF0, (u16)W->counters[3], -0x58, -8, -0x68, -0x20);
            W->counters[3]++;
        }
        if (W->flags[25] != 0) {
            StartOpeningBrightness(&W->transition, 0, 0x10, 0xD2, 0x3C);
            W->flags[25] = 0;
        }
        if (W->flags[26] != 0) {
            SetSnowDrawMode(&W->owners[2], 0);
            SetOpeningWindowState(&W->rectangles[1], 0);
            CLEAR_ONE(gBackground1.first, 0x800);
            W->flags[26] = 0;
        }
        if (W->flags[27] != 0) {
            StartOpeningActor(9);
            W->flags[27] = 0;
        }
        if (W->flags[28] != 0) {
            StartOpeningActor(0xA);
            W->flags[28] = 0;
        }
        if (W->flags[29] != 0) {
            StartOpeningActor(0xB);
            W->flags[29] = 0;
        }
        if (W->flags[30] != 0) {
            StartOpeningActor(0xC);
            W->flags[30] = 0;
        }
        if (W->flags[31] != 0) {
            LoadOpeningPicture4();
            W->flags[31] = 0;
        }
        if (W->flags[32] != 0) {
            InitializeOpeningWindow(&W->rectangles[0], (const void *)ADDRESS_083A9040, 0, 0);
            MoveOpeningWindow(&W->rectangles[0], (const void *)ADDRESS_083A9048, 0xB4);
            StartOpeningBrightness(&W->transition, 0x10, 0, 0xD1, 0x64);
            W->flags[32] = 0;
        }
        if (W->flags[34] != 0) {
            FrameOpeningPicture();
            W->flags[34] = 0;
        }
        if (W->flags[35] != 0) {
            FreePaletteEffectWhenDone(FadePaletteToWhite(0, 0x60, 0x3C));
            FreePaletteEffectWhenDone(FadePaletteToWhite(0x100, 0x60, 0x3C));
            FreePaletteEffectWhenDone(FadePaletteToWhite(0x190, 0x30, 0x3C));
            FreePaletteEffectWhenDone(FadePaletteToWhite(0xFE, 1, 0x3C));
            SetOpeningAnimationLoop(&W->second_group, 2);
            InitializeOpeningWindow(&W->rectangles[0], (const void *)ADDRESS_083A9048, 0, 0);
            MoveOpeningWindow(&W->rectangles[0], (const void *)ADDRESS_083A9050, 0x3C);
            W->flags[35] = 0;
        }
        if (W->flags[33] != 0) {
            W->flags[33] = ScrollOpeningBackground(0, 0xB4, (u16)W->counters[10], -0xA, -0x28, -0x40, -0x18);
            W->counters[10]++;
        }
        if (W->flags[36] != 0) {
            StartOpeningActor(0xD);
            W->flags[36] = 0;
        }
        if (W->flags[38] != 0) {
            StartOpeningActor(0xF);
            W->flags[38] = 0;
        }
        if (W->flags[37] != 0) {
            StartOpeningActor(0xE);
            W->flags[37] = 0;
        }
        if (W->flags[39] != 0) {
            *state = 0xFF;
            W->flags[39] = 0;
        }
        break;
    case 0x4:
        gOpeningSkipped = 1;
        StopAllPaletteEffects();
        gTitleResult = 0xFF;
        FreeOpeningMemory(gTitleWork);
        StopHBlankDma(0);
        StopHBlankDma(3);
        RemoveCurrentRoutine((void *)ADDRESS_0200F3A0);
        break;
    case 0xFF:
        StopAllPaletteEffects();
        gTitleResult = 2;
        FreeOpeningMemory(gTitleWork);
        StopHBlankDma(0);
        StopHBlankDma(3);
        RemoveCurrentRoutine((void *)ADDRESS_0200F3A0);
        break;
    }
    UpdateSnow(&W->owners[0], 0x64, 0x40, 0x100);
    UpdateSnow(&W->owners[1], 0x64, 0x46, 0x100);
    UpdateSnow(&W->owners[2], 0x64, 0x46, 0x100);
    UpdateOpeningActors();
    StepOpeningWindow(&W->rectangles[0]);
    StepOpeningWindow(&W->rectangles[1]);
    W->tick++;
    if (W->skipping == 0) {
        if ((gKeys.pressed & 8) && (u8)IsMusicPlaying() == 1
            && (u8)ReadSceneFlag(0x44) == 0) {
            StopAllPaletteEffects();
            W->skip_transition = FadePaletteToWhite(0, 0x200, 8);
            SlowOpeningFade(W->skip_transition);
            SetOpeningBrightnessState(&W->transition, 0);
            SHADOW.bldy_lo = 0;
            W->skip_timer = 0;
            W->skipping = 1;
        }
    } else {
        if (++W->skip_timer > 7)
            *state = 4;
    }
    StepOpeningBrightness(&W->transition);
}
