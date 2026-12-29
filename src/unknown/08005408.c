/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08005408.c
 * Original SHA-256: d998268393ac15088388c969a725ece87a705b64de9d929784f37b6c88937689
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

extern u32 data_03002BB0;
extern u8 *data_03002BB8;

/* Complete [0x08005408, 0x08005424): 28 bytes, 9 instructions. */
void func_08005408(u8 value)
{
    data_03002BB8[data_03002BB0++] = value;
}
