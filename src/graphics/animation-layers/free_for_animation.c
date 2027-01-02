/* 0x0800A668 FreeForAnimation */
extern void *gAnimationHeap;
extern void FreeMemory(void *context, void *resource);

void FreeForAnimation(void *resource)
{
    FreeMemory(gAnimationHeap, resource);
}
