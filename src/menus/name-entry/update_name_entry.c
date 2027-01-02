/* 0x0812A084 UpdateNameEntry */
#include "engine/tasks/task_tree.h"
struct SaveNameContext {
    u8 *caller; u16 unknown_04; u16 name_kind;
    u8 unknown_08[0x298-8];
    void *resource; void *name_resource;
    u8 unknown_2a0[0x2f4-0x2a0];
    u8 tick_flag; u8 unknown_2f5; signed char page; u8 init_page; u8 timer;
    u8 unknown_2f9[3];
    void *buffer_large; void *buffer_tiles; void *buffer_small;
    void *buffer_a; void *buffer_b;
    u8 editor_flag_a; u8 editor_flag_b; u8 edited_name[18];
    u8 primary_cursor; u8 secondary_cursor; u8 name_length; u8 unknown_327;
    u8 reset_required; u8 unknown_329[3]; void *window; u8 phase;
};
struct NameEvent { u16 state; u16 unknown_02; u8 *caller; u8 unknown_08[12]; u16 name_kind; };
struct DisplayResource { u8 unknown_00[20]; void *data; };
extern u8 PrimaryLiveName[], SecondaryLiveName[];
extern struct DisplayResource gBackground2, gBackground3;
extern u16 gKeys[];
extern void CpuSet(const void *,void *,u32);
extern void *SelectNameResource(u32);
extern void *GetEditorResource(void);
extern void *Allocate(u32);
extern void Free(void *);
extern void *AllocateForScene(u32);
extern void FreeForScene(void *);
extern void SetUpNameEntryLayers(void);
extern u32 strlen(const u8 *);
extern void PadName(u8 *);
extern u32 UnsignedModulo(u32,u32);
extern void DrawNameKeyboard(struct SaveNameContext *,u32);
extern void LoadNameKeyboard(struct SaveNameContext *,u32);
extern void LoadNameEntryPortrait(void *);
extern void LoadNameEntryGraphics(struct SaveNameContext *);
extern void RefreshName(struct SaveNameContext *);
extern void *TakeNameEntryTransfer(struct SaveNameContext *);
extern void CopyKeyboardTitle(void *,void *,u32);
extern void CopyKeyboardLetters(void *,void *,void *,u32);
extern void PlaceTextTiles(void *,u32,u32,u32,u32,u32,u32,u32);
extern u32 SlideInNameEntry(struct SaveNameContext *);
extern void MoveNameCursor(struct SaveNameContext *);
extern void ChangeNameKeyboard(struct SaveNameContext *);
extern void DrawNameCaret(struct SaveNameContext *);
extern void DrawNameEntry(struct SaveNameContext *);
extern void UpdateNameQuestion(u16 *,struct SaveNameContext *);
extern void DrawNameEntryBehindQuestion(struct SaveNameContext *);
extern u32 SlideOutNameEntry(struct SaveNameContext *);
extern void RestoreNameResource(u32);
extern void RestoreDisplay(void);
extern void SetUpBackground(u32,u32,u32,u32,u32,void *,void *);
u32 UpdateNameEntry(u32 unused,struct NameEvent *event,struct SaveNameContext *context)
{
    context->tick_flag=0;
    switch(event->state) {
    case 0:
        context->caller=event->caller;
        context->name_kind=event->name_kind;
        break;
    case 1: break;
    case 256: {
        u32 resource_kind;
        u8 *edited;
        if(context->name_kind!=0) {
            CpuSet(PrimaryLiveName,context->edited_name,10);
            resource_kind=15;
        } else {
            CpuSet(SecondaryLiveName,context->edited_name,10);
            resource_kind=8;
        }
        context->name_resource=SelectNameResource(resource_kind);
        context->resource=GetEditorResource();
        context->buffer_large=Allocate(50688);
        context->buffer_tiles=Allocate(1152);
        context->buffer_small=Allocate(240);
        context->buffer_a=Allocate(256);
        context->buffer_b=Allocate(256);
        context->window=AllocateForScene(0xa04);
        SetUpNameEntryLayers();
        context->unknown_04=0;
        context->page=0;
        context->editor_flag_b=0;
        context->editor_flag_a=0;
        context->unknown_327=0;
        edited=context->edited_name;
        context->name_length=strlen(edited)>>1;
        PadName(edited);
        context->primary_cursor=0;
        context->secondary_cursor=0;
        context->init_page=0;
        context->timer=0;
        event->state=257;
        break;
    }
    case 257:
        context->timer++;
        if((u8)UnsignedModulo(context->timer,3)==0) {
            DrawNameKeyboard(context,context->init_page);
            LoadNameKeyboard(context,context->init_page);
            if(++context->init_page>1) event->state=258;
            context->timer=0;
        }
        break;
    case 258:
        LoadNameEntryPortrait(context->name_resource);
        LoadNameEntryGraphics(context);
        RefreshName(context);
        CopyKeyboardTitle(TakeNameEntryTransfer(context),(void *)0x06016300,(u8)context->page);
        CopyKeyboardLetters(TakeNameEntryTransfer(context),context->buffer_large,(void *)0x0600a280,(u8)context->page);
        PlaceTextTiles(gBackground2.data,2,4,21,6,32,276,11);
        event->state=259;
        break;
    case 259:
        if((u8)SlideInNameEntry(context)!=0) event->state=260;
        break;
    case 260:
        if(gKeys[1]&8) {
            event->state=262;
            context->phase=0;
        }
        MoveNameCursor(context);
        ChangeNameKeyboard(context);
        DrawNameCaret(context);
        DrawNameEntry(context);
        break;
    case 262:
        UpdateNameQuestion(&event->state,context);
        DrawNameEntryBehindQuestion(context);
        break;
    case 263:
        if((u8)SlideOutNameEntry(context)!=0) event->state=264;
        break;
    case 264: {
        u16 fill_a;
        u16 fill_b;
        Free(context->buffer_large);
        Free(context->buffer_tiles);
        Free(context->buffer_small);
        Free(context->buffer_a);
        Free(context->buffer_b);
        FreeForScene(context->window);
        RestoreNameResource((u8)context->name_kind);
        fill_a=0;
        CpuSet(&fill_a,gBackground2.data,0x01000400);
        fill_b=0;
        CpuSet(&fill_b,gBackground3.data,0x01000400);
        RestoreDisplay();
        SetUpBackground(2,1,0,0,0,(void *)0x06008000,(void *)0x0600e000);
        SetUpBackground(3,1,1,0,0,(void *)0x06008000,(void *)0x06005000);
        context->caller[6]=1;
        event->state=3;
        break;
    }
    }
    return 0;
}
