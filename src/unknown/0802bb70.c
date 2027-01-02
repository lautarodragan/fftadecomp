/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0802BB70.c
 * Original SHA-256: db4fa092b772865b03f4ec55cc2739acd109c184982c972236ddd3ffa674b63a
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

// Complete [0x0802BB70, 0x0802BC7C): 268 bytes.

typedef struct TransferRecord TransferRecord;
typedef void (*BufferInitializer)(void *destination, u32 size);
typedef void (*BufferCopier)(void *destination, const void *source, u32 size);

extern u8 *data_0200F440;
extern BufferInitializer g_callbacks_0836D4B8[];
extern BufferCopier data_0836D4BC[];
extern TransferRecord *func_0802BA08(void);
extern void func_08000ADC(TransferRecord *entry, const void *source,
                          void *destination, u16 words);

void func_0802BB70(void *destination, u16 value, u16 offset)
{
    u8 *state = data_0200F440;
    u8 *digits = state + 0x65C;
    u8 *buffer = destination;
    u32 tile;

    if (value == 0) {
        g_callbacks_0836D4B8[0](buffer, 0x40);
        data_0836D4BC[0](buffer + 0x40, state + 0xB1C, 0x20);
    } else {
        tile = value / 100 * 0x20;
        if (tile != 0)
            data_0836D4BC[0](buffer, digits + tile, 0x20);
        else
            g_callbacks_0836D4B8[0](buffer, 0x20);
        tile = value / 10 % 10 * 0x20;
        if (value > 99 || tile != 0)
            data_0836D4BC[0](buffer + 0x20, digits + tile, 0x20);
        else
            g_callbacks_0836D4B8[0](buffer + 0x20, 0x20);
        tile = value % 10 * 0x20;
        data_0836D4BC[0](buffer + 0x40, digits + tile, 0x20);
    }

    func_08000ADC(func_0802BA08(), buffer, (u8 *)0x06013900 + offset, 0x18);
}
