/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0813EDA0.c
 * Original SHA-256: b69f1f743fea5854b802e27ee013bd0470b641ea0da23a6331b19043fa76a8e6
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

extern void StartHBlankDma(u32 channel, const void *source,
                          void *destination, u32 control);

/* Target [0x0813EDA0, 0x0813EDFC), 92 complete bytes.
 */
void SetDisplayControlBelowLine(u8 channel, u16 *buffer, u8 split, u16 first, u16 second)
{
    u8 row;

    for (row = 0; row < split; row++)
        buffer[row] = first;
    for (row = split; row < 160; row++)
        buffer[row] = second;
    StartHBlankDma(channel, buffer, (void *)0x04000000, 0x20400001);
}
