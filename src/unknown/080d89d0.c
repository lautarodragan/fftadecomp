#include "abi/upstream/shubshub/headers-a750d262f7f6/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit 2a176d9897f1543b5742d0a2825214a4484c0649; src/080D89D0.c; SHA256 82b7d3a982f85501b69f749b2362d8c050203ed172a538dbf495d4a697eb0faf; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

/* Complete 080D89D0..080D8A58 (136 bytes).
 */

typedef struct {
    u8 unknown_00;
    u8 unknown_01;
    u8 unknown_02;
    u8 unknown_03;
    u16 unknown_04;
    u16 unknown_06;
    u16 unknown_08;
    void *unknown_0C;
    void *unknown_10;
    u8 unknown_14;
    u8 unknown_15;
    u8 unknown_16;
    u8 unknown_17;
} Payload;

typedef struct {
    u32 unknown_00;
    Payload *payload;
    u32 unknown_08[5];
} Descriptor;

typedef int (*TaskCallback)(void *, void *, void *);

extern void *data_0200F430;
extern int func_080D7B08(void *, void *, void *);
extern void *func_08005954(void *, TaskCallback, u16, void *, void *);

void *func_080D89D0(u8 a0, u8 a1, u8 a2, u8 a3, u16 a4, u16 a5,
                    void *a6, void *a7, u16 a8, u8 a9, u8 a10, u8 a11,
                    u8 a12, void *parent)
{
    Descriptor descriptor;
    Payload payload;

    payload.unknown_00 = a0;
    payload.unknown_01 = a1;
    payload.unknown_02 = a2;
    payload.unknown_03 = a3;
    payload.unknown_04 = a8;
    payload.unknown_06 = a4;
    payload.unknown_08 = a5;
    payload.unknown_0C = a6;
    payload.unknown_10 = a7;
    payload.unknown_14 = a9;
    payload.unknown_15 = a10;
    payload.unknown_16 = a11;
    payload.unknown_17 = a12;
    descriptor.payload = &payload;
    return func_08005954(data_0200F430, func_080D7B08, 0x103C,
                         &descriptor, parent);
}
