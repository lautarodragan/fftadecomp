/* 0x080AD66C - 4,460 bytes (code and literals; the next function starts at
 * 0x080AE7D8). CoreRegion_000AD66C: a seven-state throw/landing sequence
 * driven by one Motion record. Two trails fall and land next to the
 * target, the actor jumps across, then a particle burst flies to the target.
 *
 * Shapes the pinned compiler needs (each measured):
 * - statement macros are plain blocks, not do { } while (0): the loop notes
 *   of a do-while end CSE's block, so the constant registers of the
 *   halfword-store expansions and the stored effect bytes are not reused;
 * - the trail loop indexes motion->trails[i] throughout (no trail pointer
 *   variable): strength reduction turns the call argument &trails[i] into
 *   the walking trail register and i into pointer compares;
 * - word fields of a selected trail are addressed from the same field of
 *   the first trail (TRAIL_WORD) where the original forms that address;
 * - UpdateParticles reloads x and y into the same variables for Draw (the
 *   original keeps the screen and the draw coordinates in one register).
 * - the trail direction copy reads dx and dz two do-while levels deep (a
 *   disclosed loop-depth lever on the loaded bytes' weighted refs).
 */
typedef unsigned char u8; typedef signed char s8;
typedef unsigned short u16; typedef signed short s16;
typedef unsigned int u32; typedef signed int s32;

struct Actor {
    u8 pad0[8];
    u16 x, height, z;
    u8 pad14[17];
    s8 direction;
    u8 pad32[16];
    u32 flags;
    u8 pad52[32];
};

struct Particle {
    s32 target_x, target_y, x, y, fade, active, speed;
    void *sprite;
    s16 scale_x, scale_y;
    u16 parameter;
    u8 mode, flags;
};

/* position integrates velocity; gravity 153 per frame; limit is the floor. */
struct AxisMotion { s32 velocity, position, limit; };

struct Trail {
    u8 *descriptor;
    struct AxisMotion axis;
    u8 pad16[30];
    s16 x, height, z;
    u8 pad52[36];
};

struct Motion {
    struct Actor *actor;
    struct AxisMotion vertical;
    struct AxisMotion horizontal;
    struct Particle *pool;
    u16 capacity, wait;
    u8 pad36[12];
    u8 cleared[6];
    u16 item;
    u8 pad56[6];
    s8 direction, subphase;
    u8 flags, pad65;
    u16 base_frame;
    struct Trail trails[2];
    s16 effect_x, effect_height, effect_z;
    u8 pad250[2];
    u8 effect_a, effect_b;
    u8 pad254[2];
    u16 reset_x, reset_y, reset_z;
    u8 reset_mode;
    u8 pad263[11];
    u8 descriptor0[8];
    u8 pad282[8];
    u8 descriptor1[8];
    u8 pad298[8];
    s8 dx, dz, trail_dx, trail_dz;
    s16 target_x, target_z;
    u8 pad314[2];
    u16 state;
};

/* OAM attribute 2: the tile number in the low ten bits. */
struct __attribute__((packed)) DescriptorFrame { u16 frame:10, preserved:6; };

u32 RetailCall_080d3878(void *);
void RetailCall_080e2848(void *, void *);
void RetailCall_080a9b00(struct Trail *);
void RetailCall_080a7ec4(u16);
void RetailCall_0809836c(struct Actor *, u16, s8, u16);
void RetailCall_0809a570(struct Actor *, u16, u16);
void RetailCall_080a8390(int, int, s8 *, s8 *);
u16 RetailCall_08002804(void);
int RetailCall_08142950(int, int);
void RetailCall_080e2c00(void *, s16, s16, s16, u8, u8);
void RetailCall_0809d66c(s8, s8 *, s8 *);
typedef void (*CopyCallback)(void *, const void *, u32);
typedef void (*ClearCallback)(void *, u32);
extern CopyCallback data_0836D4BC;
extern ClearCallback data_0836D4B8;
extern u8 data_08394568[8], data_08394560[8];
void RetailCall_08142250(void *, const void *, u32, CopyCallback);
void RetailCall_0814224c(void *, u32, ClearCallback);
int RetailCall_08099c34(struct Actor *);
void RetailCall_08141520(u32);
void RetailCall_0809a09c(struct Actor *);
int RetailCall_080a9e6c(struct Motion *, int);
u32 RetailCall_08099c64(struct Actor *);
u32 RetailCall_080ca7a4(u16, u8);
void *RetailCall_08022840(u32);
void RetailCall_08022854(void *);
struct Particle *RetailCall_080a97ec(struct Particle *, int, int, int, int, int);
struct Particle *RetailCall_080a96b0(struct Particle *, int, int, int, int);
void RetailCall_0801c984(s16, s16, s16, s16 *, s16 *);
void RetailCall_080018a0(void *, s32, s32, u8, int, int, int, int, int, s16, s16, u16, int);
void RetailCall_08007ad0(struct Particle *);
int RetailCall_08099c1c(struct Actor *, int, int);

