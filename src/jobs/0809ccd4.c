#include "ffta/types.h"

typedef struct Unit {
    u8 unknown_000[252];
    u8 field_252, field_253;
} Unit;
typedef struct Actor {
    Unit *unit;
    u32 unknown_004;
    u16 x, height, y;
    u8 unknown_014[17];
    s8 direction;
} Actor;
typedef struct Motion {
    Actor *actor;
    s16 target_x, target_y, effect;
    s8 step_x, step_y;
    u8 flags;
    s8 countdown;
    u16 unknown_014;
    s32 target_height, current_height, velocity;
    u16 phase, depth;
    /* Capacity belongs to the producer. The native consumer adds no guard. */
    u16 saved_phase[0];
} Motion;

extern u8 RetailCall_080cd92c(Unit *);
extern u8 RetailCall_080cdadc(Unit *);
extern s32 RetailCall_08099c1c(Actor *, s32, s32);
extern void RetailCall_0809836c(Actor *, u32, s32, u32);
extern void RetailCall_0809a570(Actor *, u32, u32);
extern void RetailCall_080a92e4(s32, s32, s32, s32, u32);
extern void PlaySoundOnOwnPlayer(u32);
extern u32 RetailCall_08099c64(Actor *);

/* Enter a phase; queue it as a continuation of the one entered after it. */
#define ENTER_PHASE(value) (phase = (value), motion->phase = phase)
#define QUEUE_PHASE() (motion->saved_phase[motion->depth++] = phase)

static inline void PopPhase(Motion *motion)
{
    motion->phase = motion->saved_phase[--motion->depth];
}

#define CELL_COMPONENT(value) ((s32)((u32)(value) << 19) >> 24)

/* Move one coordinate by its step; stop on the target once it is reached or passed. */
static inline s32 StepToward(s16 target, u16 *position, const s8 *step)
{
    u16 old = *position;
    s32 next = *step;
    s32 goal;
    s32 moving;
    s32 previous;
    s16 before;
    s16 after;

    next += old;
    *position = next;
    goal = target;
    previous = (s16)old;
    before = goal - previous;
    after = goal - next;
    if ((before <= 0 && after >= 0) || (before >= 0 && after <= 0)) {
        *position = target;
        moving = 0;
    } else {
        moving = 1;
    }
    return moving;
}

