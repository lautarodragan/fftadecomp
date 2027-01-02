/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08127C54.c
 * Original SHA-256: 33fb8f4236777ebf59eea02db9b3814a5614c9a04150c58e2fa11640ca4e8348
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

/* Complete [0x08127C54, 0x08127C94): 64 bytes including callback literal.
 * The eight-byte argument arrives by value in r1/r2. */
typedef struct {
    u8 unknown_00[6];
    u8 complete;
    u8 unknown_07;
    void *parent;
} Owner08127C54;

typedef struct {
    u8 first;
    u8 second;
    s16 value;
    u16 unknown_04;
    u16 third;
} Args08127C54;

typedef struct {
    u32 unknown_00;
    Owner08127C54 *owner;
    s32 value;
    u8 unknown_0C[8];
    u16 first;
    u16 second;
    u16 third;
    u16 unknown_1A;
} Request08127C54;

typedef u32 (*TaskCallback08127C54)(void *, void *, void *);
extern u32 UpdateUnitRaise(void *, void *, void *);
extern void *AddSceneTask(TaskCallback08127C54, u16, void *, void *);

void StartUnitRaise(Owner08127C54 *owner, Args08127C54 args)
{
    Request08127C54 request;

    owner->complete = 0;
    request.owner = owner;
    request.value = args.value;
    request.first = args.first;
    request.second = args.second;
    request.third = args.third;
    AddSceneTask(UpdateUnitRaise, 0x140, &request, owner->parent);
}
