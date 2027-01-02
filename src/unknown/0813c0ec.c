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
#define SHADOW g_control_flags_03000940
#define W scene_workspace
struct SceneBufferGlobals { u8 prefix[20]; void *first; u8 between[28]; void *second; };
extern struct SceneBufferGlobals scene_buffers __asm__("scene_buffers");
extern struct SceneBufferGlobals scene_buffers_second __asm__("scene_buffers_second");
extern struct SceneWorkspace *scene_workspace;
extern void *clear_callback;
extern u8 scene_mode,local_exit_flag;
struct SceneInputState { u16 prior; u16 pressed; };
extern struct SceneInputState scene_input_state __asm__("scene_input_state");
extern const struct CueDefinition cue_table[];
extern const u8 cue_selectors[];
extern u8 scene_palette_buffer[];
extern const u32 cue_timestamps[];
void AdvanceAuthoredSceneTimeline(void *,u8 *) asm("CoreRegistered40_0013C0EC");
extern void Cue(u32);
extern void RemoveHook(u32);
extern void ReleaseSceneTask(void *);
extern u32 ReadSceneFlag(u32);
extern void * RequestSceneWorkspace(u32);
extern void ReleaseSceneWorkspace(void *);
extern void SetAuthoredSelector(u32);
extern void RefreshSceneAux(void);
extern u32 AdvanceSceneCue(void *, void *, void *, void *);
extern void QueueTransition(void *);
extern void AdvanceRectangle(void *);
extern u32 AdvanceCoordinateCue(u32,u32,u32,s32,s32,s32,s32);
extern void ConfigureOwnerMotion(void *,u32,u32,u32,u32);
extern void DrawOwner(void *,u32,u32,u32);
extern void BeginCueObject(void *,u32,u32,u32,u32,u32);
extern void AdvanceCueObject(void *);
extern void AdvanceTransition(void *);
extern void InitializeRectangle(void *,const void *,u32,u32);
extern void ConfigureRectangle(void *,const void *,u32);
extern void BindRectangle(void *,const void *,u32);
extern void SetRectangleActive(void *,u32);
extern void ReadRectangle(void *,struct Rectangle *);
extern void SetOwnerMode(void *,u32);
extern void InitializeOwner(void *,const void *,u32,u32,u32,u32,u32,u32,u32,s32,u32,u32);
extern void BindOwnerSequence(void *,const void *);
extern void SetOwnerState(void *,u32);
extern void SetOwnerActive(void *,u32);
extern void SetOwnerRectangle(void *,const struct Rectangle *);
extern void InitializeCueObject(void *);
extern void StopCueObject(void *);
extern void InitializeTransition(void *);
extern void SetTransitionMode(void *,u32);
extern void ConfigureTransition(void *,u32,u32,u32,u32);
extern void ShowSceneText(u32);
extern u32 ReadSceneConnection(void);
extern void CopyHalfwords(const void *,void *,u32);
extern void CallClearViaR2(void *,u32,void *);
extern void * BeginTransitionVariant(u32,u32,u32);
extern void * BeginTransition(u32,u32,u32);
extern void * BeginSavedTransition(u32,u32,u32,const void *);
extern void ResetSceneResources(void);
extern void ActivateTransition(void *);
extern void SceneOperation_13f438(void);
extern void SceneOperation_13f794(void);
extern void SceneOperation_13fc24(void);
extern void SceneOperation_13fc8c(void);
extern void SceneOperation_1457fc(void);
extern void SceneOperation_13f22c(void);
extern void SceneOperation_13f604(void);
extern void SceneOperation_13fcf0(void);
extern void SceneOperation_13f898(void);
extern void SceneOperation_13f934(void);
extern void SceneOperation_13f9f8(void);
extern void SceneOperation_13faa0(void);

/* A clear through the callback cell, whose address is taken first. */
#define CLEAR_ONE(target, bytes) { \
        void *const *cell = (void *const *)&clear_callback; \
        CallClearViaR2((target), (bytes), *cell); \
    }
/* The same as one statement, for the runs of clears. */
#define CLEAR_RANGE(target, bytes) do CLEAR_ONE(target, bytes) while (0)

