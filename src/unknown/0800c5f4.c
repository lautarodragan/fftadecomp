/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0800C5F4.c
 * Original SHA-256: 2c071efe32d4a731a96af5bca7e9af061da7f5248bb56eff01a8f30ecb12d11a
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct {
    u8 unknown_00[0x0E];
    u16 front;
    u8 unknown_10[8];
    u8 *buffers[2];
} ScanlineTask0800C5F4;

/* Complete [0x0800C5F4, 0x0800C600): 12 bytes, 6 instructions. */
u8 *func_0800C5F4(const ScanlineTask0800C5F4 *task)
{
    return task->buffers[task->front];
}
