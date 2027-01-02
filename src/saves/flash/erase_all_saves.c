/* 0x0813BC30 EraseAllSaves */
#include "engine/tasks/task_tree.h"
extern u32 (*SaveSectorAction)(u16 sector);
extern void WaitForVBlanks(u16 count);
/* Retry policy only: the selected Flash implementation remains the real target. */
void EraseAllSaves(void)
{
    signed int index = 0;
    u32 (**action)(u16) = &SaveSectorAction;
    for (; index <= 15; ++index) {
        u16 sector = index;
        if ((u16)(*action)(sector) != 0) {
            WaitForVBlanks(10);
            if ((u16)(*action)(sector) != 0) {
                WaitForVBlanks(10);
                (*action)(sector);
            }
        }
    }
}
