/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0806B274.c
 * Original SHA-256: 033448e395cfe675c8f4008d900aaab9e648b71612000e8ad216e1e131c3ed40
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_00[0x13];
    u8 x;
    u8 y;
    u8 unknown_15[5];
    s16 first;
} TilePosition0806B274;

typedef struct {
    u8 unknown_00[0xC];
    u8 stride;
    u8 unknown_0D[7];
    u16 *tiles;
} TileMap0806B274;

typedef struct {
    u16 item;
    u8 quantity;
    u8 unknown_03;
} Item0806B274;

typedef struct {
    u8 unknown_0000[0x446D];
    u8 count;
    u8 unknown_446E[0x96];
    Item0806B274 items[0x178];
    u8 unknown_4AE4[0x117];
    u8 type;
    u8 unknown_4BFC[2];
    u8 field_4BFE;
    u8 unknown_4BFF[6];
    u8 counter;
} State0806B274;

extern State0806B274 *data_0200F428;
extern TileMap0806B274 data_030008B0;
extern u8 func_080CC9A0(u8 selector, u16 value);
extern void func_08070170(TilePosition0806B274 *position,
                          TileMap0806B274 *map, u8 row);
extern void func_0806E528(void);

/* Target [0x0806B274, 0x0806B338), 196 complete bytes.
 */
void func_0806B274(TilePosition0806B274 *position)
{
    u8 row;

    if (data_0200F428->field_4BFE != 0) {
        data_0200F428->counter++;
        for (row = 0; row < 4 &&
             position->first + row < data_0200F428->count; row++) {
            if (func_080CC9A0(data_0200F428->type,
                             data_0200F428->items[position->first + row].item)) {
                if (data_0200F428->counter < 40)
                    func_08070170(position, &data_030008B0, row);
                else if (data_0200F428->counter == 40)
                    func_0806E528();
                else if (data_0200F428->counter >= 80)
                    data_0200F428->counter = 0;
            }
        }
    }
}
