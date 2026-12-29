/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0809A0C8.c
 * Original SHA-256: d61b3c00dd690d3e88cd8737158aac26a6695a3f370316fc49e89cef0e0b9372
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct {
    u8 unknown00[0x24];
    u32 flags;
} FlagObject;

/* Complete [0x0809A0C8, 0x0809A0D2): 10 bytes, 5 instructions. */
u8 func_0809A0C8(const FlagObject *object)
{
    return !(object->flags & 2);
}
