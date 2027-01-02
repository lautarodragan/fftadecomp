/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/081480C4.c
 * Original SHA-256: 166ea877fc0361756e968469125f8082a881ce951a5fb84c1e48a4553fc9e275
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

extern void *AddPaletteSequence(u16 first, u16 last, u16 duration, u16 flags,
                           void *context, void *data);

/* Target: complete [0x081480C4, 0x08148104), 64 bytes.
 */
void *StartPaletteSequence(u16 first, u16 count, u16 duration, void *context,
                    void *data)
{
    u16 last = first + count - 1;

    if (last > 511)
        last = 511;
    return AddPaletteSequence(first, last, duration, 0, context, data);
}
