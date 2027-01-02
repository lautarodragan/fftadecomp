/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08126BFC.c
 * Original SHA-256: 27c249c583cb3651ab122aa30e30d4f829f6ff1558a6755aa572561d59500e0a
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

/* 0x08126BFC..0x08126D32: 310 bytes, 143 reachable instructions. */
typedef struct {
    u8 unknown_00[0xF8];
    u8 direction;
} ObjectData;

typedef struct {
    ObjectData *data;
    u8 unknown_04[0x2C];
    u32 flags;
} SceneObject;

typedef struct {
    u8 unknown_00[6];
    u8 complete;
} EffectOwner;

typedef struct {
    u16 phase;
    u8 unknown_02[2];
    EffectOwner *owner;
    u8 unknown_08[0xC];
    u8 index;
    u8 unknown_15;
    u16 destination;
    u16 alternate;
} EffectCommand;

typedef struct {
    EffectOwner *owner;
    SceneObject *object;
    u8 current;
    u8 destination;
    u8 timer;
    u8 alternate;
} EffectState;

extern ObjectData *FindSceneUnit(u8);
extern void *func_08096D7C(EffectOwner *);
extern SceneObject *func_08099560(void *, ObjectData *);
extern void func_0809836C(SceneObject *, u32, s8, u32);
extern void SetActorFacing(SceneObject *, u32, u8);

u32 UpdateUnitTurn(void *task, EffectCommand *command, EffectState *state)
{
    switch (command->phase) {
    case 0:
    {
        ObjectData *data = FindSceneUnit(command->index);
        s32 difference;

        state->owner = command->owner;
        state->object = func_08099560(func_08096D7C(state->owner), data);
        state->current = data->direction;
        state->destination = command->destination;
        state->timer = 6;
        state->alternate = command->alternate;
        if (state->current > state->destination) {
            difference = state->current - state->destination;
            state->current--;
        } else {
            difference = state->destination - state->current;
            state->current++;
        }
        if (difference != 2)
            state->current = state->destination;
        if (!state->alternate || (state->object->flags & 4)) {
            func_0809836C(state->object, 1, (s8)state->current, 0);
            state->object->data->direction = state->current;
            SetActorFacing(state->object, 0, state->current);
        } else {
            SetActorFacing(state->object, 1, state->current);
        }
        break;
    }
    case 1:
        break;
    case 0x100:
        if (state->timer) {
            state->timer--;
            break;
        }
        if (state->current != state->destination) {
            if (!state->alternate || (state->object->flags & 4)) {
                func_0809836C(state->object, 1, (s8)state->destination, 0);
                state->object->data->direction = state->destination;
                SetActorFacing(state->object, 0, state->destination);
            } else {
                SetActorFacing(state->object, 1, state->destination);
            }
            state->current = state->destination;
            state->timer = 6;
        } else {
            command->phase = 0x101;
        }
        break;
    case 0x101:
        state->owner->complete = 1;
        command->phase = 3;
        break;
    }
    return 0;
}
