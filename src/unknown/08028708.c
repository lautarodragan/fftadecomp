#include "ffta/unsigned_types.h"
typedef signed char s8;
extern void SetListRowPalette(u8 *, int, u32);
extern void SetListCursorRow(u8 *, u32);
extern void Call_080023D0(u8 *);
extern void Call_08141540(u32);

extern u8 InputState[];

u32 TaskConstructor45_00028708(u8 *input_request, u32 input_keys)
{
    u8 *request = input_request;
    u16 keys = input_keys;
    u8 *row_control = request + 88;
    int row = 0;
    int changed = 0;
    if (keys & 128) {
        u8 *target = request + 56;
        row = *(s8 *)(row_control + 17);
        SetListRowPalette(target, row, 255);
        if (*(s8 *)(request + 9) > 1) Call_08141540(109);
        Call_080023D0(InputState);
        row = (u8)(row + 1);
        if ((s8)row >= *(s8 *)(request + 9)) row = 0;
        goto apply;
    } else if (keys & 64) {
        u8 *target = request + 56;
        row = *(s8 *)(row_control + 17);
        SetListRowPalette(target, row, 255);
        if (*(s8 *)(request + 9) > 1) Call_08141540(109);
        Call_080023D0(InputState);
        row = (u8)(row - 1);
        if ((s8)row < 0) {
            u32 count = request[9];
            row = (u8)(count - 1);
        }
        changed = 1;
    }
    if (changed) {
apply:
        row = (u32)row << 24;
        SetListCursorRow(row_control, (u32)row >> 24);
        {
            u8 *target = request + 56;
            row >>= 24;
            SetListRowPalette(target, row, 11);
        }
    }
    return 0;
}
