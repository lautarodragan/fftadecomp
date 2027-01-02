/* 0x08019AE4 OpenHelpDialogAtRow */
#include "ffta/unsigned_types.h"
typedef signed short s16;
extern void FindHelpText(u32,u8 *,u16 *);
extern void StartDialog(void *,u32,u32,void *,void *,u32,u32,u32,u32,u32);
extern void SetDialogConfirmKeys(u16);

void OpenHelpDialogAtRow(void *,u16,void *,void *,u16);
void OpenHelpDialogAtRow(void *object,u16 record_id,
                               void *first_data,void *second_data,u16 y_input)
{
    u8 bank;
    u16 ordinal;
    /* The original resolver owns these independent byte/halfword OUTs.
       As in native, unmapped IDs do not receive invented default values. */
    FindHelpText(record_id,&bank,&ordinal);
    StartDialog(object,bank,ordinal,first_data,second_data,
                                 2,(s16)y_input,24,4,928);
    SetDialogConfirmKeys(2);
}
