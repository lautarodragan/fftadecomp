/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08087300.c
 * Original SHA-256: 2b36a654402622326d6626bb797a5358c4e2a78fc4c3a575f429703d3e9be1e2
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

// Complete target: [0x08087300, 0x0808748C), 396 bytes including literals.

typedef struct {
    u8 unknown_00[0x0C];
    u8 width;
    u8 height;
    u8 unknown_0E[0x06];
    u16 *map;
} Layer08087300;

typedef struct {
    u8 unknown_00[0x0C];
    u16 *map_0C;
    u16 *map_10;
    u16 *map_14;
    u16 *map_18;
    u8 unknown_1C[0x0C];
    u16 field_28;
} State08087300;

extern State08087300 *data_03002818;
extern u8 data_02003CB0[];
extern Layer08087300 gBackground0;
extern Layer08087300 gBackground1;
extern Layer08087300 gBackground2;
extern Layer08087300 gBackground3;
extern const u8 data_083A94CC[];
extern const u8 data_083A9CA4[];
extern const u8 data_083A93AC[];
extern const u8 data_083B4214[];
extern const u8 data_083BB7F0[];
extern const u8 data_083BBC7C[];
extern const u8 data_083B53A4[];
extern u8 data_06008000[];
extern u8 data_06008A40[];
extern u8 data_06009280[];
extern u8 data_0600AB60[];
extern u8 data_06012400[];
extern u8 data_06012500[];
extern u8 data_06013600[];

extern void CpuSet(const void *source, void *destination, u32 control);
extern s32 DecodeDictionaryEntries(const void *data, u8 *output, u16 start, u16 count);
extern void DecompressLz(void *destination, const void *source);
extern void func_08089660(void);

void func_08087300(void)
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
    DecompressLz(buffer, data_083BB7F0);
    CpuSet(buffer, data_0600AB60, 0x1C0);
    DecodeDictionaryEntries(data_083A93AC, buffer, 0, 0);
    CpuSet(buffer, data_06012400, 0x80);
    DecompressLz(buffer, data_083BBC7C);
    CpuSet(buffer, data_06012500, 0x880);
    DecompressLz(buffer, data_083B53A4);
    CpuSet(buffer, data_06013600, 0x440);
    func_08089660();

    data_03002818->field_28 = 0;
    data_03002818->map_0C = gBackground1.map;
    data_03002818->map_10 = gBackground0.map;
    data_03002818->map_14 = gBackground3.map;
    data_03002818->map_18 = gBackground2.map;
}
