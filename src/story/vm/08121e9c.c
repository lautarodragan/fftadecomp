#define ADDRESS_020159C4 0x020159C4

#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/08121E9C.c; SHA256 c052c960be9ca25487b2f98db9e52cf25968bf8e4d2e68b2238ac137775fbe2d; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

typedef struct {
    void *manager;
    void *allocation;
    void *task;
    u8 action;
    u8 unknown_0D[3];
    u32 saved_mode;
} State08121E9C;

typedef struct {
    u8 unknown_00[0xC];
    u8 mode;
} GlobalState08121E9C;

typedef void (*BufferInitializer08121E9C)(void *destination, u32 size);

extern State08121E9C *data_020159CC;
extern GlobalState08121E9C gTitleResult;
extern BufferInitializer08121E9C const gClearBytes[];
extern void *AllocateMemory(void *owner, u32 size);
extern void *CreateTaskList(void *storage, u32 byte_count);

/* An inlined copy of func_08121B64 (src/08121B64.c). */
static inline void *inlined_08121B64(u32 size)
{
    void **owner = (void **)ADDRESS_020159C4;

    return AllocateMemory(*owner, size);
}

/* Complete [0x08121E9C, 0x08121EF0): 84 bytes, 28 instructions.
 *
 * Both allocations are the body of func_08121B64, the allocator of the heap
 * at 0x020159C4 defined earlier in this module, expanded in place: each size
 * goes straight into r1 at the allocator call and is loaded again where it
 * is used the second time.
 */
void func_08121E9C(void)
{
    data_020159CC = inlined_08121B64(0x958);
    gClearBytes[0](data_020159CC, 0x958);
    data_020159CC->allocation = inlined_08121B64(0x1000);
    data_020159CC->manager = CreateTaskList(data_020159CC->allocation, 0x1000);
    data_020159CC->saved_mode = gTitleResult.mode;
}
