#define ADDRESS_083A6A18 0x083A6A18
#define ADDRESS_083A6A24 0x083A6A24
#define ADDRESS_083A6A9C 0x083A6A9C
#define ADDRESS_088EB4A4 0x088EB4A4

#include "ffta/unsigned_types.h"
typedef signed short s16;
struct SceneContext {u16 state;};
struct SceneLayerState {u8 layer,mode,parameter,unknown03; s16 x,y; u32 parameter8,parameter12;};
struct TwoLayerSequence {
    u16 tick; u8 unknown02[6]; void *motion; u8 motion_state[20];
    void *resource,*initial_transition;
    struct SceneLayerState first,second;
    void *overlay;
};
struct SceneDisplayShadow {
    u16 control; u8 unknown02[56];
    volatile u8 byte58,byte59; u8 unknown60[2];
    volatile u8 byte62,byte63; u8 unknown64[2];
    volatile u8 byte66; u8 unknown67; volatile u8 byte68,byte69;
};
extern struct SceneDisplayShadow gDisplayRegisters;
extern u16 gPaletteBuffer[];
extern const u8 gSceneWindowTicks[5],gSceneWindowValues[5];

extern void *StartTransition(const void*,u32,void*) asm("RetailCall_080D7A70");
extern u32 SetSequenceResource(const void*,u32,u32,u32,u32) asm("RetailCall_080D45D0");
extern u32 ResumeScene(void) asm("RetailCall_080D35D8");
extern void *PollTransition(void*) asm("RetailCall_080D7ABC");
extern void *StartLayerResource(u32,u32,void*,void*,void*) asm("RetailCall_080D8A58");
extern void *PollLayerResource(void*) asm("RetailCall_080D8AEC");
extern u32 GetMapLayer(u32,struct SceneLayerState*);
extern u32 ReadSceneCoordinates(s16*,s16*) asm("RetailCall_080D8A98");
extern u32 ApplySceneLayer(u32,u32,u32,s16,s16,u32,u32) asm("RetailCall_080D74E0");
extern u32 GetBackgroundDisplayBit(u32);
extern u32 GetFirstBlendTargetBit(u32);
extern void *StartSceneMotion(s16,s16,u32,u32,u32,void*,const void*,void*) asm("RetailCall_080D6098");
extern u32 GetMapPaletteRange(u8*,u8*);
extern u32 HasScenePalette(void) asm("RetailCall_080D39F0");
extern void *GetScenePalette(void) asm("RetailCall_080D3904");
extern u32 CpuSet(const void*,void*,u32);
extern u32 CopyMapPalette(u32,void*);
extern void *StartOverlay(const void*,u32,u32,u32,void*) asm("RetailCall_080DFD8C");
extern void *memcpy(void*,const void*,u32);
extern void *PollSceneMotion(void*) asm("RetailCall_080D6134");
typedef char LayerSize[(sizeof(struct SceneLayerState)==16)?1:-1];
typedef char WorkSize[(sizeof(struct TwoLayerSequence)==76)?1:-1];
u32 AdvanceTwoLayerSceneSequence(void*,struct SceneContext*,struct TwoLayerSequence*) asm("OriginalSceneDefinitionQuestion_0011B3B0");
u32 AdvanceTwoLayerSceneSequence(void *owner,struct SceneContext *context,struct TwoLayerSequence *work)
{
    switch(context->state) {
    case 0:
        work->initial_transition=StartTransition((void*)ADDRESS_083A6A18,1,owner);
        SetSequenceResource((void*)ADDRESS_088EB4A4,6,0,0,1);
        break;
    case 1:
        ResumeScene();
        break;
    case 256:
        work->initial_transition=PollTransition(work->initial_transition);
        if(work->initial_transition) break;
        work->resource=StartLayerResource(1,6,(void*)0x06005000,(void*)0x06005800,owner);
        context->state++;
        break;
    case 257: {
        s16 x,y;
        u8 palette_index,other_palette_index;
        u16 saved_palette;
        u8 *palette;
        work->resource=PollLayerResource(work->resource);
        if(work->resource) break;
        GetMapLayer(0,&work->first);
        GetMapLayer(1,&work->second);
        ReadSceneCoordinates(&x,&y);
        ApplySceneLayer(work->second.layer,0,work->second.parameter,x,y,0x06000000,0x06005800);
        ApplySceneLayer(work->first.layer,0,work->first.parameter,x,y,0x06000000,0x06005000);
        ApplySceneLayer(2,work->second.mode,work->second.parameter,work->second.x,work->second.y,work->second.parameter8,work->second.parameter12);
        ApplySceneLayer(3,work->first.mode,work->first.parameter,work->first.x,work->first.y,work->first.parameter8,work->first.parameter12);
        {
            u32 control_mask=GetBackgroundDisplayBit(2);
            u32 control=gDisplayRegisters.control;
            control|=control_mask;
            gDisplayRegisters.control=control;
        }
        {
            u32 control_mask=GetBackgroundDisplayBit(3);
            u32 control=gDisplayRegisters.control;
            control|=control_mask;
            gDisplayRegisters.control=control;
        }
        gDisplayRegisters.byte59=0;
        gDisplayRegisters.byte58=240;
        gDisplayRegisters.byte63=160;
        gDisplayRegisters.byte62=160;
        {
            u32 window_mask=GetFirstBlendTargetBit(work->first.layer);
            window_mask|=GetFirstBlendTargetBit(work->second.layer);
            gDisplayRegisters.byte66=63&~window_mask;
        }
        gDisplayRegisters.byte68=63;
        {
            u32 window_mask=GetFirstBlendTargetBit(work->first.layer);
            window_mask|=GetFirstBlendTargetBit(work->second.layer);
            gDisplayRegisters.byte69=63&~window_mask;
        }
        gDisplayRegisters.control|=0x2000;
        gDisplayRegisters.control|=0x8000;
        work->motion=StartSceneMotion(120,0,0,1,5,work->motion_state,(void*)ADDRESS_083A6A24,owner);
        saved_palette=gPaletteBuffer[0];
        GetMapPaletteRange(&palette_index,&other_palette_index);
        palette=(u8*)gPaletteBuffer+palette_index*32;
        if((u8)HasScenePalette())
            CpuSet(GetScenePalette(),palette,96);
        else
            CopyMapPalette(0xFFFFFFFF,palette);
        gPaletteBuffer[0]=saved_palette;
        SetSequenceResource((void*)ADDRESS_088EB4A4,6,0,0,1);
        work->overlay=StartOverlay((void*)ADDRESS_083A6A9C,1,4,0,owner);
        context->state++;
        break;
    }
    case 258: {
        u8 ticks[5],values[5];
        u8 index;
        memcpy(ticks,gSceneWindowTicks,5);
        memcpy(values,gSceneWindowValues,5);
        work->tick++;
        for(index=0;index<5;index++) {
            if(work->tick==ticks[index]) {
                gDisplayRegisters.byte63=values[index];
                break;
            }
        }
        work->motion=PollSceneMotion(work->motion);
        if(work->motion) break;
        ApplySceneLayer(work->second.layer,work->second.mode,work->second.parameter,work->second.x,work->second.y,work->second.parameter8,work->second.parameter12);
        ApplySceneLayer(work->first.layer,work->first.mode,work->first.parameter,work->first.x,work->first.y,work->first.parameter8,work->first.parameter12);
        {
            u32 control_mask=GetBackgroundDisplayBit(2);
            gDisplayRegisters.control&=~control_mask;
        }
        {
            u32 control_mask=GetBackgroundDisplayBit(3);
            gDisplayRegisters.control&=~control_mask;
        }
        gDisplayRegisters.control&=0xDFFF;
        gDisplayRegisters.control&=0x7FFF;
        context->state++;
        break;
    }
    case 259:
        context->state=2;
        break;
    }
    return 0;
}
