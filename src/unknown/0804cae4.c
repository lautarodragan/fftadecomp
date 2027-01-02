/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0804CAE4.c
 * Original SHA-256: 6115cac09e7abeb379a64be2eaa088e06eb81ed36792325ad739744ffbfd6e0f
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

/* Complete [0x0804CAE4, 0x0804CBB2): 206 bytes.
 */

typedef struct Work0804CAE4 {
    u8 mode;
    u8 unknown_01[7];
    u16 timer;
    u16 count;
    u16 queue[16];
} Work0804CAE4;

typedef void (*BufferInitializer)(void *destination, u32 size);

extern Work0804CAE4 *data_0201F544;
extern BufferInitializer g_callbacks_0836D4B8[];

extern void *func_0804CA58(u32 bytes);
extern void func_0804CA6C(void *block);
extern u16 *func_0804CA80(void);
extern u8 func_0804E008(void);
extern void func_0804E014(u8 enabled);
extern u8 func_0804CBB4(void);

void func_0804CAE4(void *unused, u8 *state)
{
    switch (*state) {
    case 0:
        data_0201F544 = func_0804CA58(sizeof(Work0804CAE4));
        g_callbacks_0836D4B8[0](data_0201F544, sizeof(Work0804CAE4));
        *state = 3;
        break;
    case 1:
        if (data_0201F544 == 0)
            break;
        func_0804CA6C(data_0201F544);
        data_0201F544 = 0;
        *func_0804CA80() = 1;
        *state = 5;
        break;
    case 3:
        if (func_0804E008() != 9)
            break;
        data_0201F544->mode = 8;
        data_0201F544->timer = 0;
        data_0201F544->queue[data_0201F544->count++] = 0;
        data_0201F544->timer = 25;
        *state = 2;
        break;
    case 2:
        if (!func_0804CBB4())
            break;
        func_0804E014(0);
        *state = 4;
        break;
    case 4:
        if (func_0804E008() != 9)
            break;
        *state = 1;
        break;
    }
}
