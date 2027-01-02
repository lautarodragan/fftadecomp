/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0800323C.c
 * Original SHA-256: 5f44f6f5a4b239d47561473a924959905c8e8fa6cf8565742ff134808ec4fded
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

/* 0x0800323C - 116 bytes. Initialize the four display register records. */
typedef struct {
    u16 *control;
    u16 *horizontal_offset;
    u16 *vertical_offset;
    u8 unknown_0c;
    u8 unknown_0d;
    u8 *tiles;
    void *destination;
} Display0800323C;

extern Display0800323C gBackground0;
extern Display0800323C gBackground1;
extern Display0800323C gBackground2;
extern Display0800323C gBackground3;
extern u16 data_03000942[];

void InitializeBackgrounds(void)
{
    gBackground0.control = &data_03000942[0];
    gBackground0.horizontal_offset = &data_03000942[4];
    gBackground0.vertical_offset = &data_03000942[5];
    gBackground0.unknown_0c = 0;
    gBackground0.unknown_0d = 0;
    gBackground0.tiles = 0;
    gBackground0.destination = 0;

    gBackground1.control = &data_03000942[1];
    gBackground1.horizontal_offset = &data_03000942[6];
    gBackground1.vertical_offset = &data_03000942[7];
    gBackground1.unknown_0c = 0;
    gBackground1.unknown_0d = 0;
    gBackground1.tiles = 0;
    gBackground1.destination = 0;

    gBackground2.control = &data_03000942[2];
    gBackground2.horizontal_offset = &data_03000942[8];
    gBackground2.vertical_offset = &data_03000942[9];
    gBackground2.unknown_0c = 0;
    gBackground2.unknown_0d = 0;
    gBackground2.tiles = 0;
    gBackground2.destination = 0;

    gBackground3.control = &data_03000942[3];
    gBackground3.horizontal_offset = &data_03000942[10];
    gBackground3.vertical_offset = &data_03000942[11];
    gBackground3.unknown_0c = 0;
    gBackground3.unknown_0d = 0;
    gBackground3.tiles = 0;
    gBackground3.destination = 0;

}
