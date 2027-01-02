/* 0x08008880 UpdateOptions */
#include "ffta/unsigned_types.h"
struct SavedOptionContext { u16 state; };
extern struct SavedOptionContext *gOptionsMenu;
extern void LoadOptionValues(void);
extern u32 UpdateOptionsMenu(void);
extern void CloseOptions(void);

u32 UpdateOptions(void)
{
    if (gOptionsMenu == 0)
        return 1;
    switch (gOptionsMenu->state) {
    case 0:
        LoadOptionValues();
        gOptionsMenu->state = 1;
        break;
    case 1:
        if ((u8)UpdateOptionsMenu() != 0)
            gOptionsMenu->state = 2;
        break;
    case 2:
        CloseOptions();
        return 1;
    }
    return 0;
}
