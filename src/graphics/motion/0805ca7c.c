/* UpdateAuthoredRouteWandering, 0x0805CA7C (1,156 bytes). Plain C. */
typedef unsigned char u8;typedef signed char s8;typedef unsigned short u16;typedef signed short s16;typedef unsigned int u32;typedef signed int s32;
typedef struct {u8 unknown0[8];void *actors[2],*parents[2];u8 unknown24[8194];u8 chance[2],counter[2],unknown201e[2],position[2],unknown2022[2],state[2],direction[2],current_x[2],current_y[2],destination_x[2],destination_y[2];s16 screen_x[2],screen_y[2];}Wandering;
typedef struct {u8 count,unknown1[3];u8 *coordinates;}Route;

extern Wandering *CurrentWandering asm("CurrentWandering");
extern Route Routes[2] asm("Routes");
extern s8 Directions[4][2] asm("Directions");
extern s32 RandomWord(void) asm("RandomWord"),SignedRemainder(s32,s32) asm("SignedRemainder");
extern void *ReplaceActor(void*,void*,u32,u32,u32,u32,u32) asm("ReplaceActor");
extern u32 ActorComplete(void*) asm("ActorComplete"),GetActorProperty(void*) asm("GetActorProperty");
extern void SetParentState(void*,u32,u32) asm("SetParentState"),SetActorProperty(void*,u32) asm("SetActorProperty");
extern s32 Interpolate(s16,s16,u16,u16) asm("Interpolate");
extern void ConvertTile(u8,u8,s16*,s16*) asm("ConvertTile");
void UpdateAuthoredRouteWandering(u8 slot) __asm__("SceneTaskDependency_0005CA7C");
void UpdateAuthoredRouteWandering(u8 slot)
{
 u8 candidate_indices[4],candidate_directions[4];
 s16 initial_x,initial_y,target_x,target_y;
 switch(CurrentWandering->state[slot]){
 case 0:{
  u32 random=(u16)SignedRemainder((s16)RandomWord(),255);
  u8 direction,match_count;
  u32 property;
  if(random>99){
   if((s32)random<CurrentWandering->chance[slot]+100){
    void *created=ReplaceActor(CurrentWandering->parents[slot],CurrentWandering->actors[slot],0,20,CurrentWandering->position[slot],CurrentWandering->direction[slot]+24,0);
    CurrentWandering->actors[slot]=created;
    SetParentState(CurrentWandering->parents[slot],2,1);
    CurrentWandering->state[slot]=3;
    break;
   }
  }else{
   if((s32)random<CurrentWandering->chance[slot]+100){
    goto enter_idle;
   }
  }
  CurrentWandering->counter[slot]=0;
  direction=0;match_count=0;
  do{
   u8 index=0;
   while(index<Routes[slot].count){
    if(CurrentWandering->current_x[slot]+Directions[direction][0]==Routes[slot].coordinates[index] && CurrentWandering->current_y[slot]+Directions[direction][1]==Routes[slot].coordinates[index+1]){
     candidate_indices[match_count]=index;
     candidate_directions[match_count]=direction;
     match_count++;
     break;
    }
    index+=2;
   }
   direction++;
  }while(direction<=3);
  if(match_count==0)break;
  random=(u16)SignedRemainder((s16)RandomWord(),match_count);
  CurrentWandering->destination_x[slot]=Routes[slot].coordinates[candidate_indices[random]];
  CurrentWandering->destination_y[slot]=Routes[slot].coordinates[candidate_indices[random]+1];
  CurrentWandering->direction[slot]=candidate_directions[random];
  property=GetActorProperty(CurrentWandering->actors[slot]);
  {
   void *created=ReplaceActor(CurrentWandering->parents[slot],CurrentWandering->actors[slot],0,20,CurrentWandering->position[slot],CurrentWandering->direction[slot]+4,0);
   CurrentWandering->actors[slot]=created;
  }
  SetParentState(CurrentWandering->parents[slot],0,2);
  SetActorProperty(CurrentWandering->actors[slot],property);
  CurrentWandering->state[slot]=2;
  break;
enter_idle:
  CurrentWandering->counter[slot]=0;
  CurrentWandering->state[slot]=1;
  break;
 }
 case 1:
  CurrentWandering->counter[slot]++;
  if(CurrentWandering->counter[slot]>254)CurrentWandering->state[slot]=0;
  break;
 case 2:
  CurrentWandering->counter[slot]++;
  ConvertTile(CurrentWandering->current_x[slot],CurrentWandering->current_y[slot],&initial_x,&initial_y);
  ConvertTile(CurrentWandering->destination_x[slot],CurrentWandering->destination_y[slot],&target_x,&target_y);
  CurrentWandering->screen_x[slot]=Interpolate(initial_x,target_x,30,CurrentWandering->counter[slot]);
  CurrentWandering->screen_y[slot]=Interpolate(initial_y,target_y,30,CurrentWandering->counter[slot]);
  if(CurrentWandering->counter[slot]>29){
   CurrentWandering->state[slot]=0;
   CurrentWandering->current_x[slot]=CurrentWandering->destination_x[slot];
   CurrentWandering->current_y[slot]=CurrentWandering->destination_y[slot];
  }
  break;
 case 3:
  if(ActorComplete(CurrentWandering->actors[slot])!=0){
   void *created=ReplaceActor(CurrentWandering->parents[slot],CurrentWandering->actors[slot],0,20,CurrentWandering->position[slot],CurrentWandering->direction[slot]+4,0);
   CurrentWandering->actors[slot]=created;
   SetParentState(CurrentWandering->parents[slot],0,2);
   CurrentWandering->state[slot]=0;
  }
  break;
 }
}
