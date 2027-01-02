#define ADDRESS_0200F44C 0x0200F44C

extern void FreeTaskMemory(void *);
void ReleaseNativeMenuPanel(unsigned char *) asm("CoreRegion30_0005FD04");
void ReleaseNativeMenuPanel(unsigned char *panel)
{
    unsigned char *root;
    unsigned char *entries;
    unsigned char *flags;
    unsigned offset;
    unsigned final_index;
    FreeTaskMemory(*(void **)(panel + 148));
    root = *(unsigned char **)ADDRESS_0200F44C;
    offset = 4 * panel[6];
    entries = root + 8;
    *(unsigned *)(entries + offset) = 0;
    flags = root + 16;
    /* Native rereads the index after the possibly aliasing registry store. */
    final_index = panel[6];
    flags[final_index] = 1;
}