#define Random() RetailCall_08002804()
#define RandomMod(n) RetailCall_08142950((s16)Random(), (n))

/* Places the shared effect at (x, height, z) and starts it. */
#define SPAWN_EFFECT(motion, owner, ex, eheight, ez, ea, eb) { \
    (motion)->effect_x = (ex); \
    (motion)->effect_height = (eheight); \
    (motion)->effect_z = (ez); \
    (motion)->effect_a = (ea); \
    (motion)->effect_b = (eb); \
    RetailCall_080e2c00((owner), (motion)->effect_x, (motion)->effect_height, \
        (motion)->effect_z, (motion)->effect_a, (motion)->effect_b); \
}

/* Animates every live particle of the pool and draws it. */
static inline void UpdateParticles(struct Motion *motion)
{
    u32 count = motion->capacity;
    struct Particle *particle = motion->pool;

    if (count != 0) {
        u32 remaining = count;

        do {
            if (particle->active == 0) {
                particle->sprite = 0;
            } else if (particle->sprite != 0) {
                int x, y, target_x, target_y;

                RetailCall_08007ad0(particle);
                x = particle->x >> 8;
                y = particle->y >> 8;
                target_x = particle->target_x >> 8;
                target_y = particle->target_y >> 8;
                if (target_x < 0 || target_y < 0 || target_x > 239 || target_y > 159) {
                    if (x < -8 || y < -8 || x > 239 || y > 159) {
                        particle->sprite = 0;
                        goto next;
                    }
                } else {
                    int dx, dy, distance;

                    dx = target_x - x;
                    if (dx < 0)
                        dx = -dx;
                    dy = target_y - y;
                    if (dy < 0)
                        dy = -dy;
                    distance = dx + dy;
                    distance = (distance << 8) >> 1;
                    if (distance <= particle->speed)
                        particle->active = 0;
                }
                {
                    int alpha;

                    x = particle->x >> 8;
                    y = particle->y >> 8;
                    alpha = particle->fade;
                    alpha = -alpha;
                    if (alpha > 255)
                        alpha -= 255;
                    RetailCall_080018a0(particle->sprite, x, y, particle->flags,
                        0, 0, particle->parameter, 2, particle->mode,
                        particle->scale_x, particle->scale_y, (u16)(alpha << 8), 1);
                }
            }
        next:
            remaining--;
            particle++;
        } while (remaining != 0);
    }
}

/* Integrates one axis; returns 0 once it has landed on its limit. */
static inline int StepAxis(struct AxisMotion *axis)
{
    s32 velocity;

    axis->position += axis->velocity;
    velocity = axis->velocity - 153;
    axis->velocity = velocity;
    if (axis->limit >= axis->position && velocity <= 0) {
        axis->position = axis->limit;
        return 0;
    }
    return 1;
}

/* The word `bytes` bytes after `base`. */
static inline s32 *WordAt(int bytes, s32 *base)
{
    return (s32 *)((u8 *)base + bytes);
}

/* A word field of trail `index`, stepped from the same field of the first trail. */
#define TRAIL_WORD(motion, field, index) \
    WordAt((index) * (int)sizeof(struct Trail), &(motion)->trails[0].field)

/* A sprite descriptor: a halfword header, then the OAM attributes. */
struct __attribute__((packed)) SpriteAttributes { u16 attr0, attr1; struct DescriptorFrame attr2; };

static inline void SetDescriptorFrame(struct Motion *motion, u8 *descriptor)
{
    struct SpriteAttributes *oam = (struct SpriteAttributes *)(descriptor + 2);

    oam->attr2.frame = 4 * motion->actor->direction + motion->base_frame;
}

