/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08011710.c
 * Original SHA-256: 66783658f0dafa87d965063f8322fe496170bc5a631e26038a00c52799e8186b
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x08011710 FindNullPointer */
#include "ffta/types.h"

s16 FindNullPointer(void *const *pointers, u16 count)
{
    s16 i;

    for (i = 0; i < count; i++) {
        if (pointers[i] == 0)
            return i;
    }
    return -1;
}
