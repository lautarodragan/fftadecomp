/* 0x08013210 SetDialogUnitPortraitAt */
typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;
struct ActiveTextState {
    u8 unknown0[11];u8 dirty;u16 control;
    u8 unknown14[29];u8 flags;const void *reference;u32 timing;
    u8 unknown52[6];u16 status;
    u8 unknown60[0x754-60];u32 resolved;
};
extern struct ActiveTextState *gDialog;
extern u32 ResolveDialogRecordResource(const void*) asm("RetailCall_080CB928");
void SetDialogUnitPortraitAt(const void*,u8,u32);
void SetDialogUnitPortraitAt(const void *record,u8 side,u32 parameter)
{
    {
        struct ActiveTextState *initial_context=gDialog;
        initial_context->status|=128;
        initial_context->reference=record;
        initial_context->timing=parameter;
    }
    if(record) {
        u32 result=ResolveDialogRecordResource(record);
        gDialog->resolved=result;
    }
    if(side) {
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
    if(!record) gDialog->flags=0;
}
