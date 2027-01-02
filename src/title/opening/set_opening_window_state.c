/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0813EC5C.c
 * Original SHA-256: 2b7e9cb16b89be365e4a79c05196b6804eac7d8e1f2eac0d877289547546586c
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

void SetOpeningWindowState(u8 *destination, u8 value)
{
    *destination = value;
}
