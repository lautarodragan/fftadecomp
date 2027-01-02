#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/0812C2B8.c; SHA256 7959cd15eae79a588110d8a53bff6c7a938daff43d7f663fe3b04c5bd9f0a2ae; original notices retained. */
#include "abi/upstream/shubshub/headers-abf21d825bd8/control_flags.h"

struct Completion0812C2B8 {
    u8 unknown_00[6];
    u8 done;
};

struct Command0812C2B8 {
    u16 state;
    u16 unknown_02;
    struct Completion0812C2B8 *owner;
};

struct Runtime0812C2B8 {
    struct Completion0812C2B8 *owner;
    u8 counter;
    u8 message;
    u8 index;
    u8 unknown_07;
    void *resource;
    u8 saved_display[0x50];
};

struct GameState0812C2B8 {
    u8 unknown_0000[0x72];
    u16 index;
    u8 unknown_0074[0x211E];
    u16 scene;
};

extern struct GameState0812C2B8 g_state_02000000;
extern u8 gBackground2[];
extern u8 gBackground3[];
extern u8 data_02003CB0[];

extern void FreeForScene(u8 *object);
extern void *memcpy(void *destination, const void *source, u32 size);
extern void *AllocateForScene(u32 size);
extern void StopBackdrop(void);
extern void StartDialog(void *resource, u32 first, u32 second,
                          void *tiles, void *palette, u32 width, u32 height,
                          u32 count, u32 mode, u32 value);
extern void SetDialogConfirmKeys(u16 value);
extern u16 UpdateDialog(void);
extern void m4aSoundVSyncOff(void);
extern void m4aMPlayAllStop(void);
extern void WaitForVBlanks(u16 count);
extern u32 LoadGame(u8 mode, void *data);
extern void PrepareSaveAfterEnding(void);
extern u32 SaveGame(u8 mode, void *data);
extern void m4aSoundVSyncOn(void);
extern void PlaySound(u16 song_id);
extern void ContinueDialog(void);
extern void ChangeDialogText(u8 kind, u16 entry);
extern void func_080231C0(void);

/* Complete [0x0812C2B8, 0x0812C4E4): 556 bytes, 229 instructions. */
u32 UpdateEndOfGame(void *context, struct Command0812C2B8 *command,
                  struct Runtime0812C2B8 *runtime)
{
    switch (command->state) {
    case 1:
        if (runtime->resource != 0) {
            FreeForScene(runtime->resource);
            runtime->resource = 0;
        }
        break;
    case 0: {
        __typeof__(gDisplayRegisters) *control;

        runtime->owner = command->owner;
        runtime->counter = 0;
        control = &gDisplayRegisters;
        memcpy(runtime->saved_display, control, 0x50);
        runtime->resource = AllocateForScene(0xA04);
        control->display |= 0xC00;
        control->bldcnt_lo &= 0xE3;
        break;
    }
    case 0x100:
        StopBackdrop();
        if (g_state_02000000.scene == 0x93) {
            runtime->counter = 60;
            command->state = 0x106;
            break;
        }
        StartDialog(runtime->resource, 1, 31, gBackground2,
                      gBackground3, 2, 2, 24, 4, 0x3A0);
        SetDialogConfirmKeys(2);
        command->state = 0x101;
        break;
    case 0x101:
        if (UpdateDialog() == 0)
            break;
        runtime->index = g_state_02000000.index;
        if (runtime->index == 0) {
            runtime->message = 28;
            command->state = 0x103;
        } else {
            runtime->index--;
            command->state = 0x104;
        }
        break;
    case 0x104:
        m4aSoundVSyncOff();
        m4aMPlayAllStop();
        WaitForVBlanks(2);
        /* Both results are tested as bytes (lsls #24 at 0x0812C424 and
         * 0x0812C454); merged 08139C70 tests the whole word. */
        if (!(u8)LoadGame(runtime->index, data_02003CB0)) {
            if (runtime->counter > 1) {
                runtime->message = 28;
                command->state = 0x103;
            } else {
                runtime->counter++;
            }
        } else {
            PrepareSaveAfterEnding();
            runtime->counter = 0;
            command->state = 0x105;
        }
        break;
    case 0x105:
        if (!(u8)SaveGame(runtime->index, data_02003CB0)) {
            if (runtime->counter <= 1) {
                runtime->counter++;
            } else {
                runtime->message = 28;
                command->state = 0x103;
            }
        } else {
            runtime->message = 27;
            command->state = 0x103;
        }
        break;
    case 0x103:
        m4aSoundVSyncOn();
        PlaySound(0x70);
        ContinueDialog();
        ChangeDialogText(1, runtime->message);
        command->state = 0x102;
        break;
    case 0x102:
        if (UpdateDialog() != 0) {
            runtime->counter = 60;
            command->state = 0x106;
        }
        break;
    case 0x106:
        if (runtime->counter != 0)
            runtime->counter--;
        if (runtime->counter == 0)
            func_080231C0();
        break;
    case 0x107:
        if (runtime->resource != 0) {
            FreeForScene(runtime->resource);
            runtime->resource = 0;
        }
        runtime->owner->done = 1;
        command->state = 3;
        break;
    }
    return 0;
}