/* Map tiles are 32 units wide. */
#define TILE_OF(c) ((s16)(c) >> 5)
#define TILE_CENTER(tile) (((tile) << 5) + 16)

/* Turns a direction component around. */
#define REVERSE(component) { int value_ = (component); (component) = -value_; }

/* Contact rectangle of an actor: 16 units around its tile position. */
struct Box { int z_low, z_high, x_low, x_high; };

int CoreRegion_000AD66C(struct Motion *motion, struct Actor *other, void *task, void *effect_owner)
{
    if ((motion->flags & 0x10) && (u8)RetailCall_080d3878(task)) {
        motion->reset_x = 2;
        motion->reset_y = 2;
        motion->reset_z = 2;
        motion->reset_mode = 9;
        RetailCall_080e2848(task, &motion->reset_x);
        motion->flags &= ~0x10;
    }

    if (motion->flags & 8) {
        int moving = 0;
        int i;

        for (i = 0; i < 2; i++) {
            s32 previous;

            if (motion->trails[i].descriptor == 0)
                continue;
            previous = motion->trails[i].axis.position;
            RetailCall_080a9b00(&motion->trails[i]);
            if (StepAxis(&motion->trails[i].axis)) {
                moving = 1;
            } else if (previous != motion->trails[i].axis.position) {
                s8 front, back;
                int lift;

                RetailCall_080a7ec4(motion->item);
                RetailCall_0809836c(other, 5, other->direction, 0);
                RetailCall_0809a570(other, 0, 0x8000);
                RetailCall_080a8390(motion->actor->direction, other->direction,
                    &front, &back);
                if (front)
                    RetailCall_0809a570(other, 0, 0x200);
                if (back)
                    RetailCall_0809a570(other, 0, 0x400);
                motion->trails[i].descriptor = 0;
                motion->flags |= 0x10;
                motion->effect_x = other->x + RandomMod(9) - 4;
                lift = RandomMod(9) + 8;
                motion->effect_height = lift + other->height;
                motion->effect_z = other->z + RandomMod(9) - 4;
                motion->effect_a = 1;
                motion->effect_b = 0;
                RetailCall_080e2c00(effect_owner, motion->effect_x, motion->effect_height,
                    motion->effect_z, motion->effect_a, motion->effect_b);
            }
            if (motion->trails[i].axis.velocity > 0) {
                /* i is 0 or 1: the case 2 and default arms are never taken. */
                switch (i) {
                case 0: motion->trails[i].height++; break;
                case 1: motion->trails[i].x++; break;
                case 2: motion->trails[i].z++; break;
                default: motion->trails[i].height--; break;
                }
            }
            {
                int dx = motion->trail_dx;
                motion->trails[i].x = (motion->trails[i].axis.position >> 8) * dx + other->x;
            }
            {
                int dz = motion->trail_dz;
                motion->trails[i].z = (motion->trails[i].axis.position >> 8) * dz + other->z;
            }
        }
        if (moving == 0)
            motion->flags &= ~0xC;
    }

    switch (motion->state) {
    case 0: {
        int height;

        motion->flags |= 2;
        motion->actor->flags &= ~1;
        RetailCall_0809d66c(motion->direction, &motion->dx, &motion->dz);
        motion->actor->x = TILE_CENTER(TILE_OF(other->x) - motion->dx);
        motion->actor->z = TILE_CENTER(TILE_OF(other->z) - motion->dz);
        motion->target_x = TILE_CENTER(TILE_OF(other->x) - 4 * motion->dx);
        motion->target_z = TILE_CENTER(TILE_OF(other->z) - 4 * motion->dz);
        REVERSE(motion->dx);
        REVERSE(motion->dz);
        motion->vertical.limit = (s16)other->height << 8;
        height = ((s16)other->height - 48) << 8;
        motion->vertical.position = height;
        motion->vertical.velocity = 0x800;
        motion->actor->height = height >> 8;
        RetailCall_0809836c(motion->actor, 7, motion->direction, motion->item);
        {
            CopyCallback *copy = &data_0836D4BC;

            RetailCall_08142250(motion->descriptor0, data_08394568, 8, *copy);
            RetailCall_08142250(motion->descriptor1, data_08394568, 8, *copy);
        }
        {
            ClearCallback *clear = &data_0836D4B8;

            RetailCall_0814224c(motion->trails, sizeof(motion->trails), *clear);
        }
        motion->trails[0].descriptor = motion->descriptor0;
        SetDescriptorFrame(motion, motion->descriptor0);
        motion->subphase = 0;
        motion->state = 1;
        break;
    }

    case 1: {
        int pending = RetailCall_08099c34(motion->actor);

        if (pending == 0 && motion->subphase != 2) {
            s32 *distance;
            int d;

            RetailCall_08141520(127);
            motion->flags |= 0xC;
            motion->trails[motion->subphase].x = motion->actor->x;
            motion->trails[motion->subphase].height = motion->actor->height + 24;
            motion->trails[motion->subphase].z = motion->actor->z;
            motion->trails[motion->subphase].axis.limit = pending;
            if (motion->subphase == 0) {
                u16 random = Random();
                s32 *velocity = TRAIL_WORD(motion, axis.velocity, motion->subphase);

                *velocity = ((s16)RetailCall_08142950((s16)random, 7) << 8) + 0x600;
            } else {
                motion->trails[1].descriptor = motion->descriptor1;
                SetDescriptorFrame(motion, motion->descriptor1);
                motion->trails[1].axis.velocity = -0x800;
                SPAWN_EFFECT(motion, effect_owner, motion->actor->x, motion->actor->height,
                    motion->actor->z, 2, 3);
            }
            if (motion->dx) {
                distance = TRAIL_WORD(motion, axis.position, motion->subphase);
                d = (s16)other->x - (s16)motion->actor->x;
            } else {
                distance = TRAIL_WORD(motion, axis.position, motion->subphase);
                d = (s16)other->z - (s16)motion->actor->z;
            }
            if (d < 0)
                d = -d;
            *distance = d << 8;
            {
                s8 dx, dz;

                /*
                 * The direction is remembered for the trail.  Each read sits
                 * two do-while levels deep (a disclosed allocation lever):
                 * flow counts the loaded byte's refs at loop depth 3, so
                 * local allocation gives it r0 ahead of the store address,
                 * and the matching weight on both reads keeps &dx and &dz in
                 * the original's global registers (r3, r2).
                 */
                do { do { dx = motion->dx; } while (0); } while (0);
                motion->trail_dx = dx;
                do { do { dz = motion->dz; } while (0); } while (0);
                motion->trail_dz = dz;
            }
            if (motion->subphase == 0) {
                int separation;

                motion->subphase = 2;
                REVERSE(motion->dx);
                REVERSE(motion->dz);
                motion->target_x = TILE_CENTER(TILE_OF(other->x) + motion->dx * 2);
                motion->target_z = TILE_CENTER(TILE_OF(other->z) + motion->dz * 2);
                motion->horizontal.limit = 0;
                if (motion->dx) {
                    separation = (s16)motion->actor->x;
                    separation -= motion->target_x;
                } else {
                    separation = (s16)motion->actor->z;
                    separation -= motion->target_z;
                }
                if (separation < 0)
                    separation = -separation;
                separation <<= 8;
                motion->horizontal.position = separation;
                motion->horizontal.velocity = -0x200;
                motion->actor->flags |= 1;
                RetailCall_0809a09c(motion->actor);
                RetailCall_0809836c(motion->actor, 7, motion->direction, 0);
                SPAWN_EFFECT(motion, effect_owner, motion->actor->x, motion->actor->height,
                    motion->actor->z, 3, 3);
            }
        }

        if (motion->subphase == 2) {
            struct Box mine, theirs;

            mine.x_low = (s16)motion->actor->x - 16;
            mine.z_low = (s16)motion->actor->z - 16;
            mine.x_high = (s16)motion->actor->x + 16;
            mine.z_high = (s16)motion->actor->z + 16;
            theirs.x_low = (s16)other->x - 16;
            theirs.z_low = (s16)other->z - 16;
            theirs.x_high = (s16)other->x + 16;
            theirs.z_high = (s16)other->z + 16;
            if (mine.x_low < theirs.x_high && mine.x_high > theirs.x_low
                && mine.z_low < theirs.z_high && mine.z_high > theirs.z_low) {
                s8 front, back;
                s8 direction;
                int lift;

                RetailCall_08141520(123);
                motion->effect_x = other->x - motion->dx * 16;
                lift = RandomMod(9) + 8;
                motion->effect_height = lift + other->height;
                motion->effect_z = other->z - motion->dz * 16;
                motion->effect_a = 1;
                motion->effect_b = 0;
                RetailCall_080e2c00(effect_owner, motion->effect_x, motion->effect_height,
                    motion->effect_z, motion->effect_a, motion->effect_b);
                motion->flags |= 0x10;
                RetailCall_0809836c(other, 5, other->direction, 0);
                RetailCall_0809a570(other, 0, 0x8000);
                RetailCall_080a8390(motion->actor->direction, other->direction, &front, &back);
                if (front)
                    RetailCall_0809a570(other, 0, 0x200);
                if (back)
                    RetailCall_0809a570(other, 0, 0x400);
                motion->horizontal.velocity = -motion->horizontal.velocity;
                motion->horizontal.position = 0;
                motion->target_x = motion->actor->x;
                motion->target_z = motion->actor->z;
                motion->subphase = 1;
                direction = motion->direction;
                direction += 2;
                if (direction > 3)
                    direction -= 4;
                motion->direction = direction;
                RetailCall_0809836c(motion->actor, 7, motion->direction, motion->item);
                motion->actor->flags &= ~1;
            }
        }

        StepAxis(&motion->vertical);
        motion->actor->height = motion->vertical.position >> 8;
        switch (motion->subphase) {
        case 0:
            RetailCall_080a9e6c(motion, 6);
            break;
        case 2:
            StepAxis(&motion->horizontal);
            motion->actor->x = motion->target_x - (motion->horizontal.position >> 8) * motion->dx;
            motion->actor->z = motion->target_z - (motion->horizontal.position >> 8) * motion->dz;
            break;
        default:
            StepAxis(&motion->horizontal);
            if (motion->horizontal.velocity >= 0) {
                motion->actor->x = motion->target_x + (motion->horizontal.position >> 8) * motion->dx;
                motion->actor->z = motion->target_z + (motion->horizontal.position >> 8) * motion->dz;
            }
            break;
        }
        if (motion->subphase == 1 && RetailCall_08099c64(motion->actor)
            && motion->horizontal.velocity < 0) {
            if (RetailCall_080ca7a4(motion->item, 3) == 13) {
                RetailCall_0809836c(motion->actor, 3, motion->direction, 0);
                motion->vertical.limit = ((s16)other->height - 48) << 8;
                motion->vertical.position = (s16)other->height << 8;
                motion->vertical.velocity = 0;
                motion->actor->height = motion->vertical.position >> 8;
                motion->state = 2;
            } else {
                motion->pool = RetailCall_08022840(0xA00);
                RetailCall_0814224c(motion->pool, 0xA00, data_0836D4B8);
                motion->capacity = 64;
                motion->flags &= ~6;
                RetailCall_0814224c(motion->cleared, sizeof(motion->cleared), data_0836D4B8);
                RetailCall_0809836c(motion->actor, 7, motion->direction, motion->item);
                motion->state = 5;
            }
        }
        break;
    }

    case 5: {
        int pending = RetailCall_08099c34(motion->actor);

        if (pending == 0) {
            RetailCall_0809a570(motion->actor, 0, 0x100);
            RetailCall_08141520(158);
            motion->subphase = pending;
            motion->state = 4;
        }
        break;
    }

    case 4: {
        s16 source_x, source_y;
        s16 target_x, target_y;
        int occupied, i;
        struct Particle *particle;

        if (motion->subphase <= 23) {
            struct Particle *created = RetailCall_080a97ec(motion->pool, motion->capacity,
                (s16)motion->actor->x - (motion->dx << 5), (s16)motion->actor->height + 24,
                (s16)motion->actor->z - (motion->dz << 5), 0);
            created->scale_x = 128;
            created->scale_y = 256;
            motion->subphase++;
        }
        RetailCall_0801c984(motion->actor->x - (motion->dx << 5), motion->actor->height + 24,
            motion->actor->z - (motion->dz << 5), &source_x, &source_y);
        {
            int scale_x = (s16)(RandomMod(257) + 128);
            RetailCall_080018a0(data_08394560, source_x, source_y, 0, 0, 0, 0, 2, 0,
                scale_x, (s16)(RandomMod(257) + 128), 0, 1);
        }
        UpdateParticles(motion);
        occupied = 0;
        particle = motion->pool;
        for (i = 0; i < motion->capacity; i++, particle++) {
            if (particle->sprite) {
                occupied = 1;
                break;
            }
        }
        if (occupied == 0) {
            if ((s16)motion->wait <= 15) {
                motion->wait++;
            } else {
                RetailCall_0801c984(other->x, other->height, other->z, &target_x, &target_y);
                target_y -= 8;
                particle = RetailCall_080a96b0(motion->pool, motion->capacity,
                    (s16)motion->actor->x - (motion->dx << 5), (s16)motion->actor->height + 24,
                    (s16)motion->actor->z - (motion->dz << 5));
                particle->scale_x = 128;
                particle->scale_y = 256;
                particle->speed = 0x600;
                particle->target_x = target_x << 8;
                particle->target_y = target_y << 8;
                RetailCall_08141520(224);
                RetailCall_0809a570(motion->actor, 0x100, 0);
                motion->actor->x += motion->dx * 24;
                motion->actor->z += motion->dz * 24;
                SPAWN_EFFECT(motion, effect_owner, motion->actor->x, motion->actor->height,
                    motion->actor->z, 2, 3);
                motion->wait = 0;
                motion->subphase = 0;
                motion->state = 6;
            }
        }
        break;
    }

    case 6: {
        int occupied = 0, i;
        s16 aim_x, aim_y;
        struct Particle *particle;

        RetailCall_0801c984(other->x, other->height, other->z, &aim_x, &aim_y);
        aim_y -= 8;
        particle = motion->pool;
        for (i = 0; i < motion->capacity; i++, particle++) {
            if (particle->sprite) {
                int x = particle->x >> 8;
                int y = particle->y >> 8;
                int dx, dy;

                occupied = 1;
                dx = x - aim_x;
                if (dx < 0)
                    dx = -dx;
                dy = y - aim_y;
                if (dy < 0)
                    dy = -dy;
                if (dx + dy <= 15) {
                    SPAWN_EFFECT(motion, effect_owner, other->x + RandomMod(17),
                        other->height + RandomMod(17) + 16, other->z + RandomMod(17), 1, 1);
                    particle->sprite = 0;
                    motion->flags |= 0x10;
                    RetailCall_0809836c(other, 5, other->direction, 0);
                    RetailCall_0809a570(other, 0, 0x8000);
                }
            }
        }
        UpdateParticles(motion);
        if (occupied == 0 && RetailCall_08099c64(motion->actor)) {
            RetailCall_08022854(motion->pool);
            motion->pool = 0;
            RetailCall_0809836c(motion->actor, 3, motion->direction, 0);
            motion->vertical.limit = ((s16)other->height - 48) << 8;
            motion->vertical.position = (s16)other->height << 8;
            motion->vertical.velocity = 0;
            motion->actor->height = motion->vertical.position >> 8;
            motion->flags |= 2;
            motion->state = 2;
        }
        break;
    }

    case 2: {
        int falling;

        if (motion->dx)
            motion->actor->x += motion->dx * 4;
        if (motion->dz)
            motion->actor->z += motion->dz * 4;
        falling = StepAxis(&motion->vertical);
        motion->actor->height = motion->vertical.position >> 8;
        if (falling == 0) {
            int busy;

            motion->actor->flags |= 1;
            motion->flags &= ~2;
            busy = motion->flags & 0xC;
            if (busy == 0) {
                motion->vertical.limit = RetailCall_08099c1c(other,
                    (s8)((other->x << 19) >> 24), (s8)((other->z << 19) >> 24)) << 12;
                motion->vertical.position = (s16)other->height << 8;
                motion->vertical.velocity = 0;
                motion->state = 3;
            }
        }
        break;
    }

    case 3: {
        int falling = StepAxis(&motion->vertical);

        other->height = motion->vertical.position >> 8;
        if (falling == 0) {
            RetailCall_08141520(137);
            RetailCall_0809836c(other, 5, other->direction, 0);
            SPAWN_EFFECT(motion, effect_owner, other->x, other->height, other->z, 2, 0);
            motion->flags = 0;
            return 0;
        }
        break;
    }
    }
    return 1;
}
