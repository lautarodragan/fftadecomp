/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/080DD35C.c
 * Original SHA-256: e3b44b7ad993cd8d9776db932dccb5d45f0c2faea642021c53971c313ecbefc8
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

extern u8 func_080C8240(void *unit);

/* Complete [0x080DD35C, 0x080DD36C): 16 bytes, 7 instructions. */
u8 func_080DD35C(void **object)
{
    return func_080C8240(*object);
}
