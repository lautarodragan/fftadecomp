/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08004AC0.c
 * Original SHA-256: 28e883431b51571b495c86df1aef0a26ff81204f5539e42bbe90e10ed1f37cc6
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: literal-pool dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

// Complete target [0x08004AC0, 0x08004B9C): 220 bytes, 79 instructions.

typedef struct {
    u8 bytes[0x18];
} SerialBlock;

typedef struct {
    SerialBlock first;
    SerialBlock second;
    SerialBlock third;
} SerialEntry;

typedef struct {
    u8 unknown_00[9];
    u8 field_09;
    u8 selected;
    u8 unknown_0B[9];
    s32 field_14;
    u8 unknown_18[0x10];
    SerialBlock *scratch_first;
    SerialBlock *scratch_second;
    SerialBlock *first[4];
    SerialBlock *second[4];
    SerialBlock *third[4];
    SerialBlock scratch_60;
    SerialBlock scratch_78;
    SerialEntry entries[2];
    u8 unknown_120[4];
    u8 ready;
} SerialState;

extern u16 gInterruptEnable;
extern SerialState gLink;
extern u32 data_03002B70[];
extern u32 data_03002A00[];
extern const u32 data_080050C8[];
extern const u32 data_08005088[];
extern void CpuSet(const void *source, void *destination, u32 control);

void InitializeLinkAtBoot(void)
{
    u32 fill;
    s32 i;

    *(u16 *)0x04000208 = 0;
    gInterruptEnable &= 0xFF7F;
    *(u16 *)0x04000134 = 0;
    *(u16 *)0x04000128 = 0x6033;
    fill = 0;
    CpuSet(&fill, &gLink, 0x05000056);
    CpuSet(data_08005088, data_03002B70, 0x04000010);
    CpuSet(data_080050C8, data_03002A00, 0x04000050);
    gLink.selected = 0xFF;
    gLink.field_14 = -1;
    gLink.scratch_first = &gLink.scratch_60;
    gLink.scratch_second = &gLink.scratch_78;
    for (i = 0; i <= 1; i++)
    {
        gLink.first[i] = &gLink.entries[i].first;
        gLink.second[i] = &gLink.entries[i].second;
        gLink.third[i] = &gLink.entries[i].third;
    }
    gLink.field_09 = 0;
    gLink.ready = 1;
}
