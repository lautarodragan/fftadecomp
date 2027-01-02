/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/080245DC.c
 * Original SHA-256: d7cb2ade6532f6aaf4bfa68ac87e5f913d64cbcaaeef847788e72713a746b121
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

/* Target: complete [0x080245DC, 0x08024670), 148 bytes. */
typedef struct {
    u8 unknown_00[7];
    u8 flags;
} InputState;

typedef struct {
    u16 unknown_00;
    u8 count;
    u8 index;
    u32 unknown_04;
    u32 *words;
    u8 *flags;
} TableSlot;

extern InputState gKeys;
extern TableSlot data_03002710;
extern TableSlot gVBlankRoutine2;
extern void *data_03002778;
extern u32 data_03000E54;
extern void PauseRoutine(TableSlot *table, u8 index);
extern void func_08022E24(void);
extern void StopBackdrop(void);
extern void *func_08022840(u32 size);

void func_080245DC(u8 reset)
{
    TableSlot *table;

    gKeys.flags &= 0xfe;
    table = &data_03002710;
    table->index = 0;
    PauseRoutine(table, 0);
    PauseRoutine(table, 3);
    PauseRoutine(table, 4);
    PauseRoutine(table, 2);
    PauseRoutine(table, 5);
    PauseRoutine(table, 6);
    PauseRoutine(table, 7);
    gVBlankRoutine2.index = 0;
    PauseRoutine(&gVBlankRoutine2, 0);
    if (reset) {
        func_08022E24();
        StopBackdrop();
    }
    {
        void **buffer = &data_03002778;
        u32 size = 0xc600;

        *buffer = func_08022840(size);
        data_03000E54 = size;
    }
}
