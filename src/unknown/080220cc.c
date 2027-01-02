typedef unsigned int u32;
struct ListNode;
extern u32 ReadNodeWord(const struct ListNode *);
extern void FreeMemory(void *, void *);
u32 ReleaseNodeAllocation(struct ListNode *node, void *pool)
{
    void *allocation = (void *)ReadNodeWord(node);
    if (allocation != 0)
        FreeMemory(pool, allocation);
    return 1;
}
