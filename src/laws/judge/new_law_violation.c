/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0802DF50.c
 * Original SHA-256: 2d9effcc4e8ea26ffd3b53d86ea5ba570457781e2aebbac49e82ff7e5ebac4e8
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x0802DF50 NewLawViolation */
#include "laws/functions.h"

extern void (*const gClearBytes[])(void *destination, u32 size) __asm__("g_callbacks_0836D4B8");

/* The first free entry, cleared, or 0. */
LawViolation *NewLawViolation(void)
{
    LawViolation *entry = gLawViolations;
    int i;

    for (i = 0; i < VIOLATIONS_MAX; i++, entry++) {
        if (entry->law == LAW_NONE) {
            gClearBytes[0](entry, sizeof(*entry));
            return entry;
        }
    }
    return 0;
}
