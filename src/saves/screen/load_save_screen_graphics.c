/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08137EC4.c
 * Original SHA-256: 7516fe0138ad8deec9e9834e1bbb5817456395a90b9d77e363d85dfa5ba473c7
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * Replaces the earlier mixed C/inline-asm source of this module.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct {
    u8 unknown_00[0x0C];
    u8 width;
    u8 height;
    u8 unknown_0E[0x06];
    u16 *map;
} Layer08137EC4;

extern u8 data_02003CB0[];
extern u8 data_06008000[];
extern u8 data_06008A40[];
extern u8 data_06009280[];
extern u8 data_0600AEE0[];
extern u8 data_06012400[];
extern u8 data_06012500[];
extern u8 data_06013600[];
extern Layer08137EC4 gBackground0;
extern Layer08137EC4 gBackground1;
extern Layer08137EC4 gBackground2;
extern Layer08137EC4 gBackground3;
extern const u8 data_083A94CC[];
extern const u8 data_083A9CA4[];
extern const u8 data_083A93AC[];
extern const u8 data_083B4214[];
extern const u8 data_083BBA38[];
extern const u8 data_083BBC7C[];
extern const u8 data_083B53A4[];
extern void CpuSet(const void *source, void *destination, u32 control);
extern s32 DecodeDictionaryEntries(const void *data, u8 *output, u16 start, u16 count);
extern void DecompressLz(void *destination, const void *source);
extern void LoadSaveScreenPalette(void);

void LoadSaveScreenGraphics(void)
{
    u16 fill_e60;
    u16 *source_e60;
    u16 fill_e80;
    u16 *source_e80;
    u16 fill_8b0;
    u16 *source_8b0;
    u16 fill_990;
    u16 *source_990;
    u8 *buffer = data_02003CB0;

    /* Four CpuFill16s of width * height halfwords (0x08137ECA-0x08137F22):
     * the SDK's vu16 temporary, spelled through a pointer until
     * fftadecomp-kit#164, as src/08087300.c clears the same four layers. */
    source_e60 = &fill_e60;
    *source_e60 = 0;
    CpuSet(source_e60, gBackground0.map,
                  (gBackground0.width * gBackground0.height) | 0x01000000);
    source_e80 = &fill_e80;
    *source_e80 = 0;
    CpuSet(source_e80, gBackground1.map,
                  (gBackground1.width * gBackground1.height) | 0x01000000);
    source_8b0 = &fill_8b0;
    *source_8b0 = 0;
    CpuSet(source_8b0, gBackground2.map,
                  (gBackground2.width * gBackground2.height) | 0x01000000);
    source_990 = &fill_990;
    *source_990 = 0;
    CpuSet(source_990, gBackground3.map,
                  (gBackground3.width * gBackground3.height) | 0x01000000);

    DecodeDictionaryEntries(data_083A94CC, buffer, 0, 0);
    CpuSet(buffer, data_06008000, 0x520);
    DecodeDictionaryEntries(data_083A9CA4, buffer, 0, 0);
    CpuSet(buffer, data_06008A40, 0x420);
    DecompressLz(buffer, data_083B4214);
    CpuSet(buffer, data_06009280, 0xE30);
    DecompressLz(buffer, data_083BBA38);
    CpuSet(buffer, data_0600AEE0, 0x340);
    DecodeDictionaryEntries(data_083A93AC, buffer, 0, 0);
    CpuSet(buffer, data_06012400, 0x80);
    DecompressLz(buffer, data_083BBC7C);
    CpuSet(buffer, data_06012500, 0x880);
    DecompressLz(buffer, data_083B53A4);
    CpuSet(buffer, data_06013600, 0x440);
    LoadSaveScreenPalette();
}
