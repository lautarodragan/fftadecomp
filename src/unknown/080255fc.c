#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080255FC.c; SHA256 90942320b01226e8e45d469e1507d3e5335e263b8bbb75c3cf8524079d97e3de; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

/* Complete [0x080255FC, 0x08025688): 140 bytes, 59 instructions.
 *
 * Clears saved position `index`.  Index 4 also clears entries 5, 6..8 and
 * 13..15 and state flag 0x20; index 2 also clears `selected`.
 *
 * The table is addressed here as 0x440 + 4 * index (`movs #0x88`/`lsls #3`)
 * under `cmp #15`/`bhi`, so it has 16 entries and ends where the 0x480 table
 * of src/08028FF4.c begins.  src/0802800C.c, src/08028B20.c and
 * src/080284A0.c address the same halfword pairs as 0x444 + 4 * window
 * index, which is entry `window index + 1` of this table.
 */
typedef struct {
    s16 top;
    s16 row;
} SavedPosition;

typedef struct {
    u8 unknown_00[0x18];
    u32 selected;
    u8 unknown_1C[0x424];
    SavedPosition positions[16];
} MenuControl;

typedef struct {
    u8 unknown_00[0x94];
    u16 flags;
} MenuState;

extern MenuControl *data_0200F438;
extern MenuState g_state_0200F390;

void func_080255FC(u8 index)
{
    SavedPosition *position;
    s32 i;

    if (index < 16) {
        position = &data_0200F438->positions[index];
        position->top = 0;
        position->row = 0;
        if (index == 4) {
            position = &data_0200F438->positions[5];
            position->top = 0;
            position->row = 0;
            for (i = 0; i < 3; i++) {
                position = &data_0200F438->positions[6 + i];
                position->top = 0;
                position->row = 0;
            }
            for (i = 0; i < 3; i++) {
                position = &data_0200F438->positions[13 + i];
                position->top = 0;
                position->row = 0;
            }
            g_state_0200F390.flags &= ~0x20;
        } else if (index == 2) {
            data_0200F438->selected = 0;
        }
    }
}
