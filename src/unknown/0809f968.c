/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0809F968.c
 * Original SHA-256: a9a9230a76c71cff5ac48a8e26ae47f80652bcb1c6a1fb76bd3c6d7abd70d391
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct {
    u8 unknown_00[0xD0];
    u16 counters[3];
} Unit0809F968;

typedef struct {
    Unit0809F968 *unit;
} Entry0809F968;

extern s32 func_08099CDC(void *context, Entry0809F968 **entries);
extern u8 func_0812E4A8(const void *unit);

/* Complete [0x0809F968, 0x0809F9A6): 62 bytes, 29 instructions. */
void func_0809F968(void *context)
{
    Entry0809F968 *entries[13];
    s32 count = func_08099CDC(context, entries);
    s32 i;

    for (i = 0; i < count; i++) {
        Unit0809F968 *unit = entries[i]->unit;

        if (func_0812E4A8(unit) == 0) {
            unit->counters[0] = 0;
            unit->counters[2] = 0;
        }
    }
}
