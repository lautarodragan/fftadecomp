#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/0809D464.c; SHA256 ae639140822b08ad3072ecd505f5edc772fe2a5e0d3346e0af7be736ca6ca8e3; original notices retained. Local adaptation: hex dump removed from a comment. */

/* Complete [0x0809D464, 0x0809D58A): 294 bytes, 141 instructions.
 *
 * The ROM keeps the state pointer twice: sl, set at 0x0809D470 and read only
 * by the length store at 0x0809D53C, and r4, copied from it at 0x0809D478,
 * which serves every other access and becomes the route cursor at
 * 0x0809D542.  `point` starting out as `state`, with the length stored after
 * `point = route`, is the only source found that keeps the second copy:
 * without it sl is not saved (0x0809D466, 0x0809D582), the frame is 32
 * bytes, not 36, and the copies at 0x0809D478 and 0x0809D53C go.
 * func_0809D128 (src/0809D128.c) inlines this text with the same two
 * copies.
 */

typedef struct {
    s8 x;
    s8 z;
    u8 height;
    u8 unknown_03;
} RoutePoint;

typedef struct {
    u8 unknown_00[0xFC];
    u8 movement_type;
    u8 movement_mode;
    s8 destination_x;
    s8 destination_z;
} ObjectData;

typedef struct {
    ObjectData *data;
    u8 unknown_04[0x18];
    u8 flags;
    u8 unknown_1D[2];
    u8 direction;
    u8 unknown_20[0x60];
    void *owner;
} SceneObject;

typedef struct {
    u16 counter;
    u16 phase;
} Status;

typedef struct {
    SceneObject *object;
    RoutePoint *route;
    u8 unknown_08[0x10];
    u16 length;
    u16 index;
    u16 current;
    u16 initial;
    u16 phase_b;
    u16 phase_c;
    u16 phase_d;
    u8 state;
    s8 direction;
    u8 mode;
    u8 flags;
    u8 unknown_2A[0xB2];
    Status status;
} MovementState;

typedef struct {
    u8 unknown_00[0x26];
    u8 value;
} ByteState;

u32 func_0809A53C(SceneObject *object);
void func_0809836C(SceneObject *object, u16 action, s8 value, u16 option);
void func_0809A570(void *object, u32 clear, u32 set);
s32 func_0809B014(SceneObject *object, RoutePoint *route, s32 count,
                  s8 destination_x, s8 destination_z);
s32 SplitLongPathSteps(RoutePoint *route, s32 count);
SceneObject *func_08099644(void *owner, s8 x, s8 z);

/* An inlined copy of func_0809D620 (src/0809D620.c). */
static inline void inlined_0809D620(Rec5 *rec, u16 a, u16 b, u16 c, u16 d) {
    rec->f2 = a;
    rec->f3 = b;
    rec->f4 = c;
    rec->f5 = d;
    rec->f1 = a;
}

/* An inlined copy of func_0809D638 (src/0809D638.c). */
static inline void inlined_0809D638(ByteState *state, u8 value)
{
    state->value = value;
}

void func_0809D464(MovementState *state, SceneObject *object,
                   RoutePoint *route, s32 count)
{
    RoutePoint *point = (RoutePoint *)state;
    s32 found;
    s32 length;
    s32 last;
    s32 index;

    state->object = object;
    state->route = route;
    state->length = count;
    state->status.counter = 0;
    state->index = 0;
    inlined_0809D620((Rec5 *)state, 2, 3, 4, 2);
    inlined_0809D638((ByteState *)state, 0);
    state->object->flags |= 4;
    state->mode = func_0809A53C(state->object);
    if (state->mode != 0)
        state->mode--;
    state->direction = state->object->direction;
    func_0809836C(state->object, 11, state->direction, 0);
    func_0809A570(state->object, 0, 2);
    state->flags &= ~2;
    if (object->data->movement_type != 2)
        found = 0;
    else if (object->data->movement_mode == 5)
        found = 0;
    else {
        s8 x = object->data->destination_x;
        s8 z = object->data->destination_z;

        found = func_0809B014(object, route, count, x, z);
    }
    if (found) {
        state->status.counter = 1;
        length = SplitLongPathSteps(route, count);
        point = route;
        state->length = length;
        last = count - 1;
        point++;
        for (index = 1; index < last; index++, point++) {
            if (func_08099644(object->owner, point->x, point->z))
                point->height++;
        }
        state->flags |= 2;
    }
}
