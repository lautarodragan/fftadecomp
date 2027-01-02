/* CoreRegion_000AF230: one step of a hit effect driven by a particle pool,
 * [0x080AF230, 0x080AFF70), 3,392 bytes.  Plain C: no inline asm, no
 * register variables.
 *
 * The record is the effect state of the neighbouring 0x080AFF70
 * (src/engine/080aff70.c): actor, vertical motion at +4, the particle pool
 * at +28 (64 entries of 40 bytes), the countdown at +34, the effect
 * position/flags at +244..253, the feedback transition at +256 and the
 * state at +316.  Each call first advances and draws the live particles,
 * tests them against the target (a hit emits an effect and animates the
 * target) and publishes the feedback transition; then states 0..7 place the
 * actor, drop it onto the target, spawn the particle pair and the two
 * sparkles, retarget the pool, free it and rise back.  Returns 0 when the
 * effect is over.
 *
 * Reconstructed by lane 56 (plain-C starting point from the pinned
 * transliteration of lane 13) and lane 59.  Shape choices the output depends
 * on (undone/index.json history, .agents/skills/ffta-decomp/references/
 * patterns.md, lane 59):
 * - State 1 keeps PendingCode's result in `code` and reuses it for the
 *   effect height's random term, and passes the just-stored effect_a/effect_b
 *   to Emit: cse1 keeps the reads and cse2 folds effect_b to a fresh 0 with no
 *   known-zero register left (frame 120 as in the original).
 * - State 3 increments the countdown with a plain u16 member store: its
 *   and/ior mask is the zero that the first DrawScaledSprite's arguments reuse, left
 *   without a register and rematerialized by reload.
 * - In the spawn loop each arm of the world x test is two statements (one
 *   insn per arm would let jump.c set the else value first), the z else arm
 *   adds into `sum` (expand_binop puts a target operand first), the counter
 *   is an s16 `i` and the step deltas use the hoisted sign extension of
 *   `step`.  The final heights subtract `(s32)(s16)(step - 32)`, which stops
 *   fold from reassociating them.
 * - Phase flags and the cooldown are plain record operations (gcse's
 *   address pseudos get the original's registers and spill slots); the
 *   pool's hit scan keeps the particle position in s16 locals; state 5
 *   clears its three halfwords through a pointer with the stored zero in a
 *   local set between the two addresses.
 *
 * AdmitParticle takes its coordinates as s32 (the original caller passes
 * them unextended; src/unknown/080a96b0.c declares them the same way).
 * Callee and data bindings are in asm/interfaces/080af230.s.
 */
