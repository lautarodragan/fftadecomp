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

void TaskConstructor45_0002BC7C(u8 *scratch, u32 input_number, u32 input_offset)
{
    u32 number = (u16)input_number;
    u32 offset = (u16)input_offset;
    u8 *incoming = scratch;
    u8 *context;
    u8 *glyphs;
    u8 *output;
    /* Proven sibling family: retain incoming pointer until context bases exist. */
    context = *(u8 **)ADDRESS_0200F440;
    glyphs = context + 0x65C;
    output = incoming;
    if (number == 0) {
        CallClear(output, 32, *(ClearCallback *)ADDRESS_0836D4B8);
        {
            CopyCallback *cell = (CopyCallback *)ADDRESS_0836D4BC;
            u8 *target;
            u32 source_offset;
            const u8 *source;
            CopyCallback callback;
            /* Native zero-path cell address precedes target/source construction. */
            target = output + 32;
            source_offset = 0xB1C;
            source = context + source_offset;
            callback = *cell;
            CallCopy(target, source, 32, callback);
        }
    } else {
        u32 digit_offset = (u16)Divide(number, 10) * 32;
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
        digit_offset = (u16)Remainder(number, 10) * 32;
        {
            CopyCallback *cell = (CopyCallback *)ADDRESS_0836D4BC;
            u8 *target;
            const u8 *source;
            CopyCallback callback;
            target = output + 32;
            source = glyphs + digit_offset;
            callback = *cell;
            CallCopy(target, source, 32, callback);
        }
    }
    QueueDmaCopy32(NextRequest(), output, (void *)(0x06013900 + offset), 16);
}
