/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080EDBDC.c
 * Original SHA-256: f50aa32a94d6906c2a42d1a705e054c000cc15252c3d18862df0c1c22205d018
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

/* 0x080EDBDC..0x080EDC08: complete 44-byte object completion wrapper. */
extern u32 IsTaskDone(const void *object);
extern void DestroyTask(void *object);

static inline u8 object_finished(const void *object)
{
    if (IsTaskDone(object))
        return 1;
    return 0;
}

void *func_080EDBDC(void *object)
{
    if (object && object_finished(object)) {
        DestroyTask(object);
        return 0;
    }
    return object;
}
