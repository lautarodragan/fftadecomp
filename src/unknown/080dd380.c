/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/080DD380.c
 * Original SHA-256: 4bfcc6b99e03169b449e04edf8f3f92aec07a7c074450db55026942477df20db
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

extern void *AllocateForAnimation(u32 size);
extern void FreeForAnimation(void *pointer);
extern void *func_08096D7C(void);
extern u32 func_08099CDC(void *context, void **list);

/* Complete [0x080DD380, 0x080DD3C2): 66 bytes, 29 instructions. */
u8 func_080DD380(void **destination)
{
    void **list = AllocateForAnimation(0x60);
    u8 count = func_08099CDC(func_08096D7C(), list);
    u8 index;

    for (index = 0; index < count; index++)
        destination[index] = list[index];
    FreeForAnimation(list);
    return count;
}
