/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08022874.c
 * Original SHA-256: 94b76ee67674a218e5219e36e0fb94e946cfc910ee47d81ea9958c569739417e
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef struct DisplayRecord {
    u16 *control;
    u16 *horizontal_offset;
    u16 *vertical_offset;
    u8 width;
    u8 height;
    u8 *tiles;
    void *destination;
} DisplayRecord;

extern DisplayRecord gBackground0;
extern DisplayRecord gBackground1;
extern DisplayRecord gBackground2;
extern DisplayRecord gBackground3;
extern u16 data_03000942[];
extern u8 data_06007000[];
extern u8 data_06006000[];
extern u8 data_06008000[];
extern u8 data_06005800[];
extern u8 data_06005000[];
extern void SetUpBackground(u8 layer, u8 format, u8 mode, s16 x, s16 y,
                          void *source, void *destination);

/* 08022874..0802292C: 184 bytes, 69 instructions, including literal pools. */
void func_08022874(void)
{
    gBackground0.control = &data_03000942[0];
    gBackground0.horizontal_offset = &data_03000942[4];
    gBackground0.vertical_offset = &data_03000942[5];
    gBackground0.width = 64;
    gBackground0.height = 32;
    gBackground0.tiles = (u8 *)0x06000000;
    gBackground0.destination = data_06007000;

    gBackground1.control = &data_03000942[1];
    gBackground1.horizontal_offset = &data_03000942[6];
    gBackground1.vertical_offset = &data_03000942[7];
    gBackground1.width = 64;
    gBackground1.height = 32;
    gBackground1.tiles = (u8 *)0x06000000;
    gBackground1.destination = data_06006000;

    SetUpBackground(2, 0, 0, 0, 0, data_06008000, data_06005800);
    SetUpBackground(3, 0, 0, 0, 0, data_06008000, data_06005000);

    gBackground2.control = &data_03000942[2];
    gBackground2.horizontal_offset = &data_03000942[8];
    gBackground2.vertical_offset = &data_03000942[9];

    gBackground3.control = &data_03000942[3];
    gBackground3.horizontal_offset = &data_03000942[10];
    gBackground3.vertical_offset = &data_03000942[11];
}
