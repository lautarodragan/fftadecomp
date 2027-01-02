/* 0x08019A8C OpenHelpDialog */
#include "ffta/unsigned_types.h"
extern void FindHelpText(u32, u8 *, u16 *);
extern void StartDialog(void *, u32, u32, void *, void *,
                                                u32, u32, u32, u32, u32);
extern void SetDialogConfirmKeys(u32);
void OpenHelpDialog(void *object, u16 record_id,
                                           void *first_data, void *second_data)
{
    u8 bank;
    u16 ordinal;
    FindHelpText(record_id, &bank, &ordinal);
    StartDialog(object, bank, ordinal,
        first_data, second_data, 2, 2, 24, 4, 928);
    SetDialogConfirmKeys(2);
}
