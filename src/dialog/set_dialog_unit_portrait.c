/* 0x080132B8 SetDialogUnitPortrait */
typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;
struct ActiveTextState {
    u8 unknown0[11];u8 dirty;u16 control;
    u8 unknown14[29];u8 flags;const void *reference;u32 timing;
    u8 unknown52[6];u16 status;
    u8 unknown60[0x754-60];u32 resolved;
};
extern struct ActiveTextState *gDialog;
extern u32 ResolveTextReference(const void*) asm("RetailCall_080CB928");
void SetDialogUnitPortrait(const void*,u8);
void SetDialogUnitPortrait(const void *text,u8 mode)
{
    {
        u32 timing_value=18432;
        struct ActiveTextState *initial_context=gDialog;
        initial_context->status|=128;
        initial_context->reference=text;
        initial_context->timing=timing_value;
    }
    if(text) {
        u32 result=ResolveTextReference(text);
        gDialog->resolved=result;
    }
    if(mode) {
        struct ActiveTextState *mode_context;
        gDialog->flags&=254;
        gDialog->flags|=2;
        mode_context=gDialog;
        mode_context->control|=16;
        mode_context->dirty|=2;
    } else {
        struct ActiveTextState *mode_context;
        gDialog->flags&=253;
        gDialog->flags|=1;
        mode_context=gDialog;
        mode_context->control&=0xFFEF;
        mode_context->dirty&=253;
    }
    if(!text) gDialog->flags=0;
}
