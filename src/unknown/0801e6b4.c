/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0801E6B4.c
 * Original SHA-256: 5d81580067d30f88b3b4780cc6ee4a7bbfa2889f8f6a03fc1f66387945f6d4b5
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 * Local adaptation: hex dump removed from a comment.
 */
/* Target (32 bytes).
 */
#include "abi/interfaces/08001fec_bindings.h"

struct StateWordSelection {
    u32 unknown_00[5];
    u32 value_14;
    u32 value_18;
};

extern struct StateWordSelection g_state_02007F40;

u32 func_0801E6B4(u8 selector)
{
    if (selector)
        return g_state_02007F40.value_18;
    return g_state_02007F40.value_14;
}
