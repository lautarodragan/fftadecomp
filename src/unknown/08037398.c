#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/08037398.c; SHA256 624b6c3f03fcbbb5c0602b9f98b0613e0ca41bf66b6f51fd38f39727c74d8299; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

/* Complete [0x08037398, 0x08037428): 144 bytes, 56 instructions, three literal
 * words in each of two pools.
 */

typedef struct {
    u32 unknown_00;
    Entry *surface;
} RenderState;

extern RenderState data_03000E30;
extern const u8 data_08950000[];
extern const u8 data_08950F4C[];
extern void func_0804C598(Entry *base, u16 index, u16 selector,
                          u8 width, u8 count, u8 mode, u8 delay,
                          const u8 *graphics, const u8 *layout,
                          u16 attributes);

void func_08037398(u32 x, u32 y, u8 icon, u8 slot)
{
    if (icon) {
        u8 base = icon - 1;
        u8 tile = base + 26;

        func_0804C598(data_03000E30.surface, slot + 3, tile,
                      (u8)x, (u8)y, 0, 0, data_08950000, data_08950F4C,
                      0x52);
    } else {
        func_0804C598(data_03000E30.surface, slot + 3, 1,
                      (u8)x, (u8)y, 0, 0, data_08950000, data_08950F4C,
                      0x38);
    }
}