typedef unsigned char u8;typedef signed char s8;
typedef unsigned short u16;typedef signed short s16;
typedef unsigned int u32;typedef signed int s32;
struct Actor {u8 pad0[8];s16 x,height,z;u8 pad14[17];s8 direction;u8 pad32[16];u32 flags;u8 pad52[32];void *primary;};
struct Particle {s32 target_x,target_y,x,y,angle,remaining,threshold;void *sprite;u16 scale_x,scale_y,attribute;u8 mode,flags;};
struct Vertical {s32 velocity,current,target;};
struct Action {
    struct Actor *actor;s32 velocity,height,target;u8 pad16[12];struct Particle *pool;u16 capacity,countdown;
    u8 pad36[12];u16 cleared[3];u16 item;u8 pad56[2];u16 hit_sound;u8 pad60[2];s8 direction,cooldown;u8 flags,pad65[179];
    s16 effect_x,effect_height,effect_z;u8 pad250[2],effect_a,effect_b,pad254[2];
    u16 feedback_x,feedback_y,feedback_z;u8 feedback_mode,pad263[43];s8 dx,dz;u8 pad308[2];s16 target_x,target_z;u8 pad314[2];u16 state;
};
extern void StepHoming(struct Particle*);
extern u32 NextRandom(void);
extern s32 __modsi3(s32,s32);
extern void DrawScaledSprite(const void*,s32,s32,u8,u8,u8,u32,u8,u32,s16,s16,u16,u8);
extern const u8 data_08394560[];
extern void WorldToScreen(s16,s16,s16,s16*,s16*);
extern void Emit(void*,s16,s16,s16,u8,u8);
extern void PlaySoundOnOwnPlayer(u16);
extern const s8 data_08394579[];
extern void Animate(struct Actor*,u16,s8,u16);
extern void ChangeFlags(struct Actor*,u32,u32);
extern u8 PollTask(void*);
extern void PublishCoordinates(void*,void*);
extern void DirectionStep(s8,s8*,s8*);
extern void *Allocate(u32);
extern void Free(void*);
extern void Clear(void*,u32,void*);
extern u8 MoveActor(void*,s32);
extern s32 PendingCode(struct Actor*);
extern u32 PollHandles(struct Actor*);
extern struct Particle *AdmitParticle(struct Particle*,s32,s32,s32,s32);
extern s32 CellPolicy(struct Actor*,s8,s8);
extern void CompareDirections(s8,s8,s8*,s8*);
extern void ItemReaction(u16);
extern void ClearSecondaryHandles(struct Actor*);
#define RANDOM_MOD(n) __modsi3((s16)NextRandom(),(n))
#define CLEAR_CALLBACK (*(void**)0x0836D4B8)
int CoreRegion_000AF230(struct Action *action,struct Actor *other,void *task,void *sink)
{
    int pending=0;
    if(action->pool!=0) {
        u16 capacity=action->capacity;
        struct Particle *particle=action->pool;
        if(pending<capacity) {
            int remaining=capacity;
            do {
            if(particle->remaining==0)particle->sprite=0;
            else if(particle->sprite!=0) {
                int x,y,target_x,target_y,dx,dy;
                int alpha;
                StepHoming(particle);
                x=particle->x>>8;y=particle->y>>8;
                target_x=particle->target_x>>8;target_y=particle->target_y>>8;
                if(target_x<0 || target_y<0 || target_x>239 || target_y>159) {
                    if(x< -8 || y< -8 || x>239 || y>159){particle->sprite=0;goto next_particle;}
                } else {
                    dx=target_x-x;if(dx<0)dx=-dx;
                    dy=target_y-y;if(dy<0)dy=-dy;
                    {
                        int distance=dx+dy;
                        int shifted;
                        shifted=distance<<8;
                        distance=shifted>>1;
                        if(distance<=particle->threshold)particle->remaining=0;
                    }
                }
                {
                    x=particle->x>>8;y=particle->y>>8;
                    alpha=particle->angle;alpha=-alpha;if(alpha>255)alpha-=255;
                    DrawScaledSprite(particle->sprite,x,y,particle->flags,0,0,particle->attribute,2,particle->mode,(s16)particle->scale_x,(s16)particle->scale_y,((u32)alpha<<24)>>16,1);
                }
            }
        next_particle:
            remaining--;particle++;
        }while(remaining!=0);
        }
        if(action->cooldown>0){action->cooldown--;pending=1;}
        else {
            s16 projected_x,projected_y;
            int index;
            u16 initial_capacity;
            struct Particle *scan_particle;
            goto scan_particles;
        hit_particle:
            action->effect_x=other->x+RANDOM_MOD(17);
            action->effect_height=other->height+RANDOM_MOD(17)+16;
            action->effect_z=other->z+RANDOM_MOD(17);
            action->effect_a=(u8)pending;action->effect_b=(u8)pending;
            Emit(sink,action->effect_x,action->effect_height,action->effect_z,action->effect_a,pending);
            action->cooldown=8;PlaySoundOnOwnPlayer(action->hit_sound);action->flags|=16;
            Animate(other,5,other->direction,0);ChangeFlags(other,0,32768);
            goto pool_done;
        scan_particles:
            WorldToScreen(other->x,other->height,other->z,&projected_x,&projected_y);
            projected_y-=8;
            scan_particle=action->pool;
            index=0;
            initial_capacity=action->capacity;
            if(index<initial_capacity)do {
                if(scan_particle->sprite) {
                    s16 px,py;
                    int dx,dy;
                    px=scan_particle->x>>8;
                    py=scan_particle->y>>8;
                    pending=1;
                    dx=px-projected_x;if(dx<0)dx=-dx;
                    dy=py-projected_y;if(dy<0)dy=-dy;
                    if(dx+dy<=15) goto hit_particle;
                }
                {
                    u32 shifted_index=(u32)index<<16;
                    u32 increment=0x10000;
                    shifted_index+=increment;
                    scan_particle++;
                    index=shifted_index>>16;
                }
            }while((s16)index<action->capacity);
        }
    }
  pool_done:
    if((action->flags&16) && PollTask(task)) {
        action->feedback_x=2;action->feedback_y=2;action->feedback_z=2;action->feedback_mode=6;
        PublishCoordinates(task,&action->feedback_x);
        action->flags&=~16;
    }
    switch(action->state) {
    case 0: {
        int height;
        u32 direction_low;
        s8 *direction_saved;
        action->pool=Allocate(2560);Clear(action->pool,2560,CLEAR_CALLBACK);action->capacity=64;
        action->flags|=2;
        action->actor->flags&=~1;
        direction_low=62;
        direction_low+=(u32)action;
        direction_saved=(s8 *)direction_low;
        DirectionStep(*(s8 *)direction_low,&action->dx,&action->dz);
        action->actor->x=((((s16)other->x>>5)-action->dx*4)<<5)+16;
        action->actor->z=((((s16)other->z>>5)-action->dz*4)<<5)+16;
        action->target_x=((((s16)other->x>>5)-action->dx)<<5)+16;
        action->target_z=((((s16)other->z>>5)-action->dz)<<5)+16;
        action->target=(s16)other->height<<8;
        height=((s16)other->height-48)<<8;action->height=height;action->velocity=2304;
        action->actor->height=height>>8;
        Animate(action->actor,7,*direction_saved,action->item);
        action->cooldown=0;action->countdown=0;action->state=1;
        break;
    }
    case 1: {
        struct Vertical *vertical;
        int velocity,limit;
        s32 code;
        code=PendingCode(action->actor);
        if(code==0) {
            s8 first,second;
            s8 *effect_dz_pointer;
            s8 *post_dz_address;
            struct Actor *post_other;
            action->flags&=~2;
            {
                struct Actor *animate_actor=other;
                Animate(animate_actor,5,animate_actor->direction,0);
            }
            ChangeFlags(other,0,32768);
            CompareDirections(action->actor->direction,other->direction,&first,&second);
            if(first)ChangeFlags(other,0,512);
            if(second)ChangeFlags(other,0,1024);
            action->countdown++;
            {
                struct Actor *effect_actor;
                s32 shifted_dx=action->dx*16;
                effect_actor=other;
                action->effect_x=effect_actor->x-shifted_dx;
                code=RANDOM_MOD(9)+8;action->effect_height=code+effect_actor->height;
                effect_dz_pointer=&action->dz;
                action->effect_z=effect_actor->z-*effect_dz_pointer*16;
            }
            action->effect_a=1;action->effect_b=0;
            Emit(sink,action->effect_x,action->effect_height,action->effect_z,action->effect_a,action->effect_b);
            ItemReaction(action->item);
            if(action->countdown<=3) {
                s32 direction=action->direction;
                direction+=data_08394579[(s16)action->countdown];
                if(direction<0)direction+=4;
                if(direction>3)direction-=4;
                action->flags|=16;
                direction=(s8)direction;
                DirectionStep((s8)direction,&action->dx,effect_dz_pointer);
                post_other=other;
                action->actor->x=((((s16)post_other->x>>5)-action->dx)<<5)+16;
                post_dz_address=effect_dz_pointer;
                action->actor->z=((((s16)post_other->z>>5)-*post_dz_address)<<5)+16;
                action->target_x=((((s16)post_other->x>>5)-action->dx)<<5)+16;
                action->target_z=((((s16)post_other->z>>5)-(*post_dz_address))<<5)+16;
                Animate(action->actor,7,(s8)direction,action->item);
                if((u32)((s16)action->countdown+1)<=3)ChangeFlags(action->actor,0,8192);
                else ChangeFlags(action->actor,0,8192);
            }
        }
        vertical=(struct Vertical*)&action->velocity;
        vertical->current+=action->velocity;
        velocity=action->velocity-153;action->velocity=velocity;limit=vertical->target;
        if(limit>=vertical->current && velocity<=0)vertical->current=limit;
        action->actor->height=action->height>>8;
        MoveActor(action,4);
        if(PollHandles(action->actor)) {
            ClearSecondaryHandles(action->actor);
            Animate(action->actor,7,action->actor->direction,0);ChangeFlags(action->actor,0,4096);
            action->target=(s16)other->height<<8;
            action->height=(s16)other->height<<8;action->velocity=2304;
            action->actor->height=action->height>>8;
            {
                s32 signed_delta=action->dx;
                action->dx=-signed_delta;
            }
            {
                s32 signed_delta=action->dz;
                action->dz=-signed_delta;
            }
            action->flags&=~2;
            action->state=2;
        }
        break;
    }
    case 2: {
        struct Vertical *vertical;
        int velocity,limit,falling;
        if(action->dx)action->actor->x+=action->dx*2;
        if(action->dz)action->actor->z+=action->dz*2;
        vertical=(struct Vertical*)&action->velocity;
        vertical->current+=action->velocity;
        velocity=action->velocity-153;action->velocity=velocity;limit=vertical->target;
        if(limit>=vertical->current && velocity<=0){vertical->current=limit;falling=0;}else falling=1;
        action->actor->height=action->height>>8;
        if(falling==0) {
            Animate(action->actor,3,action->actor->direction,0);action->countdown=falling;
            action->effect_x=action->actor->x;action->effect_height=action->actor->height+40;action->effect_z=action->actor->z;
            action->effect_a=7;action->effect_b=0;
            Emit(sink,action->effect_x,action->effect_height,action->effect_z,action->effect_a,falling);
            PlaySoundOnOwnPlayer(203);action->state=3;
        }
        break;
    }
    case 3: {
        u32 prior=action->countdown;
        s16 timer;
        s32 incremented;
        incremented=prior+1;
        action->countdown=incremented;timer=(s16)incremented;
        if(timer<=31) {
            if(timer>15) {
                s16 x,y;
                WorldToScreen(action->actor->x,action->actor->height+64,action->actor->z,&x,&y);
                DrawScaledSprite(data_08394560,x,y,0,0,0,0,2,0,RANDOM_MOD(257)+128,RANDOM_MOD(257)+128,0,1);
            }
        } else if(timer==32)Animate(action->actor,4,action->actor->direction,0);
        else {
            s16 step=(s16)(prior-31);
            s16 x,y;
            if(step>32) {
                s16 i;
                step=32;action->countdown=0;action->state=4;
                WorldToScreen(other->x,other->height+24,other->z,&x,&y);
                i=0;
                do {
                    struct Particle *particle;
                    struct Particle *pool_input;
                    u32 capacity_input;
                    int world_y;
                    s32 world_x;
                    s32 world_z;
                    s32 z_direction;
                    s32 z_product;
                    s32 component_delta,actor_component;
                    pool_input=action->pool;
                    capacity_input=action->capacity;
                    component_delta=action->dz*step;
                    actor_component=(s16)action->actor->x;
                    if(i!=0){world_x=actor_component;world_x-=component_delta;}
                    else {world_x=actor_component;world_x+=component_delta;}
                    {
                        s32 height_snapshot=(s16)action->actor->height;
                        s32 height_delta;
                        height_delta=step-32;
                        world_y=height_snapshot-height_delta;
                    }
                    z_direction=action->dx;
                    z_product=step*z_direction;
                    world_z=z_product;
                    {
                        s32 actor_z=action->actor->z;
                        if(i!=0)world_z=actor_z-world_z;
                        else {
                            s32 sum=actor_z+world_z;
                            world_z=sum;
                        }
                    }
                    particle=AdmitParticle(pool_input,capacity_input,world_x,world_y,world_z);
                    particle->flags=0;particle->scale_x=128;particle->scale_y=384;particle->threshold=2048;
                    particle->target_x=particle->x;particle->target_y=particle->y-32768;
                    StepHoming(particle);particle->remaining=1;
                    particle->target_x=x<<8;particle->target_y=y<<8;
                    {
                        s32 effect_delta=action->dz*step;
                        s32 effect_component=(s16)action->actor->x;
                        if(i!=0)effect_component-=effect_delta;
                        else effect_component+=effect_delta;
                        action->effect_x=effect_component;
                    }
                    {
                        struct Actor *height_actor=action->actor;
                        s32 height_delta;
                        height_delta=step-32;
                        action->effect_height=height_actor->height-height_delta;
                    }
                    {
                        s32 effect_delta=action->dx*step;
                        s32 effect_component=(s16)action->actor->z;
                        if(i!=0)effect_component-=effect_delta;
                        else effect_component+=effect_delta;
                        action->effect_z=effect_component;
                    }
                    action->effect_a=4;action->effect_b=0;
                    Emit(sink,action->effect_x,action->effect_height,action->effect_z,action->effect_a,action->effect_b);
                    i++;
                }while(i<=1);
                action->hit_sound=282;PlaySoundOnOwnPlayer(123);
                action->flags|=16;
            }
            WorldToScreen(action->actor->x+action->dz*step,action->actor->height-(s32)(s16)(step-32),
                    action->actor->z+action->dx*step,&x,&y);
            DrawScaledSprite(data_08394560,x,y,0,0,0,0,2,0,RANDOM_MOD(257)+128,RANDOM_MOD(257)+128,0,1);
            WorldToScreen(action->actor->x-action->dz*step,action->actor->height-(s32)(s16)(step-32),
                    action->actor->z-action->dx*step,&x,&y);
            DrawScaledSprite(data_08394560,x,y,0,0,0,0,2,0,RANDOM_MOD(257)+128,RANDOM_MOD(257)+128,0,1);
        }
        break;
    }
    case 4:
        if((s16)action->countdown<=7)action->countdown++;
        else {
            s16 x,y;
            u32 index;
            struct Particle *particle;
            WorldToScreen(other->x,other->height,other->z,&x,&y);y-=8;
            particle=action->pool;
            index=0;
            if((s32)index<action->capacity)do {
                if(particle->sprite) {
                    particle->target_x=x<<8;particle->target_y=y<<8;
                    particle->threshold=((s16)RANDOM_MOD(5)<<8)+1536;
                    particle->remaining=100;
                }
                {
                    u32 prior_index=index;
                    u32 shifted_index;
                    u32 increment;
                    shifted_index=prior_index<<16;
                    increment=0x10000;
                    shifted_index+=increment;
                    particle++;
                    index=shifted_index>>16;
                }
            }while((s16)index<action->capacity);
            PlaySoundOnOwnPlayer(123);
            action->flags|=16;
            action->state=5;
        }
        break;
    case 5:
        if(pending==0) {
            Free(action->pool);action->pool=0;
            action->target=((s16)other->height-48)<<8;
            action->height=(s16)other->height<<8;action->velocity=pending;
            action->actor->height=action->height>>8;
            {
                u16 *first=action->cleared;
                u16 zero=0;
                u16 *clear=&action->cleared[2];
                do{*clear=zero;clear--;}while((s32)clear>=(s32)first);
            }
            action->flags|=2;
            Animate(action->actor,3,action->actor->direction,0);action->state=6;
        }
        break;
    case 6: {
        struct Vertical *vertical;
        int velocity,limit,falling;
        if(action->dx)action->actor->x+=action->dx*4;
        if(action->dz)action->actor->z+=action->dz*4;
        vertical=(struct Vertical*)&action->velocity;
        vertical->current+=action->velocity;
        velocity=action->velocity-153;action->velocity=velocity;limit=vertical->target;
        if(limit>=vertical->current && velocity<=0){vertical->current=limit;falling=0;}else falling=1;
        action->actor->height=action->height>>8;
        if(falling==0) {
            action->actor->flags|=1;
            action->flags&=~2;
            if((action->flags&12)==0) {
                action->target=CellPolicy(other,other->x>>5,other->z>>5)<<12;
                action->height=other->height<<8;action->velocity=-1024;action->state=7;
            }
        }
        break;
    }
    case 7: {
        struct Vertical *vertical=(struct Vertical*)&action->velocity;
        int velocity,limit,falling;
        vertical->current+=action->velocity;
        velocity=action->velocity-153;action->velocity=velocity;limit=vertical->target;
        if(limit>=vertical->current && velocity<=0){vertical->current=limit;falling=0;}else falling=1;
        other->height=action->height>>8;
        if(falling==0) {
            PlaySoundOnOwnPlayer(137);
            {
                struct Actor *direction_actor=other;
                s32 effect_direction;
                effect_direction=direction_actor->direction;
                Animate(other,5,effect_direction,0);
            }
            {
                struct Actor *effect_actor=other;
                action->effect_x=effect_actor->x;
                action->effect_height=effect_actor->height;
                action->effect_z=effect_actor->z;
            }
            action->effect_a=2;action->effect_b=0;
            Emit(sink,action->effect_x,action->effect_height,action->effect_z,action->effect_a,falling);
            action->flags=0;return 0;
        }
        break;
    }
    }
    return 1;
}
