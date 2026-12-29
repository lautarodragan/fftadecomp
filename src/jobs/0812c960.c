/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0812C960.c
 * Original SHA-256: bd73610792e7b62b74e58285e4b946c5e3b4db8f98f521da0cc8fb27cd65726d
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

extern u32 func_080C92F0(void *object, u32 selector);

u8 func_0812C960(void *object)
{
    if (!(func_080C92F0(object, 0x16) & 0x80))
        return 0;
    return 1;
}
