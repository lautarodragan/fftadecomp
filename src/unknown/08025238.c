#define ADDRESS_08391554 0x08391554
#define ADDRESS_0839155C 0x0839155c
#define ADDRESS_08394038 0x08394038
#define ADDRESS_08394040 0x08394040
#define ADDRESS_08394054 0x08394054

typedef unsigned char u8; typedef unsigned short u16; typedef short s16; typedef unsigned int u32;
struct State { void *object; u8 mode,a,b,index; u32 unused; u16 x,pad14,z; };
typedef void (*ObjectCall)(void *,int); typedef void (*ResourceCall)(void *,const void *);
extern const s16 ObjectVerticalOffsets[];
extern void *CreateObject(void) __asm__("RetailCall_0808f79c");
extern u32 GetCellHeight(u32,u32);
extern void WorldToMap(int,int,int,s16*,s16*,s16*);
extern void MapToScreen(int,int,s16*,s16*);
extern void DrawFrontSpritePlain(const void*,int,int,int,int,int);
extern void Position(void*,int,int,int) __asm__("RetailCall_0808efcc");
void UpdateBattleControllerObject(struct State *state) __asm__("CoreFrontier_00025238");
void UpdateBattleControllerObject(struct State *state)
{
    u16 x,z; u32 height; u8 rawHeight; int worldX,worldZ; s16 sx,sy,sz;
    if (!state->object) {
        state->object=CreateObject();
        (*(ResourceCall *)ADDRESS_08394038)(state->object,(const void*)ADDRESS_0839155C);
        (*(ObjectCall *)ADDRESS_08394040)(state->object,-124);
        (*(ObjectCall *)ADDRESS_08394054)(state->object,1);
    }
    x=(state->x<<5)+16;
    z=(state->z<<5)+16;
    rawHeight=GetCellHeight((u8)state->x,(u8)state->z);
    worldX=(s16)x;
    height=(u8)rawHeight<<4;
    worldZ=(s16)z;
    WorldToMap(worldX,height,worldZ,&sx,&sy,&sz);
    MapToScreen(sx,sy,&sx,&sy);
    DrawFrontSpritePlain((const void*)ADDRESS_08391554,sx-5,sy-ObjectVerticalOffsets[state->index>>1],0,0,0);
    if(state->object) Position(state->object,worldX,height,worldZ);
}







/* Original R2 Thumb indirect-call trampoline; emits no instructions. */


/* Original signed-halfword ROM table, with no invented capacity. */
