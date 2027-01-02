#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h" /* Imported shubshub/fftadecomp f6df61ff17768901c47265fab4b261ca541e802c src/0812237C.c; original notices retained; no additional license grant. */

typedef struct {
    u8 group;
    u8 script;
    u8 unknown_02[2];
} EventEntry;

typedef struct {
    u16 state;
    u8 unknown_02[2];
    const u8 *script;
    u8 unknown_08[12];
    u16 first;
    u16 second;
    u8 unknown_18[4];
} Command;

typedef u32 (*TaskCallback)(void *task, void *descriptor, void *payload);

extern const u32 gSceneScripts[];
extern const EventEntry *GetStorySceneInfo(u16 event);
extern u32 UpdateSceneThread(void *task, void *descriptor, void *payload);
extern void *AddSceneTask(TaskCallback callback, u16 payload_size,
                           void *descriptor, void *parent);

/* Complete [0x0812237C, 0x081223C8), including the script table and callback literals. */
void *StartScene(u16 event)
{
    const EventEntry *entry = GetStorySceneInfo(event);
    const u8 *script = (const u8 *)gSceneScripts;
    Command command;

    /* Group numbers start at one. Each offset is relative to its directory. */
    script += *(const u32 *)(script + entry->group * 4 - 4);
    script += ((const u32 *)script)[entry->script];
    command.script = script;
    command.first = 0;
    command.second = 0xFF;
    return AddSceneTask(UpdateSceneThread, 0x10, &command, 0);
}
