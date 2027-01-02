/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0812BCE4.c
 * Original SHA-256: b1f416fdad1d09de020e62d3ffc9aff60b6abcdca2118508db8c22d2eec9bcca
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: none (compiled unchanged).
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */
/* 0812BCE4: 40 bytes. Start the completion task with a selection. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 unknown_00[6];
    u8 complete;
} CompletionOwner;

typedef struct {
    u16 state;
    u8 unknown_02[2];
    CompletionOwner *owner;
    u8 unknown_08[12];
    u16 selection;
    u8 unknown_16[6];
} TaskRequest;

typedef struct TaskState TaskState;
typedef u32 (*TaskCallback)(void *, TaskRequest *, TaskState *);

extern u32 UpdateUnitWarp(void *, TaskRequest *, TaskState *);
extern void AddSceneTask(TaskCallback, u16, TaskRequest *, u32);

void StartUnitWarp(CompletionOwner *owner, u8 selection)
{
    TaskRequest request;

    owner->complete = 0;
    request.owner = owner;
    request.selection = selection;
    AddSceneTask(UpdateUnitWarp, 0x44, &request, 0);
}
