/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0804DDCC.c
 * Original SHA-256: c2480369abf2cbfd2fe678582f04dced2358c6242ac6999d8e81840d25d657cc
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
// Complete target [0x0804DDCC, 0x0804DE8C), 192 bytes.
#include "abi/upstream/shubshub/ffta.h"
#include "abi/upstream/shubshub/control_flags.h"

typedef struct {
    u8 unknown_00[0x0C];
    u8 width;
    u8 height;
    u8 unknown_0E[2];
    u8 *tiles;
    u16 *map;
} Layer0804DDCC;

typedef struct {
    u16 field_00;
    u8 field_02;
    u8 field_03;
    u16 field_04;
    u8 field_06;
    u8 field_07;
    u16 field_08;
} Blend0804DDCC;

extern Layer0804DDCC gBackground3;
extern Blend0804DDCC *func_0804CAB0(void);
extern void *func_0804CA8C(void);
extern void CpuSet(const void *source, void *destination, u32 control);
extern void QueueDmaFill16(void *request, u32 value, void *destination, u32 count);

void func_0804DDCC(u8 fade_in, u16 speed)
{
    Blend0804DDCC *blend = func_0804CAB0();
    u16 fill;
    u16 *source;

    source = &fill;
    *source = 0x1111;
    CpuSet(source, gBackground3.tiles + 0x7FE0, 0x01000010);
    QueueDmaFill16(func_0804CA8C(), 0xC3FF, gBackground3.map,
                  gBackground3.width * gBackground3.height);
    blend->field_08 = 0;
    blend->field_00 = 0;
    if (fade_in) {
        blend->field_02 = 0x10;
        blend->field_03 = 0;
    } else {
        blend->field_02 = 0;
        blend->field_03 = 0x10;
    }
    blend->field_04 = speed;
    if (fade_in) {
        blend->field_06 = 0;
        blend->field_07 = 0x10;
    } else {
        blend->field_06 = 0x10;
        blend->field_07 = 0;
    }
    gDisplayRegisters.bldcnt_lo = 0x48;
    gDisplayRegisters.bldcnt_hi = 0x33;
    gDisplayRegisters.bldalpha_lo = blend->field_02;
    gDisplayRegisters.bldalpha_hi = blend->field_03;
}
