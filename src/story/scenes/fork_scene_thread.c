#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h" /* Imported shubshub/fftadecomp f6df61ff17768901c47265fab4b261ca541e802c src/081223C8.c; original notices retained; no additional license grant. */

/* Complete [0x081223C8, 0x08122404): 60 bytes, 25 instructions and one
 * callback literal.  Queues a UpdateSceneThread command carrying state->object
 * and state->first + offset, and returns AddSceneThread's result for the new
 * task. */
typedef struct {
    u16 state;
    u8 unknown_02[2];
    void *object;
    u8 unknown_08[12];
    u16 first;
    u16 second;
    u8 unknown_18[4];
} Command;

typedef struct {
    u16 first;
    u16 second;
    u16 timer;
    u8 ready;
    u8 filter;
    void *context;
    void *object;
} CommandState;

typedef u32 (*TaskCallback)(void *task, void *descriptor, void *payload);

extern u32 UpdateSceneThread(void *task, void *descriptor, void *payload);
extern void *AddSceneTask(TaskCallback callback, u16 payload_size,
                           void *descriptor, void *parent);
extern int AddSceneThread(void *task);

u8 ForkSceneThread(CommandState *state, u16 offset, u8 second)
{
    Command command;

    command.object = state->object;
    command.first = offset + state->first;
    command.second = second;
    return AddSceneThread(AddSceneTask(UpdateSceneThread, 0x10, &command, 0));
}
