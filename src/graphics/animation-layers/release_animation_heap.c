/* 0x0800A61C ReleaseAnimationHeap */
#define ADDRESS_02008FF4 0x02008FF4

/* Byte-identical upstream C import: c9e042201cbff2afeb0108cda849e8eb036ee382.
 * Linkage aliases only; no emitted instructions or helper implementations. */

#define ReleaseAnimationHeap ReleaseAnimationHeap
void ReleaseSprites(void);
void func_0800C70C(void);
void func_0800C2FC(void);
void DisposeHeap(void *owner);

void ReleaseAnimationHeap(void)
{
    ReleaseSprites();
    func_0800C70C();
    func_0800C2FC();
    DisposeHeap(*(void **)ADDRESS_02008FF4);
    *(void **)ADDRESS_02008FF4 = 0;
}
