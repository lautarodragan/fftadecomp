/* 0x08011CC4 SetDialogBackKeys */
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { unsigned char before[34]; u16 setting; } DialogTextContext;
extern DialogTextContext *gDialog;
void SetDialogBackKeys(u32 value);
void SetDialogBackKeys(u32 value) { gDialog->setting = value; }
