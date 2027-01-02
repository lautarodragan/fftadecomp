#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080372FC.c; SHA256 59baee085f2df698fe8d9d687c5c7d88857354fa0e9f342e16e16a62809dd500; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

/* Complete [0x080372FC, 0x08037398): 156 bytes, 61 instructions, four literal
 * words in the first pool and three in the second.
 */
typedef struct {
    u8 entry;
    u8 unknown_01[3];
} RenderChoice;

typedef struct {
    u32 unknown_00;
    Entry *surface;
} RenderState;

extern const RenderChoice data_08391CA4[];
extern RenderState data_03000E30;
extern const u8 data_08950000[];
extern const u8 data_08950F4C[];
extern void func_0804C598(Entry *base, u16 index, u16 selector,
                          u8 width, u8 count, u8 mode, u8 delay,
                          const u8 *graphics, const u8 *layout,
                          u16 attributes);

void func_080372FC(u32 x, u32 y, u8 choice, u8 slot)
{
    if (choice) {
        u8 base = data_08391CA4[choice - 1].entry - 1;
        u8 tile = base + 26;

        func_0804C598(data_03000E30.surface, slot + 3, tile,
                      (u8)x, (u8)y, 0, 0, data_08950000, data_08950F4C,
                      0x52);
    } else {
        func_0804C598(data_03000E30.surface, slot + 3, 1,
                      (u8)x, (u8)y, 0, 0, data_08950000, data_08950F4C,
                      0x30);
    }
}
