#include "ffta/unsigned_types.h"
typedef signed short s16;
/* The fourth halfword is allocation-unit padding. The angle consumer reads
   only x/y/z; assigning the fields must not manufacture a zero padding word. */
struct PackedTriplet { signed int x:16; signed int y:16; signed int z:16; };
struct BattleNode { u8 unknown00[8]; s16 x, y, z; };
struct TargetNode { u8 unknown00[68]; void *handle; };
struct BattleTransfer {
    u8 unknown00[0x141c];
    void *context;
    struct BattleNode *actor;
    u8 unknown1424[0x14e8-0x1424];
    struct TargetNode *targets[13];
    u16 saved_handle_words[13];
    u16 target_count;
    u8 unknown1538[0x1550-0x1538];
    u8 *owned_buffer;
    void *owner;
    void *handle;
    u16 range;
};
typedef char packed_triplet_size[(sizeof(struct PackedTriplet)==8)?1:-1];
extern int QuantizeTransferAngle(const struct PackedTriplet *, const struct PackedTriplet *);
extern void *GetTransferRegistry(void *);
extern void *GetTransferOwner(void *);
extern int SelectTransferRange(void *,u32,int);
extern void *GetTransferHandle(void *);
extern void SetTransferHandleRange(void *,u16,u16);
extern const void *GetDirectionalTransfer(s16,s16,s16,s16);
extern void *AllocateTransferBuffer(u32);
extern int ExtractTransferFrame(const void *,void *,u16,u16);
extern void QueueActorTransfer(void *,const void *,void *,u16);
extern int CollectTransferTargets(void *,struct TargetNode **);
extern u16 GetTargetHandleWord(void *);

void PrepareBattleActorTransfer(struct BattleTransfer *root)
{
    const void *sources[4];
    struct PackedTriplet origin, target;
    void *registry;
    int angle, selected, index;

    origin.x=0;
    origin.y=0;
    origin.z=0;
    target=origin;
    target.x=32;
    angle=QuantizeTransferAngle(&origin,&target);
    registry=GetTransferRegistry(*(void **)((u8 *)root->context+128));
    root->owner=GetTransferOwner(registry);
    selected=SelectTransferRange(registry,1,16);
    root->range=selected;
    root->handle=GetTransferHandle(root->owner);
    SetTransferHandleRange(root->handle,selected,16);
    sources[2]=GetDirectionalTransfer(root->actor->x,root->actor->z+48,root->actor->x,root->actor->z);
    sources[0]=GetDirectionalTransfer(root->actor->x,root->actor->z-48,root->actor->x,root->actor->z);
    sources[3]=GetDirectionalTransfer(root->actor->x-48,root->actor->z,root->actor->x,root->actor->z);
    sources[1]=GetDirectionalTransfer(root->actor->x+48,root->actor->z,root->actor->x,root->actor->z);
    root->owned_buffer=AllocateTransferBuffer(512);
    for(index=0;index<4;index++)
        ExtractTransferFrame(sources[index],root->owned_buffer+128*index,angle,1);
    QueueActorTransfer((u8 *)root+0x1560,root->owned_buffer,
                       (void *)(0x06010000+((u32)root->range<<5)),128);
    root->target_count=CollectTransferTargets(*(void **)((u8 *)root->context+128),root->targets);
    for(index=0;index<root->target_count;index++)
        root->saved_handle_words[index]=GetTargetHandleWord(root->targets[index]->handle);
}
