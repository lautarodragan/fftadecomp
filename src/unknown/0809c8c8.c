#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/0809C8C8.c; SHA256 067d95241b2b3e51a155c83aa205ea4adeba047a41c3c805f2f46756fbf0b0e4; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

typedef struct {
    u8 unknown_00[0xE];
    s16 value_0E;
    s16 value_10;
    u8 unknown_12[0xA];
    u8 flags;
    u8 direction;
} Record0809C8C8;

/* Complete [0x0809C8C8, 0x0809C9E8): 288 bytes, 144 instructions.
 */
s32 func_0809C8C8(Record0809C8C8 *record, s32 step)
{
    if (record->flags & 2) {
        return 0;
    }
    switch (record->direction) {
    case 1:
        if (!(record->flags & 1)) {
            if (record->value_0E < 12) {
                record->value_0E += step;
                return 1;
            }
            record->flags |= 1;
            return 1;
        }
        record->flags |= 1;
        record->value_0E -= step;
        if (record->value_0E > 0) {
            return 1;
        }
        record->value_0E = 0;
        record->direction = 0;
        record->flags |= 2;
        return 1;
    case 2:
        if (!(record->flags & 1)) {
            if (record->value_0E > -12) {
                record->value_0E -= step;
                return 1;
            }
            record->flags |= 1;
            return 1;
        }
        record->flags |= 1;
        record->value_0E += step;
        if (record->value_0E < 0) {
            return 1;
        }
        record->value_0E = 0;
        record->direction = 0;
        record->flags |= 2;
        return 1;
    case 3:
        if (!(record->flags & 1)) {
            if (record->value_10 < 12) {
                record->value_10 += step;
                return 1;
            }
            record->flags |= 1;
            return 1;
        }
        record->flags |= 1;
        record->value_10 -= step;
        if (record->value_10 > 0) {
            return 1;
        }
        record->value_10 = 0;
        record->direction = 0;
        record->flags |= 2;
        return 1;
    case 4:
        if (!(record->flags & 1)) {
            if (record->value_10 > -12) {
                record->value_10 -= step;
                return 1;
            }
            record->flags |= 1;
            return 1;
        }
        record->value_10 += step;
        if (record->value_10 < 0) {
            return 1;
        }
        record->value_10 = 0;
        record->direction = 0;
        record->flags |= 2;
        return 1;
    }
    return 0;
}
