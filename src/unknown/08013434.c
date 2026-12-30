typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { unsigned char before[58]; u16 flags; } DialogTextContext;
extern DialogTextContext *gDialogTextContext;
u32 EnableTextContextFlag512(void) asm("SceneTaskDependency_00013434");
u32 EnableTextContextFlag512(void) { DialogTextContext *context=gDialogTextContext; { u32 result = 512 | context->flags; context->flags=result; return result; } }
