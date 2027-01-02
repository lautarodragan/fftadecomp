/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 11946243ba373da48154ed04cb3bb31e52dad97b
 * Original file: src/08057BEC.c
 * Original SHA-256: 13cdd323593c20814a28b76191b20e8fb05391eafc98ef217d840a0c7db2d678
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef struct {
    u8 unknown_0000[0x2fc2];
    u8 selection : 2;
    u8 unknown_2fc2 : 6;
} State08057BEC;

extern State08057BEC g_state_02000000;
extern u8 data_02003CB0[];
extern u8 data_0600A400[];
extern u8 data_06009800[];
extern u8 data_03003960[];
extern u8 data_06015C00[];
extern const u8 data_083AD5F8[];
extern const u8 data_083ACD68[];
extern const u8 *data_08391960[];

extern void func_080CB9B0(void *object, u32 value);
extern u8 *DecompressLz(void *destination, const void *source);
extern void DecodeDictionaryEntries(const void *source, void *destination, u32 index, u32 flag);
extern void CpuFastSet(const void *source, void *destination, u32 control);
extern void CpuSet(const void *source, void *destination, u32 control);
extern u32 LoadWindowLabelTiles(u8 *destination, u16 code, u8 variant);

/* Complete [0x08057BEC, 0x08057C88): 156 bytes, 50 instructions. */
void func_08057BEC(void)
{
    u8 *buffer = data_02003CB0;

    func_080CB9B0(buffer, 0x1e);
    CpuFastSet(buffer, data_0600A400, 0x20);
    DecompressLz(buffer, data_083AD5F8);
    CpuSet(buffer + 0x860, data_06009800, 0x140);
    CpuSet(data_08391960[g_state_02000000.selection * 2] + 0x60,
                  data_03003960, 0x10);
    DecodeDictionaryEntries(data_083ACD68, buffer, 0, 0);
    CpuSet(buffer, data_06015C00, 0x3c0);
    LoadWindowLabelTiles(buffer, 0x340, 2);
}
