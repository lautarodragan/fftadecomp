/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: c803ae6c4b19755e65d4b2e8202e99b71973da43
 * Original file: src/0809ADEC.c
 * Original SHA-256: b0deb1ee0921eff8715656f7eda97b86e739b4174e1c91fc5b3254884338d8cc
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "ffta.h"

typedef struct {
    u16 start_x;
    u16 start_y;
    u16 end_x;
    u16 end_y;
    s16 delta_x;
    s16 delta_y;
    u16 magnitude_x;
    u16 magnitude_y;
    s16 half_maximum;
    s16 maximum;
    u16 field_14;
} Record0809ADEC;

extern s32 func_081426B8(s32 numerator, s32 denominator);

/* Complete [0x0809ADEC, 0x0809AE82): 150 bytes, 73 instructions.
 */
void func_0809ADEC(Record0809ADEC *record, u16 start_x, u16 start_y,
                   u16 end_x, u16 end_y, u16 value)
{
    s32 delta_x;
    s32 delta_y;
    s32 magnitude_x;
    s32 magnitude_y;

    record->start_x = start_x;
    record->start_y = start_y;
    record->end_x = end_x;
    record->end_y = end_y;
    record->field_14 = value;
    delta_x = (s16)end_x - (s16)start_x;
    record->delta_x = delta_x;
    delta_y = (s16)end_y - (s16)start_y;
    record->delta_y = delta_y;

    magnitude_x = record->delta_x;
    if (magnitude_x < 0)
        magnitude_x = -magnitude_x;
    magnitude_y = record->delta_y;
    if (magnitude_y < 0)
        magnitude_y = -magnitude_y;

    if (magnitude_x > magnitude_y)
        record->maximum = magnitude_x;
    else
        record->maximum = magnitude_y;
    record->half_maximum = record->maximum >> 1;

    if (record->delta_x != 0)
        record->delta_x = func_081426B8(record->delta_x,
            record->delta_x < 0 ? -record->delta_x : record->delta_x);
    if (record->delta_y != 0)
        record->delta_y = func_081426B8(record->delta_y,
            record->delta_y < 0 ? -record->delta_y : record->delta_y);

    record->magnitude_x = magnitude_x;
    record->magnitude_y = magnitude_y;
}
