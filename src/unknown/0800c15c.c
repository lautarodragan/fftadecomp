/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0800C15C.c
 * Original SHA-256: 916373037fb194feaef24cc52e2c8cd13af301098359460b7fcbc3ed0118c841
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

struct ResourceTable0800C15C;

extern u32 GetLayerStepNumber(const struct ResourceTable0800C15C *table);
extern void GetLayerStep(const struct ResourceTable0800C15C *table, s16 index,
                        u16 *first, u16 *second, u16 *third, u16 *fourth);
extern void GetLayerPicture(const struct ResourceTable0800C15C *table, u16 index,
                        u32 *offset, u16 *first, u16 *second,
                        u16 *third, u16 *fourth);

/* Target: 0x0800C15C..0x0800C1AC, 80 bytes / 35 instructions. */
void func_0800C15C(const struct ResourceTable0800C15C *table,
                   u16 *first, u16 *second)
{
    u16 entry;
    u8 index = GetLayerStepNumber(table);

    GetLayerStep(table, index, &entry, 0, 0, 0);
    GetLayerPicture(table, entry & 0x3FFF, 0, first, second, 0, 0);
}
