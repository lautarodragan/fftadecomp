typedef unsigned int u32;
struct RegistryReleaseContext { void *pool; };
extern u32 ReadNodeWord(const void *);
extern void FreeMemory(void *, void *);

u32 ReleaseRegistryNodePayload(const void *node, struct RegistryReleaseContext *context)
    __asm__("CoreRegion30_0009AB24");
u32 ReleaseRegistryNodePayload(const void *node, struct RegistryReleaseContext *context)
{
    void *allocation = (void *)ReadNodeWord(node);
    FreeMemory(context->pool, allocation);
    return 1;
}
