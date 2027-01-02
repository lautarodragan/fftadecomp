/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08012014.c
 * Original SHA-256: 33d7ee508f35311711da9d1b0def4ed6b41d5d0d9dc6f8a65e37a299535b6984
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct Transfer08012014 {
    u8 status;
    u8 kind;
    u8 unknown_02[2];
    const void *source;
    void *destination;
    u32 control;
    u8 unknown_10[8];
    struct Transfer08012014 *next;
} Transfer08012014;

typedef struct {
    u8 unknown_00[0x2c];
    union {
        void *unit;
        u32 packed;
    } subject;
    u32 tile_offset;
    u8 unknown_34[6];
    u16 options;
    u8 unknown_3c[0x758 - 0x3c];
    Transfer08012014 first_transfer;
    Transfer08012014 second_transfer;
} Context08012014;

typedef void (*BufferCopier08012014)(void *destination, const void *source,
                                    u32 size);

extern Context08012014 *data_0200918C;
extern u8 data_02003CB0[];
extern u8 data_03003B20[];
extern u8 data_06010000[];
extern BufferCopier08012014 const data_0836D4BC[];
extern u8 func_080CB78C(void *unit);
extern u8 func_080C8240(void *unit);
extern u8 func_080CB7C0(void *unit, u8 selector);
extern u32 func_080CB8B4(void *destination, u8 index);
extern void func_08000ADC(Transfer08012014 *record, const void *source,
                          void *destination, u16 words);
extern void func_080CB8D4(void *object, u8 index);

/* Target: complete [0x08012014, 0x080120F0), 220 bytes.
 */
void func_08012014(void)
{
    u8 graphic;
    u8 palette;
    u16 size;
    u16 half;

    if (!(data_0200918C->options & 0x80)) {
        graphic = data_0200918C->subject.packed >> 8;
        palette = data_0200918C->subject.packed;
    } else {
        void *unit = data_0200918C->subject.unit;

        graphic = func_080CB78C(unit);
        palette = func_080CB7C0(unit, !func_080C8240(unit));
    }
    size = func_080CB8B4(data_02003CB0, graphic);
    half = size >> 1;
    func_08000ADC(&data_0200918C->first_transfer, data_02003CB0,
                  data_06010000 + data_0200918C->tile_offset, half >> 2);
    func_08000ADC(&data_0200918C->second_transfer, data_02003CB0 + half,
                  data_06010000 + data_0200918C->tile_offset + half,
                  half >> 2);
    func_080CB8D4(data_02003CB0 + size, palette);
    data_0836D4BC[0](data_03003B20, data_02003CB0 + size, 0x60);
}