void AdvanceAuthoredSceneTimeline(void *unused, u8 *state)
{
    u16 first_fill;
    u16 second_fill;
    volatile u16 *fill;
    struct Rectangle rectangle;
    u8 i;

    switch (*state) {
    case 0x0:
        Cue(0x31A);
        W = RequestSceneWorkspace(0xCB70);
        CLEAR_ONE(W, 0xCB70);
        CLEAR_RANGE(W->counters, 0x190);
        CLEAR_RANGE(W->cues, 0x64);
        CLEAR_RANGE(W->flags, 0x64);
        InitializeTransition(&W->transition);
        SceneOperation_1457fc();
        SceneOperation_13f22c();
        SceneOperation_13f604();
        SetOwnerActive(&W->owners[0], 0);
        SetOwnerActive(&W->owners[1], 0);
        SetOwnerActive(&W->owners[2], 0);
        InitializeRectangle(&W->rectangles[0], (const void *)ADDRESS_083A9008, 0, 0);
        InitializeRectangle(&W->rectangles[1], (const void *)ADDRESS_083A9008, 1, 0);
        BindRectangle(&W->rectangles[0], 0, 0);
        SHADOW.bg0hofs = 0xFFB0;
        SHADOW.bg0vofs = 0xFFF8;
        W->tick = 0;
        *state = 1;
        for (i = 0; i < 5; i++)
            InitializeCueObject(&W->cue_objects[i]);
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
                    BeginCueObject(&W->cue_objects[i], cue_table[i].kind, cue_table[i].first,
                                   cue_table[i].second, cue_table[i].duration, cue_table[i].mode);
                else if (cue_table[i].stop == W->tick)
                    StopCueObject(&W->cue_objects[i]);
                AdvanceCueObject(&W->cue_objects[i]);
            }
        }
        if (W->flags[0] != 0) {
            W->flags[0] = AdvanceSceneCue(W->cues, &W->cues[1], W->counters, &W->counters[1]);
        }
        if (W->flags[1] != 0) {
            QueueTransition(BeginSavedTransition(1, 0xEF, 0x1E, W->saved_8bda));
            QueueTransition(BeginSavedTransition(0xFF, 1, 0x1E, W->saved_8dd6));
            QueueTransition(BeginSavedTransition(0xF0, 0xF, 0x1E, W->saved_8db8));
            W->flags[1] = 0;
        }
        if (W->flags[2] != 0) {
            W->flags[2] = AdvanceCoordinateCue(0, 0x12C, (u16)W->counters[2], -80, -8, -0x50, 0x68);
            W->counters[2]++;
        }
        if (W->flags[3] != 0) {
            if ((ReadSceneFlag(0x44) << 0x18) == 0) {
                ShowSceneText(0x2A);
            }
            W->flags[3] = 0;
            SetOwnerActive(&W->owners[0], 1);
            InitializeOwner(&W->owners[0], (const void *)ADDRESS_083A8FE0, 0, 0x2BC, 0x19, 0, 0, 0, 2, -1, 0, 0);
            BindOwnerSequence(&W->owners[0], (const void *)ADDRESS_083A8EAC);
        }
        if (W->flags[4] != 0) {
            QueueTransition(BeginTransition(1, 0xEF, 0x19));
            W->flags[4] = 0;
        }
        if (W->flags[5] != 0) {
            SceneOperation_13fc24();
            W->flags[5] = 0;
        }
        if (W->flags[6] != 0) {
            SceneOperation_13fc8c();
            QueueTransition(BeginSavedTransition(1, 0xEF, 0x19, W->saved_8bda));
            InitializeOwner(&W->owners[1], (const void *)ADDRESS_083A8FE8, 6, 0x2BC, 0x19, 4, 1, 2, 2, -1, 0, 0);
            SetOwnerActive(&W->owners[1], 1);
            W->flags[6] = 0;
        }
        if (W->flags[7] != 0) {
            W->flags[7] = AdvanceCoordinateCue(0, 0xF0, (u16)W->counters[3], -72, -8, -0x48, 0x68);
            W->counters[3]++;
        }
        if (W->flags[8] != 0) {
            ConfigureRectangle(&W->rectangles[0], (const void *)ADDRESS_083A9010, 0x32);
            W->flags[8] = 0;
        }
        if (W->flags[9] != 0) {
            for (i = 0; i < 5; i++)
                StopCueObject(&W->cue_objects[i]);
            ResetSceneResources();
            QueueTransition(BeginTransitionVariant(0x170, 0x50, 0xA));
            QueueTransition(BeginTransitionVariant(1, 0xEF, 0xA));
            QueueTransition(BeginTransitionVariant(0x160, 0x10, 0xA));
            W->flags[9] = 0;
        }
        if (W->flags[10] != 0) {
            fill = &first_fill;
            *fill = 0;
            CopyHalfwords(&first_fill, scene_palette_buffer, 0x01000100);
            fill = &second_fill;
            *fill = 0;
            CopyHalfwords(&second_fill, scene_palette_buffer + 512, 0x01000100);
            SetOwnerActive(&W->owners[0], 0);
            SetOwnerActive(&W->owners[1], 0);
            *state = 2;
        }
        break;
    case 0x2:
        SetRectangleActive(&W->rectangles[0], 0);
        SetRectangleActive(&W->rectangles[1], 0);
        CLEAR_RANGE(W->counters, 0x190);
        CLEAR_RANGE(W->cues, 0x64);
        CLEAR_RANGE(W->flags, 0x64);
        CLEAR_RANGE(W->unknown_8b6c, 0x14);
        ResetSceneResources();
        SceneOperation_13f438();
        SceneOperation_13f794();
        SetOwnerState(&W->owners[0], 0);
        Cue(9);
        InitializeOwner(&W->owners[1], (const void *)ADDRESS_083A9018, 6, 0xFA, 0x32, 4, 1, 1, 2, -1, 0, 0);
        ConfigureOwnerMotion(&W->owners[1], 0x64, 0x46, 0x100, 0x10);
        *state = 3;
        break;
    case 0x3:
        for (i = 0; i < 40; i++) {
            if (W->tick == cue_timestamps[i] && (W->skipping == 0 || cue_selectors[i] == 0))
                W->flags[i] = 1;
        }
        if (W->flags[0] != 0) {
            BindRectangle(&W->rectangles[0], (const void *)ADDRESS_083A9018, 0);
            SetOwnerActive(&W->owners[1], 1);
            ConfigureTransition(&W->transition, 0x10, 0, 0xD1, 0x3C);
            W->flags[0] = 0;
        }
        if (W->flags[1] != 0) {
            InitializeRectangle(&W->rectangles[0], (const void *)ADDRESS_083A9018, 0, 0);
            ConfigureRectangle(&W->rectangles[0], (const void *)ADDRESS_083A9020, 0xB4);
            W->flags[1] = 0;
        }
        if (W->flags[3] != 0) {
            ConfigureTransition(&W->transition, 0, 0x10, 0xD1, 0x28);
            W->flags[3] = 0;
        }
        if (W->flags[2] != 0) {
            ReadRectangle(&W->rectangles[0], &rectangle);
            rectangle.left = (u16) (rectangle.left - 0x10);
            rectangle.top = (u16) (rectangle.top - 0x10);
            rectangle.right = (u16) (rectangle.right + 0x10);
            rectangle.bottom = (u16) (rectangle.bottom + 0x10);
            SetOwnerRectangle(&W->owners[1], &rectangle);
        }
        if (W->flags[4] != 0) {
            SetOwnerActive(&W->owners[1], 0);
            CLEAR_ONE(scene_buffers.first, 0x800);
            W->flags[4] = 0;
            W->flags[2] = 0;
            SetRectangleActive(&W->rectangles[0], 0);
        }
        if (W->flags[5] != 0) {
            SetAuthoredSelector(0);
            W->flags[5] = 0;
        }
        if (W->flags[6] != 0) {
            SetAuthoredSelector(1);
            W->flags[6] = 0;
        }
        if (W->flags[7] != 0) {
            SetAuthoredSelector(3);
            W->flags[7] = 0;
        }
        if (W->flags[8] != 0) {
            SetAuthoredSelector(4);
            W->flags[8] = 0;
        }
        if (W->flags[9] != 0) {
            SetAuthoredSelector(2);
            W->flags[9] = 0;
        }
        if (W->flags[10] != 0) {
            SceneOperation_13fcf0();
            Cue(2);
            InitializeOwner(&W->owners[2], (const void *)ADDRESS_083A8FF0, 6, 0xFA, 0x19, 4, 1, 1, 2, 1, 0x88, 0x10);
            ConfigureOwnerMotion(&W->owners[2], 0x64, 0x46, 0x100, 0xC);
            SetOwnerActive(&W->owners[2], 1);
            InitializeRectangle(&W->rectangles[1], (const void *)ADDRESS_083A9028, 1, 0);
            BindRectangle(&W->rectangles[1], (const void *)ADDRESS_083A9028, 0);
            ConfigureTransition(&W->transition, 0x10, 0, 0xD2, 0x28);
            SHADOW.winin_lo &= ~0x20;
            SHADOW.winin_hi |= 0x20;
            W->flags[10] = 0;
        }
        if (W->flags[11] != 0) {
            W->flags[11] = AdvanceCoordinateCue(1, 0xB4, (u16)W->counters[1], -0x88, -0x10, -0x60, 0x18);
            W->counters[1]++;
        }
        if (W->flags[12] != 0) {
            ConfigureTransition(&W->transition, 0, 0x10, 0xD2, 0x28);
            SHADOW.winin_lo &= ~0x20;
            SHADOW.winin_hi |= 0x20;
            W->flags[12] = 0;
        }
        if (W->flags[13] != 0) {
            SetOwnerActive(&W->owners[2], 0);
            CLEAR_ONE(scene_buffers_second.first, 0x800);
            W->flags[13] = 0;
            SetRectangleActive(&W->rectangles[1], 0);
        }
        if (W->flags[14] != 0) {
            SetAuthoredSelector(5);
            W->flags[14] = 0;
        }
        if (W->flags[15] != 0) {
            SetAuthoredSelector(6);
            W->flags[15] = 0;
        }
        if (W->flags[16] != 0) {
            SetOwnerMode(&W->first_group, 2);
            W->flags[16] = 0;
        }
        if (W->flags[17] != 0) {
            SceneOperation_13f898();
            Cue(2);
            InitializeOwner(&W->owners[1], (const void *)ADDRESS_083A8FF8, 6, 0xFA, 0x19, 4, 1, 1, 2, 0, 0x20, 0x28);
            ConfigureOwnerMotion(&W->owners[1], 0x64, 0x46, 0x100, 0xC);
            SetOwnerActive(&W->owners[1], 1);
            InitializeRectangle(&W->rectangles[0], (const void *)ADDRESS_083A9030, 0, 0);
            BindRectangle(&W->rectangles[0], (const void *)ADDRESS_083A9030, 0);
            ConfigureTransition(&W->transition, 0x10, 0, 0xD1, 0x28);
            SHADOW.winin_hi &= ~0x20;
            SHADOW.winin_lo |= 0x20;
            W->flags[17] = 0;
        }
        if (W->flags[18] != 0) {
            W->flags[18] = AdvanceCoordinateCue(0, 0xF0, (u16)W->counters[2], -32, -0x28, -0x20, 8);
            W->counters[2]++;
        }
        if (W->flags[19] != 0) {
            SHADOW.winin_hi &= ~0x20;
            SHADOW.winin_lo |= 0x20;
            ConfigureTransition(&W->transition, 0, 0x10, 0xD1, 0x28);
            SHADOW.winin_hi |= 0x20;
            SHADOW.winin_lo |= 0x20;
            W->flags[19] = 0;
        }
        if (W->flags[20] != 0) {
            SetOwnerActive(&W->owners[1], 0);
            SetRectangleActive(&W->rectangles[0], 0);
            CLEAR_ONE(scene_buffers.first, 0x800);
            W->flags[20] = 0;
        }
        if (W->flags[21] != 0) {
            SetAuthoredSelector(7);
            W->flags[21] = 0;
        }
        if (W->flags[22] != 0) {
            SetAuthoredSelector(8);
            W->flags[22] = 0;
        }
        if (W->flags[23] != 0) {
            SceneOperation_13f934();
            Cue(0xB);
            InitializeOwner(&W->owners[2], (const void *)ADDRESS_083A9000, 6, 0xFA, 0x32, 4, 1, 1, 2, 1, 0x58, 8);
            ConfigureOwnerMotion(&W->owners[2], 0x64, 0x46, 0x100, 0x10);
            SetOwnerActive(&W->owners[2], 1);
            InitializeRectangle(&W->rectangles[1], (const void *)ADDRESS_083A9038, 1, 0);
            BindRectangle(&W->rectangles[1], (const void *)ADDRESS_083A9038, 0);
            ConfigureTransition(&W->transition, 0x10, 0, 0xD2, 0x3C);
            W->flags[23] = 0;
        }
        if (W->flags[24] != 0) {
            W->flags[24] = AdvanceCoordinateCue(1, 0xF0, (u16)W->counters[3], -0x58, -8, -0x68, -0x20);
            W->counters[3]++;
        }
        if (W->flags[25] != 0) {
            ConfigureTransition(&W->transition, 0, 0x10, 0xD2, 0x3C);
            W->flags[25] = 0;
        }
        if (W->flags[26] != 0) {
            SetOwnerActive(&W->owners[2], 0);
            SetRectangleActive(&W->rectangles[1], 0);
            CLEAR_ONE(scene_buffers_second.first, 0x800);
            W->flags[26] = 0;
        }
        if (W->flags[27] != 0) {
            SetAuthoredSelector(9);
            W->flags[27] = 0;
        }
        if (W->flags[28] != 0) {
            SetAuthoredSelector(0xA);
            W->flags[28] = 0;
        }
        if (W->flags[29] != 0) {
            SetAuthoredSelector(0xB);
            W->flags[29] = 0;
        }
        if (W->flags[30] != 0) {
            SetAuthoredSelector(0xC);
            W->flags[30] = 0;
        }
        if (W->flags[31] != 0) {
            SceneOperation_13f9f8();
            W->flags[31] = 0;
        }
        if (W->flags[32] != 0) {
            InitializeRectangle(&W->rectangles[0], (const void *)ADDRESS_083A9040, 0, 0);
            ConfigureRectangle(&W->rectangles[0], (const void *)ADDRESS_083A9048, 0xB4);
            ConfigureTransition(&W->transition, 0x10, 0, 0xD1, 0x64);
            W->flags[32] = 0;
        }
        if (W->flags[34] != 0) {
            SceneOperation_13faa0();
            W->flags[34] = 0;
        }
        if (W->flags[35] != 0) {
            ActivateTransition(BeginTransition(0, 0x60, 0x3C));
            ActivateTransition(BeginTransition(0x100, 0x60, 0x3C));
            ActivateTransition(BeginTransition(0x190, 0x30, 0x3C));
            ActivateTransition(BeginTransition(0xFE, 1, 0x3C));
            SetOwnerMode(&W->second_group, 2);
            InitializeRectangle(&W->rectangles[0], (const void *)ADDRESS_083A9048, 0, 0);
            ConfigureRectangle(&W->rectangles[0], (const void *)ADDRESS_083A9050, 0x3C);
            W->flags[35] = 0;
        }
        if (W->flags[33] != 0) {
            W->flags[33] = AdvanceCoordinateCue(0, 0xB4, (u16)W->counters[10], -0xA, -0x28, -0x40, -0x18);
            W->counters[10]++;
        }
        if (W->flags[36] != 0) {
            SetAuthoredSelector(0xD);
            W->flags[36] = 0;
        }
        if (W->flags[38] != 0) {
            SetAuthoredSelector(0xF);
            W->flags[38] = 0;
        }
        if (W->flags[37] != 0) {
            SetAuthoredSelector(0xE);
            W->flags[37] = 0;
        }
        if (W->flags[39] != 0) {
            *state = 0xFF;
            W->flags[39] = 0;
        }
        break;
    case 0x4:
        local_exit_flag = 1;
        ResetSceneResources();
        scene_mode = 0xFF;
        ReleaseSceneWorkspace(scene_workspace);
        RemoveHook(0);
        RemoveHook(3);
        ReleaseSceneTask((void *)ADDRESS_0200F3A0);
        break;
    case 0xFF:
        ResetSceneResources();
        scene_mode = 2;
        ReleaseSceneWorkspace(scene_workspace);
        RemoveHook(0);
        RemoveHook(3);
        ReleaseSceneTask((void *)ADDRESS_0200F3A0);
        break;
    }
    DrawOwner(&W->owners[0], 0x64, 0x40, 0x100);
    DrawOwner(&W->owners[1], 0x64, 0x46, 0x100);
    DrawOwner(&W->owners[2], 0x64, 0x46, 0x100);
    RefreshSceneAux();
    AdvanceRectangle(&W->rectangles[0]);
    AdvanceRectangle(&W->rectangles[1]);
    W->tick++;
    if (W->skipping == 0) {
        if ((scene_input_state.pressed & 8) && (u8)ReadSceneConnection() == 1
            && (u8)ReadSceneFlag(0x44) == 0) {
            ResetSceneResources();
            W->skip_transition = BeginTransition(0, 0x200, 8);
            QueueTransition(W->skip_transition);
            SetTransitionMode(&W->transition, 0);
            SHADOW.bldy_lo = 0;
            W->skip_timer = 0;
            W->skipping = 1;
        }
    } else {
        if (++W->skip_timer > 7)
            *state = 4;
    }
    AdvanceTransition(&W->transition);
}
