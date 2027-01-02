/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0802C5C8.c
 * Original SHA-256: 9b62c43f84bf7986e53b3d5cb3cc46160146b3d7aee19c33199758baa698f8e7
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

/* Target [0802C5C8,0802C624), complete 92 bytes.
 */
void func_0802C5C8(u16 *destination, u16 value, u16 index, u8 mode)
{
    u16 *selected = destination + index;
    u32 quotient;

    if (value > 99)
        value = 99;

    if (value == 0 && mode != 0) {
        selected[0] = 0;
        selected[1] = 0xE0D6;
    } else {
        quotient = (u16)(value / 10u);
        if (quotient != 0)
            quotient += 0xD01E;
        selected[0] = quotient;
        selected[1] = value % 10u + 0xD01E;
    }
}
