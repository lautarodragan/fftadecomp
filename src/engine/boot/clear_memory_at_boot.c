/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08002710.c
 * Original SHA-256: 36caa01fb7433ace997b4f50a64263b35e29652794f419fd552499c113aa3ca7
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

extern u32 data_03000930[2];
extern u32 gSoftReset;
extern void ClearWorkMemory(void);
extern void ClearVideoMemory(void);

void ClearMemoryAtBoot(void)
{
    if (data_03000930[0] == 0xa51d && data_03000930[1] == 0xc269)
        gSoftReset = 1;
    else
        gSoftReset = 0;

    ClearWorkMemory();
    ClearVideoMemory();

    data_03000930[0] = 0xa51d;
    data_03000930[1] = 0xc269;
}
