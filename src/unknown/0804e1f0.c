#include "ffta/unsigned_types.h"
extern u8 *GetMenuTaskPayload(void *);
extern void EnablePrimaryMenuCursor(void *);
extern void RefreshModeOneSelection(void *);
void ResetMenuTransitionAndCursor(void *task)
{
 u8 *menu=GetMenuTaskPayload(task);
 u32 flags;
 u32 request_mask;
 *(u16 *)(menu+6)=0;
 flags=*(u16 *)(menu+4);
 request_mask=32;
 request_mask|=flags;
 *(u16 *)(menu+4)=request_mask;
 if(menu[8]<=8)EnablePrimaryMenuCursor(menu);
 if(menu[8]==1)RefreshModeOneSelection(menu);
}
