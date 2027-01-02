/* 0x08121EF0 ReleaseScene */
#include "story/vm/interfaces/08121e9c_scene_vm_abi.h"
struct SystemStateByte { u8 prefix[12]; u8 scene_byte; };
void ReleaseScene(void)
{
    u8 *state;
    void *backing;
    DestroyFirstTask((void *)WORD(STATE_POINTER));
    DestroyTaskList((void *)WORD(STATE_POINTER));
    backing=(void *)WORD(STATE_POINTER+4);
    FreeMemory(POOL_POINTER,backing);
    state=STATE_POINTER;
    WORD(state+4)=0;
    ((struct SystemStateByte *)FFTA_SCENE_VM_ADDRESS_0200F390)->scene_byte=(u8)WORD(state+16);
    FreeMemory(POOL_POINTER,state);
    STATE_POINTER=0;
}
