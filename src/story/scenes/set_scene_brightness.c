/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08121E30.c
 * Original SHA-256: 902c099c7151da1de06ca4cb6caf103e71465d7e5d7f25d240a81d33d2ab768d
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_00[0x0E];
    u8 field_0E;
} State08121E30;

extern State08121E30 *gStoryScene;

/* Complete [0x08121E30, 0x08121E3C): 12 bytes, 4 instructions.
 */
void SetSceneBrightness(u8 value)
{
    gStoryScene->field_0E = value;
}
