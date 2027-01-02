#define ADDRESS_0200F440 0x0200F440
#define ADDRESS_0836D4B8 0x0836D4B8
#define ADDRESS_0836D4BC 0x0836D4BC

#include "ffta/unsigned_types.h"
typedef void (*CopyCallback)(void *, const void *, int);
extern void CallCopy(void *, const void *, int, CopyCallback);
typedef void (*ClearCallback)(void *, int);
extern void CallClear(void *, int, ClearCallback);
extern u32 Divide(u32, u32);
extern u32 Remainder(u32, u32);
extern void *NextRequest(void);
extern void QueueDmaCopy32(void *, const void *, void *, u16);

void TaskConstructor45_0002BEB0(u8 *scratch, u32 input_number, u32 input_first, u32 input_second, u32 input_compact)
{
    u32 number = (u16)input_number;
    u32 first_offset = (u16)input_first;
    u32 second_offset = (u16)input_second;
    u32 compact = (u8)input_compact;
    u8 *incoming = scratch;
    u8 *context;
    u8 *glyphs;
    u8 *third_tile;
    u8 *output;
    u32 third_displacement;
    /* Retain actual width-limited arguments while constructing context bases. */
    context = *(u8 **)ADDRESS_0200F440;
    glyphs = context + 0x65C;
    output = incoming;
    third_displacement = 64;
    third_tile = output + third_displacement;
    if (number == 0) {
        ClearCallback *clear_cell = (ClearCallback *)ADDRESS_0836D4B8;
        CallClear(incoming, 64, *clear_cell);
        {
            CopyCallback *cell = (CopyCallback *)ADDRESS_0836D4BC;
            u32 source_offset;
            const u8 *source;
            CopyCallback callback;
            source_offset = 0xB1C;
            source = context + source_offset;
            callback = *cell;
            CallCopy(third_tile, source, 32, callback);
        }
        CallClear(output + 96, 32, *clear_cell);
    } else {
        u32 digit_offset = (u16)Divide(number, 100) * 32;
        if (digit_offset != 0) {
            CopyCallback *cell = (CopyCallback *)ADDRESS_0836D4BC;
            const u8 *source;
            CopyCallback callback;
            source = glyphs + digit_offset;
            callback = *cell;
            CallCopy(output, source, 32, callback);
        }
        else
            CallClear(output, 32, *(ClearCallback *)ADDRESS_0836D4B8);
        digit_offset = (u16)Remainder((u16)Divide(number, 10), 10) * 32;
        if (number > 99 || digit_offset != 0) {
            CopyCallback *cell = (CopyCallback *)ADDRESS_0836D4BC;
            u8 *target;
            const u8 *source;
            CopyCallback callback;
            target = output + 32;
            source = glyphs + digit_offset;
            callback = *cell;
            CallCopy(target, source, 32, callback);
        } else {
            ClearCallback *cell = (ClearCallback *)ADDRESS_0836D4B8;
            u8 *target;
            ClearCallback callback;
            target = output + 32;
            callback = *cell;
            CallClear(target, 32, callback);
        }
        digit_offset = (u16)Remainder(number, 10) * 32;
        {
            CopyCallback *cell = (CopyCallback *)ADDRESS_0836D4BC;
            const u8 *source;
            CopyCallback callback;
            source = glyphs + digit_offset;
            callback = *cell;
            CallCopy(third_tile, source, 32, callback);
        }
        {
            ClearCallback *cell = (ClearCallback *)ADDRESS_0836D4B8;
            u8 *target;
            ClearCallback callback;
            target = third_tile + 32;
            callback = *cell;
            CallClear(target, 32, callback);
        }
    }
    QueueDmaCopy32(NextRequest(), output, (void *)(0x06013900 + first_offset), 16);
    QueueDmaCopy32(NextRequest(), third_tile, (void *)(0x06013900 + second_offset), compact != 0 ? 8 : 16);
}
