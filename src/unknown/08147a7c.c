/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08147A7C.c
 * Original SHA-256: 970f8ac8846d69a6ecd97bb89d0d64e09b859e968b4f0206818e77366c5f47be
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u16 color;
    u8 unknown_02[10];
} PaletteEntry08147A7C;

typedef struct PaletteTransition PaletteTransition;

extern PaletteEntry08147A7C data_03003E68[];
extern PaletteTransition *func_08146E54(u16 start, u16 end, u16 duration, u16 mode);

/* Target: complete [0x08147A7C, 0x08147AD0), 84 bytes.
 */
PaletteTransition *func_08147A7C(u16 start, u16 count, u16 duration)
{
    u16 end = start + count - 1;
    u16 index;

    if (end > 511)
        end = 511;

    for (index = start; index <= end; index++)
        data_03003E68[index].color = 0;

    return func_08146E54(start, end, duration, 0);
}
