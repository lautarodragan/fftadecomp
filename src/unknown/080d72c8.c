/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080D72C8.c
 * Original SHA-256: 61cc7593d4164c3c8a938a1b59c0f941fb1cafe66074b12332d7990b73573863
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

/* Target: complete [0x080D72C8, 0x080D73AC), 228 bytes. */
typedef struct {
    u8 unknown_00[2];
    u8 x;
    u8 y;
} Position;

extern u16 gDisplayRegisters;
extern const u32 data_083954C0[];
extern const u32 data_083954C8[];
extern void SetBackgroundControl(u16 control, u8 layer);
extern void SetBackgroundScrollX(s16 offset, u8 layer);
extern void SetBackgroundScrollY(s16 offset, u8 layer);
extern u32 GetBackgroundDisplayBit(u8 layer);
extern u32 GetMapBaseBits(u32 packed);
extern u32 GetTileBaseBits(u32 packed);

void func_080D72C8(const Position *position, u8 index, u8 layer,
                   s16 x, s16 y, u16 control, u8 table_index)
{
    s32 origin_x = (s16)x;
    s32 origin_y = (s16)y;
    const u32 *definitions = data_083954C0;
    u16 setting = GetMapBaseBits(definitions[index]) |
                  GetTileBaseBits(0x06008000) | control;
    u16 dx;
    u16 dy;

    SetBackgroundControl(setting, layer);
    {
        u32 mask = GetBackgroundDisplayBit(layer);
        u16 flags = gDisplayRegisters;
        flags |= mask;
        gDisplayRegisters = flags;
    }
    dx = position->x - origin_x;
    dy = position->y - origin_y;
    SetBackgroundScrollX((s16)dx, layer);
    SetBackgroundScrollY((s16)dy, layer);
    SetBackgroundControl(GetMapBaseBits(definitions[index]) |
                 GetTileBaseBits(0x06008000) | control |
                 data_083954C8[table_index], layer);
}
