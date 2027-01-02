/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0812B230.c
 * Original SHA-256: acff0b6656c47c42b233f0a6f80d9b6d6d4f95fce5d6ffe81e4ccfaed1b123ed
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct {
    u8 unknown_00[6];
    u8 done;
} Owner0812B230;

/* The actual scheduler copies all 28 bytes. Unknown fields are not initialized
 * by this owner; the callback consumes the owner and variant prefix fields. */
typedef struct {
    u16 phase;
    u8 unknown_02[2];
    Owner0812B230 *owner;
    u8 unknown_08[12];
    u16 variant;
    u8 unknown_16[6];
} Request0812B230;

typedef struct State0812B230 State0812B230;
typedef s32 (*Callback0812B230)(void *, Request0812B230 *, State0812B230 *);

extern s32 UpdateNameEntry(void *, Request0812B230 *, State0812B230 *);
/* Conditional ordinary ABI view from the full helper and callback entries.
 * The immutable scheduler definition instead uses a generic unsigned-word
 * callback; nominal cross-TU source compatibility is not asserted here. */
extern void *AddSceneTask(Callback0812B230, u16, Request0812B230 *, void *);

/* Complete [0x0812B230, 0x0812B258): 40 bytes including final literal. */
void StartClanNameEntry(Owner0812B230 *owner)
{
    Request0812B230 request;

    owner->done = 0;
    request.owner = owner;
    request.variant = 0;
    AddSceneTask(UpdateNameEntry, 0x334, &request, 0);
}
