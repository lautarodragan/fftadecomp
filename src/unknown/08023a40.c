#include "ffta/unsigned_types.h"
typedef signed short s16;
typedef signed int s32;
struct SelectionRequest {u8 unused0,active,status,index;u16 scene_id;u8 substate;};
extern struct SelectionRequest gSelectionRequest;
extern void BeginManagedSelection(u8);
extern s32 ServiceManagedSelection(void);
u32 AdvanceManagedSelectionHandoff(void) __asm__("SceneRegisteredRoot_00023A40");
u32 AdvanceManagedSelectionHandoff(void)
{
    struct SelectionRequest *request=&gSelectionRequest;
    u32 completion;
    switch(request->substate) {
    case 0:
        BeginManagedSelection(request->index);
        request->substate=1;
        break;
    case 1: {
        u32 shifted=(u32)ServiceManagedSelection()<<16;
        u32 result=shifted>>16;
        if(shifted!=0) {
            shifted=result<<16;
            if((s32)shifted<0) {
                request->status=128;
                request->substate=2;
            }else {
                completion=0;
                request->status=completion;
                goto finish;
            }
        }
        break;
    }
    case 2:
        completion=request->status;
        if(completion!=0)break;
finish:
        request->active=completion;
        return 1;
    }
    return 19;
}
