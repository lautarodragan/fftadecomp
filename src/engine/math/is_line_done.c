/* Byte-identical upstream C import: c9e042201cbff2afeb0108cda849e8eb036ee382.
 * Linkage aliases only; no emitted instructions or helper implementations.
 * Local adaptation: hex dump removed from a comment. */

#define IsLineDone IsLineDone
/* 0x08007880 - 18 bytes
 */
#include "ffta/types.h"

typedef struct CompletionState {
    u8 unknown_00[0x28];
    s32 remaining;
} CompletionState;

u32 IsLineDone(const void *state)
{
    const CompletionState *completion = state;
    u32 result = 0;

    if (completion->remaining <= 0) {
        result = 1;
    }
    return result;
}
