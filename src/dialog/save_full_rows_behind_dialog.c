/* 0x08013434 SaveFullRowsBehindDialog */
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { unsigned char before[58]; u16 flags; } DialogTextContext;
extern DialogTextContext *gDialog;
u32 SaveFullRowsBehindDialog(void);
u32 SaveFullRowsBehindDialog(void) { DialogTextContext *context=gDialog; { u32 result = 512 | context->flags; context->flags=result; return result; } }