s32 CoreFrontier_0009CCD4(Motion *motion)
{
    motion->flags &= 254;
    switch (motion->phase) {
    case 0:
        motion->flags |= 1;
        motion->phase = 1;
        /* Native state zero executes state one in this same invocation. */
    case 1: {
        Actor *actor;
        s32 x_pending, y_pending;
        x_pending = StepToward(motion->target_x, &motion->actor->x, &motion->step_x);
        y_pending = StepToward(motion->target_y, &motion->actor->y, &motion->step_y);
        if (x_pending || y_pending)
            break;
        {
            Unit *unit = motion->actor->unit;
            if ((unit->field_252 == 2 || unit->field_253 == 4)
                && !(u8)RetailCall_080cd92c(unit)
                && !(u8)RetailCall_080cdadc(motion->actor->unit)) {
                s32 height;
                {
                    Actor *cell_actor = motion->actor;
                    s32 cell_x;
                    s32 cell_y;
                    cell_x = CELL_COMPONENT(cell_actor->x);
                    /* Finalize X before consuming the retained actor for Y. */
                    cell_y = CELL_COMPONENT(cell_actor->y);
                    height = RetailCall_08099c1c(cell_actor,
                        cell_x, cell_y) * 16;
                }
                actor = motion->actor;
                if (height == (s16)actor->height) {
                    u32 phase;

                    RetailCall_0809836c(actor, 4, actor->direction, 0);
                    ENTER_PHASE(11);
                    QUEUE_PHASE();
                    ENTER_PHASE(8);
                    motion->countdown = 16;
                    QUEUE_PHASE();
                    motion->phase = 7;
                } else {
                    s32 distance;
                    motion->target_height = height + (((s16)actor->height - height) >> 1);
                    distance = motion->target_height - (s16)actor->height;
                    if (distance < 0)
                        distance = -distance;
                    motion->current_height = distance;
                    if (actor->unit->field_252 == 2)
                        RetailCall_0809836c(actor, 2, actor->direction, 0);
                    else
                        RetailCall_0809836c(actor, 1, actor->direction, 0);
                    RetailCall_0809a570(motion->actor, 256, 2);
                    motion->phase = 3;
                }
            } else {
                {
                    Actor *cell_actor = motion->actor;
                    s32 cell_x;
                    s32 cell_y;
                    cell_x = CELL_COMPONENT(cell_actor->x);
                    /* Finalize X before consuming the retained actor for Y. */
                    cell_y = CELL_COMPONENT(cell_actor->y);
                    motion->target_height = RetailCall_08099c1c(cell_actor,
                        cell_x, cell_y) << 12;
                }
                motion->current_height = (s16)motion->actor->height * 256;
                motion->velocity = 0;
                motion->phase = 2;
            }
        }
        break;
    }
    case 2: {
        s32 current = motion->current_height + motion->velocity;
        s32 velocity, target, pending;
        u32 phase;
        motion->current_height = current;
        velocity = motion->velocity - 153;
        motion->velocity = velocity;
        target = motion->target_height;
        if (target >= current && velocity <= 0) {
            motion->current_height = target;
            pending = 0;
        } else {
            pending = 1;
        }
        motion->actor->height = motion->current_height >> 8;
        if (pending)
            break;
        ENTER_PHASE(11);
        if (motion->effect != 0) {
            Actor *actor;
            u32 disabled;
            {
                Actor *animation_actor = motion->actor;
                RetailCall_0809836c(animation_actor, 5, animation_actor->direction, 0);
            }
            disabled = (u8)(motion->flags & 2);
            if (!disabled) {
                s32 effect = motion->effect;
                actor = motion->actor;
                RetailCall_080a92e4(effect, (s16)actor->x,
                    (s16)(actor->height + 48), (s16)actor->y, disabled);
            }
            PlaySoundOnOwnPlayer(137);
            motion->saved_phase[motion->depth++] = motion->phase;
            motion->phase = 9;
        } else {
            QUEUE_PHASE();
            ENTER_PHASE(7);
            motion->countdown = 16;
            QUEUE_PHASE();
            ENTER_PHASE(7);
        }
        break;
    }
    case 3: {
        Actor *actor = motion->actor;
        s32 distance = motion->target_height - (s16)actor->height;
        s32 step;

        if (distance < 0)
            distance = -distance;
        distance = motion->current_height - distance;
        step = distance / 6;
        if (step <= 0)
            step = 1;
        actor->height -= step;
        {
            Actor *actor_after = motion->actor;
            /* The updated root is a new value after the observed height store. */
            if (motion->target_height < (s16)actor_after->height)
                break;
            actor_after->height = motion->target_height;
        }
        {
            Actor *cell_actor = motion->actor;
            s32 cell_x;
            s32 cell_y;
            cell_x = CELL_COMPONENT(cell_actor->x);
            cell_y = CELL_COMPONENT(cell_actor->y);
            motion->target_height = RetailCall_08099c1c(cell_actor,
                cell_x, cell_y) * 16;
        }
        motion->phase = 4;
        break;
    }
    case 4: {
        Actor *actor = motion->actor;
        s32 distance = motion->target_height - (s16)actor->height;
        s32 step;
        u32 saved_six;
        if (distance < 0)
            distance = -distance;
        saved_six = 6;
        step = distance / 6;
        if (!step)
            step = 1;
        actor->height -= step;
        {
            Actor *actor_after = motion->actor;
            /* The updated root is a new value after the observed height store. */
            if (motion->target_height < (s16)actor_after->height)
                break;
            actor_after->height = motion->target_height;
        }
        RetailCall_0809a570(motion->actor, 2, 0);
        {
            u32 phase;

            ENTER_PHASE(11);
            motion->countdown = 3;
            QUEUE_PHASE();
        }
        {
            u32 phase;

            ENTER_PHASE(8);
            QUEUE_PHASE();
        }
        {
            u32 phase;

            ENTER_PHASE(10);
            QUEUE_PHASE();
            motion->phase = phase;
            QUEUE_PHASE();
            motion->phase = phase;
            QUEUE_PHASE();
        }
        motion->phase = saved_six;
        motion->saved_phase[motion->depth++] = saved_six;
        {
            u32 phase;

            ENTER_PHASE(7);
            QUEUE_PHASE();
        }
        {
            u32 phase;

            ENTER_PHASE(5);
            QUEUE_PHASE();
        }
        motion->phase = 9;
        break;
    }
    case 10:
        PopPhase(motion);
        break;
    case 7:
        if (motion->countdown <= 0)
            PopPhase(motion);
        else
            motion->countdown--;
        break;
    case 8:
        RetailCall_0809836c(motion->actor, 0, motion->actor->direction, 0);
        PopPhase(motion);
        break;
    case 5:
        RetailCall_0809836c(motion->actor, 3, motion->actor->direction, 0);
        PopPhase(motion);
        break;
    case 6:
        RetailCall_0809836c(motion->actor, 4, motion->actor->direction, 0);
        PopPhase(motion);
        break;
    case 9:
        if (!RetailCall_08099c64(motion->actor))
            break;
        PopPhase(motion);
        break;
    case 11:
        return 0;
    }
    return 1;
}



/* Standard signed-division runtime, bound to the original Thumb callee. */
