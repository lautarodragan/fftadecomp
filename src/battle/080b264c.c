/* CoreRegion_000B264C, 0x080B264C (2,258 bytes). Plain C.
 *
 * One step of a hit effect over a particle pool; same record and helpers as
 * src/engine/080af230.c. State 3 writes each jittered coordinate as one
 * expression: both NextRandom calls are expanded first, then the remainders. The
 * waiting states share one countdown tail through `countdown_snapshot`. */
#include "abi/upstream/shubshub/pin-f6df61ff/control_flags.h"
struct Actor {u8 pad0[8];s16 x,height,z;u8 pad14[17];s8 direction;u8 pad32[16];u32 flags;u8 pad52[32];void *primary;};
struct Particle {s32 target_x,target_y,x,y,angle,remaining,threshold;void *sprite;u16 scale_x,scale_y,attribute;u8 mode,flags;};
struct Vertical {s32 velocity,current,target;};
struct Action {
    struct Actor *actor;s32 velocity,height,target;u8 pad16[12];struct Particle *pool;u16 capacity,countdown;
    u8 pad36[22];u16 hit_sound;u8 pad60[2];s8 direction,cooldown;u8 flags,pad65[179];
    s16 effect_x,effect_height,effect_z;u8 pad250[2],effect_a,effect_b,pad254[2];
    u16 feedback_x,feedback_y,feedback_z;u8 feedback_mode,pad263[43];s8 dx,dz;u8 pad308[2];s16 target_x,target_z;u8 pad314[2];u16 state;
};
typedef void (*HandleRoutine)(void*,u32,u32,u32,u32,u32);
extern void *gClearBytes;
extern HandleRoutine const gHandleRoutine;
extern void StepHoming(struct Particle*);
extern u32 NextRandom(void);
extern void DrawScaledSprite(const void*,s32,s32,u8,u8,u8,u32,u8,u32,s16,s16,u16,u8);
extern void WorldToScreen(s16,s16,s16,s16*,s16*);
extern void Emit(void*,s16,s16,s16,u8,u8);
extern void PlaySoundOnOwnPlayer(u16);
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
extern struct Particle *AdmitDirectedParticle(struct Particle*,s32,s32,s32,s32,s32);
extern s32 CellPolicy(struct Actor*,s8,s8);
#define RANDOM_MOD(n) ((s16)NextRandom()%(n))
#define DISPLAY gDisplayRegisters
#define CLEAR_CALLBACK (gClearBytes)
int CoreRegion_000B264C(struct Action *action,struct Actor *other,void *task,void *sink)
{
    int pending=0;
    u16 countdown_snapshot;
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
                u32 scale_x;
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
                        distance=(distance<<8)>>1;
                        if(distance<=particle->threshold)particle->remaining=0;
                    }
                }
                {
                    x=particle->x>>8;y=particle->y>>8;
                    scale_x=particle->scale_x-32;
                    particle->scale_x=scale_x;particle->scale_y-=32;
                    if((u16)scale_x<=127)particle->scale_x=128;
                    if(particle->scale_y<=255)particle->scale_y=256;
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
            struct Particle *scan_particle;
            s16 index;
            WorldToScreen(other->x,other->height,other->z,&projected_x,&projected_y);
            projected_y-=8;
            scan_particle=action->pool;
            for(index=0;index<action->capacity;index++,scan_particle++) {
                if(scan_particle->sprite) {
                    s16 px,py;
                    int dx,dy;
                    px=scan_particle->x>>8;
                    py=scan_particle->y>>8;
                    pending=1;
                    dx=px-projected_x;if(dx<0)dx=-dx;
                    dy=py-projected_y;if(dy<0)dy=-dy;
                    if(dx+dy<=15) {
                        action->effect_x=other->x+RANDOM_MOD(17);
                        action->effect_height=other->height+RANDOM_MOD(17)+16;
                        action->effect_z=other->z+RANDOM_MOD(17);
                        action->effect_a=(u8)pending;action->effect_b=(u8)pending;
                        Emit(sink,action->effect_x,action->effect_height,action->effect_z,action->effect_a,pending);
                        action->cooldown=8;PlaySoundOnOwnPlayer(action->hit_sound);action->flags|=16;
                        Animate(other,5,other->direction,0);ChangeFlags(other,0,32768);
                        goto pool_done;
                    }
                }
            }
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
        action->flags|=2;
        action->actor->flags&=~1;
        DirectionStep(action->direction,&action->dx,&action->dz);
        action->actor->x=((((s16)other->x>>5)-action->dx)<<5)+16;
        action->actor->z=((((s16)other->z>>5)-action->dz)<<5)+16;
        action->target_x=((((s16)other->x>>5)-action->dx*4)<<5)+16;
        action->target_z=((((s16)other->z>>5)-action->dz*4)<<5)+16;
        action->dx*=-1;action->dz*=-1;
        action->target=(s16)other->height<<8;
        height=((s16)other->height-48)<<8;
        action->height=height;action->velocity=2304;action->actor->height=height>>8;
        action->pool=Allocate(2560);Clear(action->pool,2560,CLEAR_CALLBACK);action->capacity=64;
        Animate(action->actor,3,action->direction,0);action->cooldown=0;action->state=1;
        break;
    }
    case 1: {
        struct Vertical *vertical=(struct Vertical*)&action->velocity;
        int velocity,limit,falling;
        /* Actual context+4 base/owner alias graph; AE7D8 cause2 restored this
         * complete native read/store/reload sequence. */
        vertical->current+=action->velocity;
        velocity=action->velocity-153;action->velocity=velocity;limit=vertical->target;
        if(limit>=vertical->current && velocity<=0){vertical->current=limit;falling=0;}else falling=1;
        action->actor->height=action->height>>8;
        if(falling==1)MoveActor(action,2);
        else {
            Animate(action->actor,4,action->direction,0);
            gHandleRoutine(action->actor->primary,1,0,0,0,0);
            action->state=2;action->flags&=~2;
            DISPLAY.bldcnt_lo=64;DISPLAY.bldcnt_hi=63;DISPLAY.bldalpha_lo=16;DISPLAY.bldalpha_hi=0;
            action->effect_x=action->actor->x;action->effect_height=action->actor->height;action->effect_z=action->actor->z;
            action->effect_a=7;action->effect_b=0;
            Emit(sink,action->effect_x,action->effect_height,action->effect_z,action->effect_a,0);
            action->countdown=24;PlaySoundOnOwnPlayer(292);
        }
        break;
    }
    case 2: {
        if(DISPLAY.bldalpha_hi<=15)DISPLAY.bldalpha_hi++;
        else if((s16)(countdown_snapshot=action->countdown)>0)goto decrement_countdown;
        else {
            Animate(action->actor,3,action->direction,0);PlaySoundOnOwnPlayer(224);PlaySoundOnOwnPlayer(242);
            gHandleRoutine(action->actor->primary,0,0,0,0,0);
            action->countdown=64;
            DISPLAY.bldalpha_lo=12;DISPLAY.bldalpha_hi=6;
            action->state=3;
            action->flags|=16;
            action->hit_sound=137;action->cooldown=0;
        }
        break;
    }
    case 3: {
        struct Actor *actor=action->actor;
        u32 bits=actor->flags^1;
        actor->flags=bits;
        if((s16)action->countdown>0) {
            int x,y,z;
            action->countdown--;
            x=action->actor->x+RANDOM_MOD(17)-RANDOM_MOD(17);
            y=action->actor->height+RANDOM_MOD(17)-RANDOM_MOD(17)+16;
            z=action->actor->z+RANDOM_MOD(17)-RANDOM_MOD(17);
            AdmitParticle(action->pool,action->capacity,x,y,z);
        } else {
            actor->flags=bits&~1;action->countdown=32;PlaySoundOnOwnPlayer(243);action->state=4;
        }
        break;
    }
    case 4:
        if((s16)(countdown_snapshot=action->countdown)>0)goto decrement_countdown;
        Animate(action->actor,7,action->direction,0);action->state=5;
        break;
    case 5:
        if(PendingCode(action->actor)==0) {
            PlaySoundOnOwnPlayer(221);PlaySoundOnOwnPlayer(242);action->state=6;action->countdown=64;action->hit_sound=123;
        }
        break;
    case 6:
        action->actor->flags^=1;
        if(PollHandles(action->actor))action->actor->flags|=1;
        if((s16)action->countdown>0) {
            action->countdown--;
            AdmitDirectedParticle(action->pool,action->capacity,(s16)other->x,(s16)other->height+16,(s16)other->z,0);
        } else {PlaySoundOnOwnPlayer(243);action->state=7;action->countdown=32;}
        break;
    case 7:
        if(pending==0) {
            if((s16)(countdown_snapshot=action->countdown)>0) {
            decrement_countdown:
                action->countdown=countdown_snapshot-1;
                return 1;
            }
            action->effect_x=other->x;action->effect_height=other->height+80;action->effect_z=other->z;
            action->effect_a=4;action->effect_b=0;
            Emit(sink,action->effect_x,action->effect_height,action->effect_z,action->effect_a,pending);
            action->hit_sound=224;PlaySoundOnOwnPlayer(221);
            AdmitDirectedParticle(action->pool,action->capacity,(s16)other->x,(s16)other->height+16,(s16)other->z,1);
            action->state=9;
        }
        break;
    case 9:
        if(pending==0) {
            Free(action->pool);action->pool=0;
            action->target=CellPolicy(other,other->x>>5,other->z>>5)<<12;
            action->height=(s16)other->height<<8;action->velocity=-1024;action->state=8;
        }
        break;
    case 8: {
        struct Vertical *vertical=(struct Vertical*)&action->velocity;
        int velocity,limit,falling;
        vertical->current+=action->velocity;
        velocity=action->velocity-153;action->velocity=velocity;limit=vertical->target;
        if(limit>=vertical->current && velocity<=0){vertical->current=limit;falling=0;}else falling=1;
        other->height=action->height>>8;
        if(falling==0) {
            Animate(other,5,other->direction,0);
            DISPLAY.bldcnt_lo=0;DISPLAY.bldcnt_hi=0;
            action->effect_x=other->x;action->effect_height=other->height;action->effect_z=other->z;
            action->effect_a=2;action->effect_b=0;
            Emit(sink,action->effect_x,action->effect_height,action->effect_z,action->effect_a,falling);
            return 0;
        }
        break;
    }
    }
    return 1;
}
