/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0802C624.c
 * Original SHA-256: ec73c27089b404aea3f15fb392d70d86605281336b52b648c854db9d08faf363
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct TransferRecord TransferRecord;
typedef void (*BufferCopier)(void *destination, const void *source, u32 size);
typedef void (*BufferInitializer)(void *destination, u32 size);

extern u8 *data_0200F440;
extern BufferCopier data_0836D4BC[];
extern BufferInitializer g_callbacks_0836D4B8[];
extern void func_0802BD44(void *destination, const void *source);
extern TransferRecord *func_0802BA08(void);
extern void func_08000ADC(TransferRecord *entry, const void *source,
                          void *destination, u16 words);

// Complete [0x0802C624, 0x0802C72C): 264 bytes.
void func_0802C624(u8 *buffer, u16 value, u16 offset)
{
    u8 *state = data_0200F440;
    u8 *digits = state + 0x65C;
    u16 glyph;

    if (value > 99)
        value = 99;

    data_0836D4BC[0](buffer, state + 0xA7C, 0x20);
    g_callbacks_0836D4B8[0](buffer + 0x20, 0x20);

    if (value == 0) {
        data_0836D4BC[0](buffer + 0x40, state + 0xA7C, 0x20);
        g_callbacks_0836D4B8[0](buffer + 0x60, 0x20);
        func_0802BD44(buffer + 0x50, digits + 39 * 0x20);
    } else {
        glyph = value / 10 * 0x20;
        if (glyph != 0)
            func_0802BD44(buffer + 0x10, digits + glyph);

        data_0836D4BC[0](buffer + 0x40, state + 0xA7C, 0x20);
        g_callbacks_0836D4B8[0](buffer + 0x60, 0x20);
        glyph = value % 10 * 0x20;
        func_0802BD44(buffer + 0x50, digits + glyph);
    }

    func_08000ADC(func_0802BA08(), buffer, (u8 *)0x06009440 + offset, 0x20);
}
