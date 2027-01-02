#define ADDRESS_083BBC7C 0x083BBC7C
#define ADDRESS_083BC6CC 0x083BC6CC
/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0802292C.c
 * Original SHA-256: 2afd80930cefb125974ddb2ab014c949a3c3e35113606ad161bf28c905f8cd19
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_00[0x94];
    u16 flags;
} State0802292C;

typedef void (*BufferCopier)(void *destination, const void *source, u32 size);

extern u8 data_02003CB0[];
extern u8 gSpritePalette[];
extern BufferCopier gCopyBytes[];
extern State0802292C gTitleResult;
extern void DecompressLz(void *destination, const void *source);
extern void CpuFastSet(const void *source, void *destination, u32 control);
extern const u8 *func_080CBA3C(u8 index);
extern u8 *func_080CBA84(u32 index);
extern void func_0802B5A8(u32 mode);
extern void func_0802B8E8(void);

/* Complete [0x0802292C, 0x08022A04): 216 bytes.
 */
void func_0802292C(u8 mask)
{
    u8 *buffer = data_02003CB0;

    if (mask & 1) {
        DecompressLz(buffer, (const void *)ADDRESS_083BBC7C);
        CpuFastSet(buffer, (void *)0x06012500, 0x440);
        DecompressLz(buffer, (const void *)ADDRESS_083BC6CC);
        CpuFastSet(buffer, (void *)0x06009280, 0x150);
    }
    if (mask & 2) {
        gCopyBytes[0](gSpritePalette, func_080CBA3C(0), 0x200);
        gCopyBytes[0](gSpritePalette - 0x200, func_080CBA84(0), 0x200);
    }
    if (mask & 4)
        func_0802B5A8(0);
    if ((mask & 8) || (gTitleResult.flags & 2))
        func_0802B8E8();
}
