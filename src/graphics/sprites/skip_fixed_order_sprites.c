/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080116DC.c
 * Original SHA-256: d5cd592c9faae6c4de5b6a8fbba955bea4d67641ae5188e9e4ef3c19daf2e981
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

/* 080116DC..08011710: complete 52-byte target, 26 instructions.
 */
typedef struct Entry080116DC Entry080116DC;
struct Entry080116DC {
    u8 unknown_00[0x14];
    u16 field_14;
    u8 unknown_16[7];
    u8 field_1D;
    u8 unknown_1E[0x1E];
    Entry080116DC *next;
};

typedef struct {
    Entry080116DC **source;
    Entry080116DC *value;
} Snapshot080116DC;

static inline u8 should_skip(Entry080116DC *entry)
{
    if (entry->field_1D == 0)
        return 1;
    if (entry->field_1D == 1)
        return 1;
    if (entry->field_14 & 0x80)
        return 1;
    return 0;
}

void SkipFixedOrderSprites(Snapshot080116DC *snapshot)
{
    Entry080116DC *entry = *snapshot->source;

    while (should_skip(entry)) {
        entry = entry->next;
        if (entry == 0)
            break;
    }
    snapshot->value = entry;
}
