/* Byte-identical upstream C import: c9e042201cbff2afeb0108cda849e8eb036ee382.
 * Linkage aliases only; no emitted instructions or helper implementations.
 * Local adaptation: hex dump removed from a comment. */

#define UpdateAnimationGraphics UpdateAnimationGraphics
/* Target: 0x0800A640, 18 bytes. */
extern void func_0800B568(void);
extern void func_0800C4B4(void);
extern void UpdateSprites(void);

void UpdateAnimationGraphics(void)
{
    func_0800B568();
    func_0800C4B4();
    UpdateSprites();
}
