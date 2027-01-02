/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: c803ae6c4b19755e65d4b2e8202e99b71973da43
 * Original file: src/080D36B0.c
 * Original SHA-256: 3e165529fa01179d8ab546b5b60c16e79aaf63ec121819f9102121a20ac80d39
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
#include "ffta.h"

extern u8 *data_020159B8;
extern u8 *data_020159BC;
extern void *data_0200F430;
extern void *data_020159C0;

extern void *func_08022840(u32 byte_count);
extern void func_08022854(u8 *allocation);
extern void InitializeAnimationHeap(u8 *storage, u32 byte_count);
extern void UpdateAnimationGraphics(void);
extern void ReleaseAnimationHeap(void);
extern void *CreateTaskList(void *storage, u32 byte_count);
extern void UpdateTasks(void *manager);
extern void *GetTaskData(void *task);
extern void DestroyFirstTask(void *manager);
extern void DestroyTaskList(void *manager);
extern void func_080D3024(void *data);

static inline void initialize_storage(u8 *storage, u32 storage_size)
{
    u8 **workspace = &data_020159BC;

    *workspace = storage + storage_size;
    InitializeAnimationHeap(storage, storage_size);
    data_0200F430 = CreateTaskList(*workspace, 0x4000);
}

/* Complete [0x080D36B0, 0x080D376C): 188 bytes, 66 instructions. */
void func_080D36B0(void *context, u8 *state)
{
    switch (*state) {
    case 0: {
        u8 **allocation = &data_020159B8;

        *allocation = func_08022840(0xA000);
        initialize_storage(*allocation, 0x6000);
        data_020159C0 = 0;
        *state = 1;
        break;
    }
    case 1:
        UpdateTasks(data_0200F430);
        UpdateAnimationGraphics();
        if (data_020159C0 != 0)
            func_080D3024((u8 *)GetTaskData(data_020159C0) + 0x8D0);
        break;
    case 0xFF:
        if (data_0200F430 != 0) {
            DestroyFirstTask(data_0200F430);
            DestroyTaskList(data_0200F430);
            ReleaseAnimationHeap();
            func_08022854(data_020159B8);
            data_0200F430 = 0;
        }
        break;
    }
}
