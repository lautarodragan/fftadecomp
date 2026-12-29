/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/080DD36C.c
 * Original SHA-256: 805c0d7853ad83d05e4bdd8698cdd29a6110419b3885e9b9d8975f060fe521c3
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

extern void **func_080DD47C(void *object);
extern u8 func_080C8240(void *unit);

/* Complete [0x080DD36C, 0x080DD380): 20 bytes, 8 instructions. */
u8 func_080DD36C(void *object)
{
    return func_080C8240(*func_080DD47C(object));
}
