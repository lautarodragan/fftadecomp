/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/080D2AD0.c
 * Original SHA-256: 0397ab3002ea3b07e0a6c213266e2996113ea859671a4d90d84a56bf553f3e8d
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

// Complete [0x080D2AD0, 0x080D2BF4): 292 bytes.

typedef struct {
    u16 id : 10;
    u16 unknown_01 : 8;
    u8 status : 3;
    u8 unknown_02 : 3;
    u8 unknown_03[13];
} __attribute__((packed)) Record080D2AD0;

extern u8 func_080C9540(u16 bit_index);

u32 func_080D2AD0(Record080D2AD0 *records, s32 count, Record080D2AD0 **output,
                  s32 limit)
{
    Record080D2AD0 *record = records;
    s32 i;
    u32 found_count = 0;

    for (i = 0; i < count; i++, record++) {
        u8 found = 0;

        if (record->id == 0)
            continue;
        switch (record->id) {
        case 0x16D:
        case 0x170:
            found = 1;
            break;
        case 0x173:
            if (func_080C9540(0x36))
                found = 1;
            break;
        case 0x16E:
        case 0x16F:
        case 0x171:
        case 0x172:
        case 0x174:
        case 0x175:
            if ((record->id == 0x174 || record->id == 0x175) &&
                !func_080C9540(0x36))
                break;
            if (func_080C9540(record->id + 0x2FE))
                found = 1;
            if (func_080C9540(record->id + 0x2FF))
                found = 1;
            break;
        }
        if (found) {
            *output++ = record;
            found_count++;
            records->status = 1;
            if (--limit == 0)
                return found_count;
        }
    }
    return found_count;
}
