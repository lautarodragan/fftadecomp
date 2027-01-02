/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 11946243ba373da48154ed04cb3bb31e52dad97b
 * Original file: src/08004B9C.c
 * Original SHA-256: 57819bd9820157fc2a2570d5066b2e86b364fed955708fa756246d6d2604882b
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef struct {
    u16 control;
    u8 unknown_02[0x0A];
    u16 mode;
} SerialRegisters;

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
extern u16 data_04000128;
extern u16 data_04000134;
extern SerialState gLink;
extern void CpuSet(const void *source, void *destination, u32 control);

void InitializeLink(void)
{
    u32 fill;
    s32 i;

    gInterruptEnable &= 0xFF7F;
    *(u16 *)0x04000134 = 0;
    *(u16 *)0x04000128 = 0x6033;
    fill = 0;
    CpuSet(&fill, &gLink, 0x05000056);
    gLink.selected = 0xFF;
    gLink.field_14 = -1;
    gLink.scratch_first = &gLink.scratch_60;
    gLink.scratch_second = &gLink.scratch_78;
    for (i = 0; i <= 1; i++)
    {
        u32 offset = i * sizeof(SerialEntry);
        gLink.first[i] = (SerialBlock *)((u8 *)&gLink.entries[0].first + offset);
        gLink.second[i] = (SerialBlock *)((u8 *)&gLink.entries[0].second + offset);
        gLink.third[i] = &gLink.entries[i].third;
    }
    gLink.field_09 = 0;
    gLink.ready = 1;
}
