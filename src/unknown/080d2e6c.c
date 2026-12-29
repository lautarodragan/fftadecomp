/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/080D2E6C.c
 * Original SHA-256: 8eca6bb628cfc960516c635745d8c70458036fc823305959859c3de97a1b8ebf
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct {
    u8 unknown_00[2];
    u8 selection : 5;
    u8 primary : 1;
    u8 secondary : 1;
    u8 unknown_17 : 1;
    u8 unknown_03[3];
} ActionEntry;

/* 0x080D2E6C..0x080D2E78, six Thumb instructions. */
void func_080D2E6C(ActionEntry *entry)
{
    entry->primary = 0;
}
