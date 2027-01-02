/* 0x0801339C SetDialogConfirmKeys */
typedef unsigned char u8;
typedef unsigned short u16;
struct ManagedDialogContext { u8 unknown_00[32]; u16 output_flags; };
extern struct ManagedDialogContext *gDialog;
void SetDialogConfirmKeys(u16 flags)
{
    gDialog->output_flags = flags | 1;
}
