#include "ffta/unsigned_types.h"
extern u8 * volatile JobMenuOwner asm("JobMenuOwner");
extern void *JobMenuResources[] asm("JobMenuResources");
extern u16 *ResolveJobMenuCell(u32,u32,u32,u32) asm("RetailCall_0808b8e4");
extern void PrepareJobMenuObject(void*,u32) asm("RetailCall_0804c7a0");

void InitializeJobSelectionRow(void) asm("CoreScene34_00080E00");
void InitializeJobSelectionRow(void)
{
    u16 *first = ResolveJobMenuCell(0,1,26,19);
    u16 zero = 0;
    int index;
    u16 *fourth;
    *first = 0;
    *ResolveJobMenuCell(0,1,27,19) = 0;
    *ResolveJobMenuCell(0,1,28,19) = 0;
    *ResolveJobMenuCell(0,1,29,19) = 0;
    PrepareJobMenuObject(JobMenuResources[1],26);
    index = 0;
    while (index < *(u8 *)(JobMenuOwner+0x95c)) {
        *ResolveJobMenuCell(0,1,index+2,19) = 0;
        ++index;
    }
}
