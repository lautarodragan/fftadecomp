#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/080D74E0.c; SHA256 1bf09cf00597bf4609528535be4f977bd0a1ba4439c30a7f355744447fe2b723; original notices retained. */

// Target: complete [0x080D74E0, 0x080D758C), 172 bytes, 75 instructions.
extern const u16 data_08149AC4[];
extern const u16 data_08149ACC[];
extern void *memcpy(void *destination, const void *source, u32 bytes);
extern void SetBackgroundControl(u16 control, u8 layer);
extern void SetBackgroundScrollX(s16 offset, u8 layer);
extern void SetBackgroundScrollY(s16 offset, u8 layer);
extern u16 GetMapBaseBits(u32 packed);
extern u32 GetTileBaseBits(u32 packed);

void func_080D74E0(u8 layer, u8 first, u8 second, s16 x, s16 y,
                   u32 tiles, u32 map)
{
    u16 first_values[4];
    u16 second_values[4];

    memcpy(first_values, data_08149AC4, sizeof(first_values));
    memcpy(second_values, data_08149ACC, sizeof(second_values));
    SetBackgroundControl(first_values[first] | GetMapBaseBits(map) |
                  GetTileBaseBits(tiles) | second_values[second], layer);
    SetBackgroundScrollX(x, layer);
    SetBackgroundScrollY(y, layer);
}
