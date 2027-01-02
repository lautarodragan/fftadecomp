#define ADDRESS_083BE1F4 0x083be1f4

typedef unsigned char u8;
typedef unsigned int u32;
struct TaskGroup;
struct UnitTaskContext { struct TaskGroup *group; void *backing; };
typedef void (*MemoryClear)(void *, u32);
extern struct UnitTaskContext *gUnitTaskContext;
extern MemoryClear gClearBytes;
extern void *AllocateGlobalPoolBytes(u32);
extern struct TaskGroup *CreateTaskList(void *, u32);
extern void DecompressLz(void *, const void *);

/* Keep allocation snapshots distinct from the global context reloaded after helpers. */
void InitializeUnitTaskContext(u32 byte_count)
{
    u8 *allocation = AllocateGlobalPoolBytes(byte_count);
    struct TaskGroup *group;
    struct UnitTaskContext *context;
    gUnitTaskContext = (struct UnitTaskContext *)allocation;
    gClearBytes(allocation, 0x209c);
    gUnitTaskContext->backing = allocation;
    group = CreateTaskList(allocation + 0x209c, byte_count - 0x209c);
    context = gUnitTaskContext;
    context->group = group;
    DecompressLz((u8 *)context + 0x65c, (const void *)ADDRESS_083BE1F4);
}
